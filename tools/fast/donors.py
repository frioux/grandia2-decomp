#!/usr/bin/env python3
"""Match functions still in assembly with C from another tree of matched code.

    donors.py <binary>... --from TREE

TREE is a donor tree: src/ and include/ of another matching decompilation that
links the same libraries. It is copied to the build machine, beside the
checkout and never into it. Every donor C file is compiled the way tools/
compile.py compiles ours (with and without the first scheduling pass and the
small-data limit), and each function's instructions and relocations are kept.

A function still in assembly takes its C from a donor function with the same
instructions apart from addresses, or apart from constants and offsets too
(then the numbers are searched for, as twins.py does), or just similar. The
addresses its names stand for are read off the two copies, and what it uses of
the donor's headers is written out in its own file.

In build/donors/:
    <binary>/<func>.c        matches, for add_wins.py <binary> --dir ...
    <binary>.near/<func>.c   scores under 300, to park
    <binary>.names           what the donor calls the matches and what they use

A function in a range of config/libraries.txt gets the third-party note as the
first line of its file (THIRD_PARTY.md).
"""

import argparse
import difflib
import multiprocessing
import os
import pickle
import re
import shutil
import struct
import subprocess
import sys
import tempfile
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import compile as compile_py  # noqa: E402
import core  # noqa: E402
import remote  # noqa: E402
import twins  # noqa: E402
from binaries import BY_NAME  # noqa: E402
from decomp import asm_functions  # noqa: E402
from match import ALIASES  # noqa: E402

OUT = core.ROOT / "build/donors"
SHIPPED = "../donor-src"        # on the build machine, from the checkout
VARIANTS = tuple(oldas + rest for oldas in ("", "#pragma oldas\n")
                 for rest in ("", "#pragma nosched\n", "/* G: 8 */\n", "/* G: 8 */\n#pragma nosched\n"))
NEAR = 300
# what the compiler calls on its own
HELPERS = {*ALIASES, "__muldi3", "__divdi3", "__moddi3", "__udivdi3", "__umoddi3", "__fixdfdi", "__fixunsdfdi",
           "__floatdidf"}


def library_note(binary, address):
    """The first line of a file holding library code, "" outside the ranges of
    config/libraries.txt."""
    for line in (core.ROOT / "config/libraries.txt").read_text().splitlines():
        fields = line.split("#")[0].split(None, 3)
        if fields and fields[0] == binary and int(fields[1], 16) <= address < int(fields[2], 16):
            label = fields[3].strip()
            break
    else:
        return ""
    if "libgcc" in label:
        kind = "Third-party library code (libgcc, GPL with the GCC runtime library exception)"
    elif label == "libm":
        kind = "Third-party library code (newlib, fdlibm-derived)"
    elif "newlib" in label:
        kind = "Third-party library code (newlib)"
    elif "libmpeg" in label:
        kind = "Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode)"
    else:
        kind = "Sony PS2 SDK library code"
    return f"/* {kind}: see THIRD_PARTY.md. */\n"


# --- the donor's objects ------------------------------------------------------

def sections(data):
    """name -> (offset, size, type, link, index) of an ELF32 object."""
    shoff, = struct.unpack_from("<I", data, 32)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 46)
    headers = [struct.unpack_from("<10I", data, shoff + i * shentsize) for i in range(shnum)]
    names = headers[shstrndx][4]
    return {string(data, names + h[0]): (h[4], h[5], h[1], h[6], i) for i, h in enumerate(headers)}


def string(data, at):
    return data[at:data.index(b"\0", at)].decode(errors="replace")


def read_object(data):
    """name -> (words, [(index, type, symbol, addend)]) for the functions."""
    found = sections(data)
    if ".text" not in found or ".symtab" not in found:
        return {}
    by_index = {v[4]: name for name, v in found.items()}
    offset, size, _, link, _ = found[".symtab"]
    strtab = next(v[0] for v in found.values() if v[4] == link)
    symbols, functions, at = [], {}, {}
    for o in range(offset, offset + size, 16):
        name, value, length, info, _, shndx = struct.unpack_from("<IIIBBH", data, o)
        name = string(data, strtab + name)
        section = by_index.get(shndx)
        symbols.append((name, value, info & 0xF, section))
        if name and section and info & 0xF != 3 and not name.startswith(("$", ".L")):
            at.setdefault((section, value), name)
        if info & 0xF == 2 and section == ".text" and length:
            functions[name] = (value, length)
    start, length = found[".text"][:2]
    text = list(struct.unpack_from(f"<{length // 4}I", data, start))
    rodata = data[found[".rodata"][0]:][:found[".rodata"][1]] if ".rodata" in found else b""

    relocs = []
    if ".rel.text" in found:
        o, size = found[".rel.text"][:2]
        relocs = [(r >> 2, info & 0xFF, symbols[info >> 8]) for r, info in
                  (struct.unpack_from("<II", data, o + i) for i in range(0, size, 8))]
    refs, high = {}, {}
    for n, (i, kind, symbol) in enumerate(relocs):
        word, name = text[i], symbol[0]
        key = (name, symbol[3])
        if kind == 4:           # 26
            addend = (word & 0x3FFFFFF) << 2
        elif kind == 5:         # HI16
            low = next((j for j, k, s in relocs[n + 1:] if k == 6 and s[:1] + s[3:] == key), None)
            high[key] = ((word & 0xFFFF) << 16, i)
            addend = ((word & 0xFFFF) << 16) + (twins.sext(text[low] & 0xFFFF) if low is not None else 0)
        elif kind == 6:         # LO16
            addend = high.get(key, (0, 0))[0] + twins.sext(word & 0xFFFF)
        else:                   # GPREL16
            addend = twins.sext(word & 0xFFFF)
        literal = None
        if symbol[2] == 3:      # a section: the local symbol or string there
            section = symbol[3]
            name = at.get((section, addend))
            if name:
                addend = 0
            elif section == ".rodata" and 0 <= addend < len(rodata):
                literal = rodata[addend:rodata.find(b"\0", addend)]
        pair = high.get(key, (0, None))[1] if kind == 6 else None
        refs[i] = (i, kind, name, addend, literal, pair)

    out = {}
    for name, (value, length) in functions.items():
        lo, hi = value // 4, (value + length) // 4
        out[name] = (text[lo:hi],
                     [(i - lo, k, s, a, lit, None if p is None else p - lo)
                      for i, k, s, a, lit, p in (refs[x] for x in sorted(refs) if lo <= x < hi)])
    return out


def compile_donor(job):
    """(file, preprocessed text or None, {variant: functions})"""
    tree, path = job
    with tempfile.TemporaryDirectory(dir=core.tmp_root()) as work:
        head = path.read_text(errors="replace")[:2000]
        flags = [f for group in re.findall(r"/\*\s*cflags:\s*([^*]*?)\s*\*/", head) for f in group.split()]
        run = subprocess.run([core.ROOT / "tools/compilers/ee-gcc2.9-991111/bin/ee-gcc", "-E", "-P", "-DPERMUTER", "-I", tree / "include", "-I", tree / "src",
                              "-iquote", path.parent, path], capture_output=True, text=True, errors="replace")
        if run.returncode:
            return path, None, {}
        text = run.stdout
        # the donor's own choice of toolchain, in this repository's words
        own = "".join(pragma for comment, pragma in (("cc: ee-gcc2.9-991111-01", "#pragma cc 991111-01\n"),
                                                     ("as: ee-gcc2.9-991111", "#pragma oldas\n"),
                                                     ("-fno-builtin", "#pragma nobuiltin\n"))
                      if re.search(rf"/\*[^*]*{re.escape(comment)}", head))
        found = {}
        variants = VARIANTS + tuple(own + rest for rest in VARIANTS[:4] if own)
        for v, marker in enumerate(variants):
            source, obj = Path(work) / f"v{v}.c", Path(work) / f"v{v}.o"
            source.write_text(marker + text)
            try:
                with open(os.devnull, "w") as quiet:
                    saved = os.dup(2)
                    os.dup2(quiet.fileno(), 2)
                    try:
                        compile_py.compile_c(source, obj, skew=0, binary="main",
                                             flags=[f for f in flags if f != "-fno-builtin"], objcopy=False)
                    finally:
                        os.dup2(saved, 2)
                        os.close(saved)
            except (subprocess.CalledProcessError, SystemExit, OSError):
                return path, None, {}
            found[marker] = read_object(obj.read_bytes())
        return path, text, found


def library(tree, jobs):
    """(texts, donors): every donor function, compiled. Cached."""
    cache = OUT / "library.pickle"
    paths = sorted(p for p in (tree / "src").rglob("*.c") if "data" not in p.relative_to(tree / "src").parts[:-1])
    newest = max(p.stat().st_mtime for p in [*paths, *tree.rglob("*.h"), Path(__file__)])
    if cache.exists() and cache.stat().st_mtime > newest:
        return pickle.loads(cache.read_bytes())
    texts, donors, skipped = {}, [], 0
    with multiprocessing.Pool(jobs) as pool:
        for path, text, found in pool.imap(compile_donor, [(tree, p) for p in paths], chunksize=4):
            if text is None:
                skipped += 1
                continue
            file = str(path.relative_to(tree))
            texts[file] = text
            for name in found.get("", {}):
                seen = set()
                for v in found:
                    if name in found[v]:
                        words, refs = found[v][name]
                        key = (tuple(words), tuple(refs))
                        if key not in seen:
                            seen.add(key)
                            donors.append((file, name, v, words, refs))
    print(f"donor files: {len(texts)} compiled, {skipped} skipped, "
          f"{len({(f, n) for f, n, *_ in donors})} functions")
    OUT.mkdir(parents=True, exist_ok=True)
    cache.write_bytes(pickle.dumps((texts, donors)))
    return texts, donors


# --- taking a function out of a preprocessed file ----------------------------

TOKEN = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[A-Za-z_]\w*|\d[\w.]*|->|\S')
IDENT = re.compile(r"[A-Za-z_]\w*")
KEYWORDS = frozenset("""auto break case char const continue default do double else enum extern float for goto if
int long register return short signed sizeof static struct switch typedef union unsigned void volatile while
inline __inline__ __asm__ asm __volatile__ __attribute__ __extension__""".split())


def chunks(text):
    """The top-level declarations and definitions of a preprocessed file."""
    text = re.sub(r"^[ \t]*#.*$", "", text, flags=re.M)
    depth = start = 0
    body = False
    last = ""
    for m in TOKEN.finditer(text):
        t = m.group(0)
        if t in "([{":
            if t == "{" and not depth:
                body = last == ")"
            depth += 1
        elif t in ")]}":
            depth -= 1
        if not depth and (t == ";" or t == "}" and body):
            yield text[start:m.end()].strip("\n"), body and t == "}"
            start, body = m.end(), False
        last = t


def declared(chunk, definition):
    """The names a top-level chunk declares."""
    tokens = TOKEN.findall(chunk)
    if tokens[:1] == ["__asm__"]:
        return []
    if definition:
        head = tokens[:tokens.index("{")]
        return [next((a for a, b in zip(head, head[1:]) if b == "(" and a not in KEYWORDS and IDENT.fullmatch(a)), "")]
    names = [b for a, b, c in zip(tokens, tokens[1:], tokens[2:]) if a in ("struct", "union", "enum") and c == "{"]
    enum = []
    for i, t in enumerate(tokens):
        if t == "enum" and "{" in tokens[i:i + 3]:
            j = tokens.index("{", i) + 1
            expect = True
            depth = 0
            while j < len(tokens) and (depth or tokens[j] != "}"):
                if expect and IDENT.fullmatch(tokens[j]):
                    enum.append(tokens[j])
                depth += (tokens[j] == "(") - (tokens[j] == ")")
                expect = not depth and tokens[j] == ","
                j += 1
    flat, depth = [], 0
    for t in tokens:
        depth -= t == "}"
        if not depth:           # a body stays as a mark: `struct {} T` names T
            if t == "{":
                flat.append("{}")
            elif t != "}":
                flat.append(t)
        depth += t == "{"
    while "__attribute__" in flat:
        i = j = flat.index("__attribute__")
        level = 0
        for j in range(i + 1, len(flat)):
            level += (flat[j] == "(") - (flat[j] == ")")
            if not level:
                break
        del flat[i:j + 1]
    part, depth, parts = [], 0, []
    for t in flat:
        depth += (t in "([") - (t in ")]")
        if not depth and t in (",", ";"):
            parts.append(part)
            part = []
        else:
            part.append(t)
    for part in parts:
        if "=" in part:
            part = part[:part.index("=")]
        name = None
        if "(" in part:
            i = part.index("(")
            if part[i + 1:i + 2] == ["*"]:
                name = next((t for t in part[i + 1:] if IDENT.fullmatch(t) and t not in KEYWORDS), None)
            elif i:
                name = part[i - 1]
        else:
            head = part[:part.index("[")] if "[" in part else part
            if len(head) > 1 and head[-2] not in ("struct", "union", "enum"):
                name = head[-1]
        if name and IDENT.fullmatch(name) and name not in KEYWORDS:
            names.append(name)
    if tokens[:1] in (["struct"], ["union"]) and len(tokens) == 3:
        names.append(tokens[1])
    return names + enum


def used(chunk):
    """The identifiers a chunk refers to, but for member names."""
    out, last = set(), ""
    for t in TOKEN.findall(chunk):
        if IDENT.fullmatch(t) and t not in KEYWORDS and last not in (".", "->"):
            out.add(t)
        last = t
    return out


_COMMON = None


def common_names():
    global _COMMON
    if _COMMON is None:
        run = subprocess.run(["cpp", "-P", "-nostdinc", "-undef", str(core.ROOT / "include/common.h")],
                             check=True, capture_output=True, text=True)
        _COMMON = {n for c, d in chunks(run.stdout) for n in declared(c, d)}
    return _COMMON


class Donor:
    """A preprocessed donor file."""

    def __init__(self, text):
        self.chunks = [(c, d, declared(c, d), used(c)) for c, d in chunks(text)]
        self.where = {}
        for i, (_, _, names, _) in enumerate(self.chunks):
            for n in names:
                self.where.setdefault(n, []).append(i)
        self.functions = {names[0] for _, d, names, _ in self.chunks if d}
        for c, d, names, _ in self.chunks:
            for n in names:
                if not d and re.search(rf"\b{n}\s*\(", c) and not c.startswith("typedef"):
                    self.functions.add(n)

    def extract(self, func, referenced):
        """The chunks `func` needs, in order: functions it calls as prototypes,
        data as externs."""
        common = common_names()
        take, values, queue = {}, {}, [func]
        seen = {func}
        while queue:
            name = queue.pop()
            for i in self.where.get(name, ()):
                if i in take:
                    continue
                chunk, definition, names, needs = self.chunks[i]
                if set(names) & common:
                    continue
                if definition:
                    head = chunk[:chunk.index("{")]
                    inline = re.search(r"\b(inline|__inline__)\b", head)
                    if names[0] != func and (names[0] in referenced or not inline):
                        chunk = re.sub(r"\b(static|inline|__inline__)\s+", "", head).strip() + ";"
                        needs = used(chunk)
                    elif names[0] == func:
                        head = " ".join(head.split())
                        chunk = re.sub(r"^(?:(?:static|inline|__inline__|extern)\s+)+", "", head) + \
                            " " + chunk[chunk.index("{"):]
                elif not chunk.lstrip().startswith(("typedef", "struct", "union", "enum")) or \
                        re.match(r"\s*(struct|union)\s+\w+\s+[\w*]", chunk):
                    # a constant nothing loads was folded into the code, and
                    # its definition would give the file .rodata of its own
                    folded = constants_of(chunk)
                    if folded and not set(folded) & referenced:
                        values.update(folded)
                        chunk = ""
                    else:
                        chunk = as_extern(chunk, names, self.functions)
                take[i] = chunk
                for n in needs - seen:
                    seen.add(n)
                    queue.append(n)
        return rename("\n".join(take[i] for i in sorted(take) if take[i]), values)


CONSTANTS = re.compile(r"\s*static\s+const\s+([\w ]+?)\s+(\w+\s*=[^{}\[\]\"]+);\s*$")


def constants_of(chunk):
    """name -> value of a `static const` declaration of numbers, else {}."""
    if not (m := CONSTANTS.match(chunk)):
        return {}
    single = m.group(1) in ("float", "f32")
    found = {}
    for part in m.group(2).split(","):
        name, value = (x.strip() for x in part.split("=", 1))
        if re.fullmatch(r"-?[\d.]+(e[-+]?\d+)?", value):
            value += "f" if single and ("." in value or "e" in value) else ""
        found[name] = value if re.fullmatch(r"[\w.+]+", value) else f"({value})"
    return found


def as_extern(chunk, names, functions):
    """A variable's definition as the declaration of one that is elsewhere."""
    body = chunk.strip()
    is_function = bool(names) and all(n in functions for n in names)
    body = re.sub(r"^(?:(?:static|extern)\s+)+", "", body)
    if is_function:
        return body
    return "extern " + without_values(body)


def without_values(chunk):
    """A declaration without its initializers."""
    out, depth, skipping, at = [], 0, False, 0
    for m in TOKEN.finditer(chunk):
        t = m.group(0)
        depth += (t in "([{") - (t in ")]}")
        if skipping and not depth and t in (",", ";"):
            skipping, at = False, m.start()
        elif not skipping and not depth and t == "=":
            out.append(chunk[at:m.start()].rstrip())
            skipping = True
    return "".join(out) + ("" if skipping else chunk[at:])


def tidy(text):
    """Without what the preprocessor left of the comments it took out."""
    text = re.sub(r"[ \t]+$", "", text, flags=re.M)
    text = re.sub(r"^ +", lambda m: " " * (len(m.group(0)) // 4 * 4), text, flags=re.M)
    text = re.sub(r"(?<=[^\s\\]) {2,}(?=\S)", " ", text)
    return re.sub(r"\n\n+", "\n\n", text).strip("\n")


def rename(text, names):
    """Identifiers replaced, but for member names."""
    def move(m):
        word = m.group(0)
        if word not in names or text[:m.start()].rstrip().endswith((".", "->")):
            return word
        return names[word]
    return re.sub(r'"(?:\\.|[^"\\])*"|\b[A-Za-z_]\w*\b', move, text)


# --- reading addresses off two copies ----------------------------------------

def align(theirs, ours):
    """Donor instruction index -> the target's, for two copies."""
    a, b = tuple(theirs[:core.trim(theirs)]), tuple(ours[:core.trim(ours)])
    if twins.loose(a) == twins.loose(b):
        return {i: i for i in range(len(a))}
    key = lambda words: [w & (0xFC00003F if w >> 26 == 0 else 0xFC000000) for w in words]
    found = {}
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(a=key(a), b=key(b), autojunk=False).get_opcodes():
        if tag == "equal" or tag == "replace" and i2 - i1 == j2 - j1:
            found.update(zip(range(i1, i2), range(j1, j2)))
    return found


def addresses(refs, where, ours):
    """{donor symbol: Counter of addresses}, {donor string: address}"""
    symbols, strings = {}, {}
    at = {r[0]: r for r in refs}
    for i, kind, name, addend, literal, pair in refs:
        if i not in where:
            continue
        word = ours[where[i]]
        if kind == 4:
            address = (word & 0x3FFFFFF) << 2
        elif kind == 7:
            address = 0x4096F0 + twins.sext(word & 0xFFFF)
        elif kind == 5:
            low = next((j for j, k, n, *_, p in refs if k == 6 and p == i), None)
            if low is None or low not in where:
                continue
            address = ((word & 0xFFFF) << 16) + twins.sext(ours[where[low]] & 0xFFFF)
            addend = at[low][3]
        else:
            if pair not in where:
                continue
            address = ((ours[where[pair]] & 0xFFFF) << 16) + twins.sext(word & 0xFFFF)
        address &= 0xFFFFFFFF
        if literal is not None:
            strings[literal] = address
        elif name:
            symbols.setdefault(name, Counter())[(address - addend) & 0xFFFFFFFF] += 1
    return symbols, strings


ESCAPED = re.compile(r'"(?:\\.|[^"\\])*"')


def owned_strings(text, strings):
    """String literals as STR_XXXXXXXX; None if one is left (game text)."""
    def move(m):
        value = m.group(0)[1:-1].encode().decode("unicode_escape").encode("latin-1", "replace")
        return f"STR_{strings[value]:08X}" if value in strings else m.group(0)

    out, rest = [], []
    for line in text.split("\n"):
        if "asm" not in line and not re.match(r'\s*"', line):
            line = ESCAPED.sub(move, line)
            rest += ESCAPED.findall(line)
        out.append(line)
    return None if rest else "\n".join(out)


PLACEHOLDER = re.compile(r"(func|D|STR|jtbl|loc)_[0-9A-Fa-f]{6,8}\b|.*\..*|(temp|sub)_\w+")


class Target:
    """One program's functions in assembly, and what is known by name in it."""

    def __init__(self, binary):
        self.binary = binary
        self.asm = sorted(asm_functions(binary.name), key=lambda n: binary.target(n)[0])
        self.known = {}             # address -> name
        for name, address in binary.names.items():
            if not PLACEHOLDER.fullmatch(name):
                self.known.setdefault(address, name)
        for name, (address, _) in binary.targets.items():
            if not PLACEHOLDER.fullmatch(name):
                self.known.setdefault(address, name)
        self.by_name = {n: a for a, n in self.known.items()}


class Candidate:
    """A donor function's C moved to where a target function is."""

    def __init__(self, donors, target, func, donor):
        file, name, variant, words, refs = donor
        self.donor = donor
        address, ours = target.binary.target(func)
        symbols, strings = addresses(refs, align(words, ours), ours)
        self.symbols = {n: c.most_common(1)[0][0] for n, c in symbols.items()}
        self.symbols.pop(name, None)
        self.clashes = sum(len(c) > 1 for c in symbols.values())
        source = donors[file]
        text = source.extract(name, set(self.symbols))
        names = {name: func}
        for symbol, at in self.symbols.items():
            kind = "func" if symbol in source.functions else "D"
            names[symbol] = target.known.get(at) or f"{kind}_{at:08X}"
        text = rename(text, names)
        text = owned_strings(text, strings)
        self.text = None
        if text is not None and re.search(rf"\b{func}\([^;{{]*\)\s*\{{", text):
            text = tidy(text)
            self.text = f'#include "common.h"\n{variant}\n{text}\n'
        # a name on both sides must be at the same address
        self.consistent = not self.clashes and all(
            target.known.get(at, s) == s and target.by_name.get(s, at) == at
            for s, at in self.symbols.items() if not PLACEHOLDER.fullmatch(s))
        self.agreed = sum(target.known.get(at) == s for s, at in self.symbols.items())


def similar(words, pool, count=3):
    """The donors most like these words."""
    key = lambda w: [x >> 26 << 6 | (x & 63 if x >> 26 in (0, 0x11, 0x1C) else 0) for x in w[:core.trim(w)]]
    a = key(words)
    have = Counter(a)
    matcher = difflib.SequenceMatcher(autojunk=False)
    matcher.set_seq2(a)
    found = []
    for donor, b, has in pool:
        if not 0.75 * len(a) <= len(b) <= 1.3 * len(a):
            continue
        if 2 * sum((have & has).values()) < 0.7 * (len(a) + len(b)):
            continue
        matcher.set_seq1(b)
        ratio = matcher.ratio()
        if ratio >= 0.7:
            found.append((ratio, len(found), donor))
    out, names = [], set()
    for _, _, donor in sorted(found, reverse=True):
        if donor[1] not in names:
            names.add(donor[1])
            out.append(donor)
            if len(out) == count:
                break
    return out, key


def learn_helpers(binary, donors):
    """Name the compiler's own routines where exact copies call them, or their
    callers would never score 0. Returns {address: name}."""
    shapes = {}
    for donor in donors:
        if any(r[2] in HELPERS for r in donor[4]):
            shapes.setdefault(twins.analyse(donor[3])[0], []).append(donor)
    votes = {}
    for func in asm_functions(binary.name):
        words = binary.target(func)[1]
        for _, _, _, theirs, refs in shapes.get(twins.analyse(words)[0], ()):
            for symbol, found in addresses(refs, align(theirs, words), words)[0].items():
                if symbol in HELPERS:
                    votes.setdefault(symbol, Counter()).update(found)
    learnt = {}
    for symbol, found in votes.items():
        if symbol not in binary.names:
            address = found.most_common(1)[0][0]
            learnt[address] = ALIASES.get(symbol, symbol)
            binary.names[symbol] = binary.names[learnt[address]] = address
    return learnt


def match(name, texts, donors, jobs):
    binary = core.Binary(name)
    helpers = learn_helpers(binary, donors)
    target = Target(binary)

    class Parsed(dict):
        def __missing__(self, file):
            self[file] = Donor(texts[file])
            return self[file]
    parsed = Parsed()

    exact, near, pool = {}, {}, []
    for donor in donors:
        words = donor[3]
        shape = twins.analyse(words)[0]
        exact.setdefault(shape, []).append(donor)
        near.setdefault(twins.loose(words), []).append(donor)
        b = [x >> 26 << 6 | (x & 63 if x >> 26 in (0, 0x11, 0x1C) else 0) for x in words[:core.trim(words)]]
        pool.append((donor, b, Counter(b)))

    work, climbs, fuzzy = [], {}, []
    for func in target.asm:
        words = binary.target(func)[1]
        shape = twins.analyse(words)[0]
        if len(shape) < 2:
            continue
        same = exact.get(shape, [])
        found = [Candidate(parsed, target, func, d) for d in same[:40]]
        found = sorted((c for c in found if c.text), key=lambda c: (not c.consistent, -c.agreed))
        work += [(func, c) for c in found]
        loose = near.get(twins.loose(words), [])
        others = [d for d in loose if d not in same]
        tries = {}
        for donor in same[:1] + others[:12]:
            pairs = twins.constants(masked(donor, words), words)
            if pairs:
                candidate = Candidate(parsed, target, func, donor)
                if candidate.text:
                    tries.setdefault(repr(pairs), (candidate, pairs))
        climbs[func] = list(tries.values())[:4]
        if len(shape) >= 8:
            fuzzy.append(func)

    results = {}            # func -> [(score, order, candidate, text)]

    def record(pairs, found):
        for (func, candidate), result in zip(pairs, found):
            score = result[func].score
            results.setdefault(func, []).append((score, len(results.get(func, [])), candidate, candidate.text))

    record(work, core.batch(binary, [(c.text, [f], None) for f, c in work], jobs))
    won = lambda f: any(r[0] == 0 for r in results.get(f, ()))
    with core.Engine(binary, jobs) as engine:
        for func, tries in climbs.items():
            if won(func):
                continue
            for candidate, pairs in tries:
                if text := twins.climb(engine, func, candidate.text, pairs):
                    results.setdefault(func, []).append((0, 0, candidate, text))
                    break
    loose = []
    for func in fuzzy:
        if won(func):
            continue
        for donor in similar(binary.target(func)[1], pool)[0]:
            candidate = Candidate(parsed, target, func, donor)
            if candidate.text:
                loose.append((func, candidate))
    if loose:
        record(loose, core.batch(binary, [(c.text, [f], None) for f, c in loose], jobs))

    write(name, target, results, helpers)


def masked(donor, ours):
    """The donor's words with the target's in the places that hold addresses."""
    words = list(donor[3])
    for i, *_ in donor[4]:
        if i < len(ours):
            words[i] = ours[i]
    return words


def write(name, target, results, helpers):
    directory, parked = OUT / name, OUT / f"{name}.near"
    for d in (directory, parked):
        shutil.rmtree(d, ignore_errors=True)
        d.mkdir(parents=True)
    names = [(a, s, "helper", "-") for a, s in helpers.items()]
    matched, size, close = 0, 0, 0
    starts = target_functions(target)
    for func, found in sorted(results.items()):
        address, words = target.binary.target(func)
        note = library_note(target.binary.name, address)
        wins = [r for r in found if r[0] == 0]
        # C pads a file to 8 bytes: it cannot end where the next function
        # starts 4 short of that
        if wins and (address + 4 * core.trim(words)) % 8 == 4 and address + 4 * core.trim(words) in starts:
            print(f"  {func}: matches, but the next function starts inside its padding")
        elif wins:
            wins.sort(key=lambda r: (not r[2].consistent, -r[2].agreed, r[2].donor[2], r[1]))
            _, _, best, text = wins[0]
            (directory / f"{func}.c").write_text(note + text)
            matched += 1
            size += 4 * core.trim(words)
            called = {r[2].donor[1] for r in wins if r[2].consistent}
            solid = len(words) >= 8 or 0xC in words or best.agreed
            if len(called) == 1 and best.consistent and solid:
                donor = next(iter(called))
                print(f"  {func} <- {donor} ({best.donor[0]})")
                names.append((address, donor, "function", func))
                for symbol, at in best.symbols.items():
                    names.append((at, symbol, "callee" if at in starts else "data", func))
            else:
                print(f"  {func} <- {', '.join(sorted({r[2].donor[1] for r in wins})[:6])}: no one name")
        else:
            score, _, best, text = min(found, key=lambda r: r[:2])
            if score < NEAR:
                (parked / f"{func}.c").write_text(f"{note}/* score {score} */\n{text}")
                close += 1
    lines = [f"{a:08X} {s} {kind} {func}" for a, s, kind, func in names if not PLACEHOLDER.fullmatch(s)]
    (OUT / f"{name}.names").write_text("".join(f"{x}\n" for x in sorted(set(lines))))
    print(f"{name}: {matched} matches ({size} bytes), {close} near, of {len(target.asm)} in assembly")


def target_functions(target):
    return {a for a, _ in target.binary.targets.values()}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("binary", nargs="+", choices=[b for b in BY_NAME if b != "modules"])
    ap.add_argument("--from", dest="tree", required=True)
    args = ap.parse_args()
    if not core.can_compile():
        for name in args.binary:            # what is fetched must be this run's
            shutil.rmtree(OUT / name, ignore_errors=True)
            shutil.rmtree(OUT / f"{name}.near", ignore_errors=True)
        destination = f"{remote.directory()}/{SHIPPED}"
        subprocess.run(["rsync", "-a", "--delete", "--delete-excluded", "--include=*/", "--include=*.[ch]",
                        "--exclude=*", "-e", " ".join(remote.ssh_command()), f"{args.tree}/src", f"{args.tree}/include",
                        f"{remote.host()}:{destination}/"], check=True)
        remote.forward("tools/fast/donors.py", [*args.binary, "--from", SHIPPED],
                       sources=[*core.ROOT.glob("src/*/*.c"), *core.ROOT.glob("config/*.yaml")],
                       fetch=["build/donors/*/", "build/donors/*.names"])
    jobs = int(os.environ.get("FAST_JOBS", 0)) or os.cpu_count()
    texts, donors = library(Path(args.tree).resolve(), jobs)
    for name in args.binary:
        match(name, texts, donors, jobs)


if __name__ == "__main__":
    main()
