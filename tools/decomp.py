#!/usr/bin/env python3
"""Working on one function at a time. Run in the build container after `make split`.

    decomp.py list <binary> [-n N]        functions still in assembly, smallest first
    decomp.py status <binary>             every function in address order
    decomp.py asm <binary> <func>         show a function's assembly
    decomp.py draft <binary> <func>       m2c's first attempt at its C
    decomp.py add <binary> <func>...      give the functions a C file in config/<binary>.yaml
    decomp.py diff <binary> <func|file>...  compile just those files and compare with the disc
    decomp.py remove <binary> <func|file>...  give functions (or files) back to the assembly
    decomp.py rodata <binary> [<func|file>...]
                                          place matching files' .rodata in the config

<binary> is main, field, battle, title, movie, ending or copylogo.
"""

import argparse
import contextlib
import difflib
import io
import multiprocessing
import re
import signal
import subprocess
import sys
import tempfile
from pathlib import Path

import layout
from binaries import BY_NAME, with_shared_functions
from compile import compile_c
from match import Object, resolver, symbol_table, words_of

ROOT = Path(__file__).resolve().parent.parent
SEGMENT = re.compile(r"^      - \[0x([0-9A-F]+), (asm|c), (\w+)\]\n$")
DEFINITION = re.compile(r"^(?!extern|typedef)[A-Za-z_][\w \*]*?\b(\w+)\([^;{]*(?:\)\s*)?\{", re.M)
JUMP_TABLE = re.compile(r"\bjr\s+\$(?!ra)")
# splat writes the R5900's float to int conversion as a .word, which m2c skips:
# every (s32) cast would be missing from the draft. It truncates.
CVT_WORD = re.compile(r"\.word +0x[0-9A-F]+ +# cvt\.w\.s +(\$f\d+, \$f\d+).*")


def segments(binary):
    """[(start, end, "asm" or "c", name)] of the code, in file offsets."""
    if binary == "modules":     # no config: a file per function, in C if it exists
        return []
    lines = (ROOT / f"config/{binary}.yaml").read_text().splitlines()
    found = []
    for i, line in enumerate(lines):
        if m := SEGMENT.match(line + "\n"):
            following = next(x for x in lines[i + 1:] if x.lstrip().startswith(("- [", "- name")))
            found.append((int(m.group(1), 16), int(re.search(r"0x([0-9A-F]+)", following).group(1), 16),
                          m.group(2), m.group(3)))
    return found


def in_c(binary):
    """True for addresses that a C file of the config covers."""
    if binary == "modules":
        written = {int(p.stem, 16) for p in (ROOT / "src/modules").glob("*.c")}
        return written.__contains__
    vram = BY_NAME[binary].vram
    ranges = [(vram + a, vram + b) for a, b, kind, _ in segments(binary) if kind == "c"]
    return lambda address: any(a <= address < b for a, b in ranges)


def asm_functions(binary):
    """name -> (address, lines) for every function still in assembly."""
    sources = sorted((ROOT / f"asm/{binary}").glob("*.s"))
    if not sources:
        sys.exit(f"asm/{binary} is empty: run make split")
    covered = in_c(binary)
    found = {}
    for source in sources:
        current = None
        for line in source.read_text().splitlines():
            if line.startswith("glabel "):
                current, body = line.split()[1], []
            elif current and line.startswith("endlabel "):
                address = next(int(x.split()[2], 16) for x in body if x.lstrip().startswith("/*"))
                if not covered(address):
                    found[current] = (address, body)
                current = None
            elif current:
                body.append(line)
    join_split(binary, found)
    return found


def join_split(binary, found):
    """splat ends a function at a `jr $ra` in its middle when a jump table is
    all that leads past it: put those pieces back together."""
    blocks = None
    order = sorted(found, key=lambda n: found[n][0])
    for i, name in enumerate(order):
        if name not in found:
            continue
        address, body = found[name]
        tables = set(re.findall(r"%lo\((jtbl_\w+)\)", "\n".join(body)))
        if not tables:
            continue
        blocks = blocks if blocks is not None else rodata_blocks(binary)
        furthest = max((int(x, 16) for t in tables
                        for x in re.findall(r"\.word (?:\.L|func_)([0-9A-F]{8})", blocks.get(t, ""))), default=0)
        for following in order[i + 1:]:
            if found[following][0] > furthest:
                break
            start, piece = found.pop(following)
            body = body + [f"  .L{start:08X}:"] + piece
        found[name] = (address, body)


def size_of(body):
    return 4 * sum(1 for line in body if line.lstrip().startswith("/*"))


def lookup(functions, name):
    if name not in functions:
        sys.exit(f"{name}: not a function still in assembly")
    return functions[name]


def address_of(binary, name, names=None):
    if m := re.fullmatch(r"func_([0-9A-F]{8})", name):
        return int(m.group(1), 16)
    names = names or symbol_table(binary)
    if name in names:
        return names[name]
    sys.exit(f"{name}: no address known")


def defined_in(text):
    text = re.sub(r"/\*.*?\*/|//[^\n]*", "", with_shared_functions(text), flags=re.S)
    # inlined into their callers: there is no function of theirs on the disc
    return DEFINITION.findall(re.sub(r"^(?:static (?:inline|__inline__)|(?:inline|__inline__) static) [^;{]*\{.*?^\}", "", text, flags=re.M | re.S))


def cmd_list(args):
    functions = asm_functions(args.binary)
    for name, (_, body) in sorted(functions.items(), key=lambda f: (size_of(f[1][1]), f[1][0]))[:args.n]:
        print(f"{name:40} {size_of(body):6}")


def all_functions(binary):
    """[(address, size, name, state, C file or None, has a jump table)]."""
    vram = BY_NAME[binary].vram
    names = symbol_table(binary)
    found = [(address, size_of(body), name, "asm", None, any(JUMP_TABLE.search(x) for x in body))
             for name, (address, body) in asm_functions(binary).items()]
    for start, end, kind, file in segments(binary):
        if kind != "c":
            continue
        path = ROOT / f"src/{binary}/{file}.c"
        inside = sorted((address_of(binary, n, names), n) for n in defined_in(path.read_text()))
        for i, (address, name) in enumerate(inside):
            next_start = inside[i + 1][0] if i + 1 < len(inside) else vram + end
            found.append((address, next_start - address, name, "C", file, False))
    return sorted(found)


def cmd_status(args):
    functions = all_functions(args.binary)
    low, _, high = (args.range or "0:0xFFFFFFFF").partition(":")
    shown = [f for f in functions if int(low, 16) <= f[0] < int(high, 16)]
    for address, size, name, state, file, table in shown:
        if args.asm and state == "C":
            continue
        where = f"src/{args.binary}/{file}.c" if file else ("jump table" if table else "")
        print(f"{address:08X} {size:6} {state:3} {name:40} {where}".rstrip())
    matched = [f for f in shown if f[3] == "C"]
    total = sum(f[1] for f in shown)
    print(f"{len(matched)} / {len(shown)} functions, {sum(f[1] for f in matched)} / {total} bytes in C")


def function_text(name, body):
    return f"glabel {name}\n" + "\n".join(body) + f"\nendlabel {name}\n"


def cmd_asm(args):
    print(function_text(args.func, lookup(asm_functions(args.binary), args.func)[1]), end="")


def rodata_blocks(binary):
    """name -> the assembly of each item of the binary's .rodata."""
    found = {}
    for source in (ROOT / f"asm/{binary}/data").glob("*.rodata.s"):
        for m in re.finditer(r"^dlabel (\w+)\n.*?^enddlabel \1\n", source.read_text(errors="replace"),
                             re.M | re.S):
            found[m.group(1)] = m.group(0)
    return found


def for_m2c(assembly):
    """The function as m2c can read it."""
    assembly = CVT_WORD.sub(r"trunc.w.s \1", assembly)
    # m2c does not know the unaligned 64-bit pairs that copy structs: the
    # aligned instruction at the lower address says the same to a reader
    assembly = re.sub(r"\b(ld|sd)l(\s+)\$\w+, .*", "nop", assembly)
    return re.sub(r"\b(ld|sd)r\b", r"\1", assembly)


def run_m2c(arguments, timeout=None):
    """m2c as a library: it keeps the parsed --context for the next call, which
    is most of the time of a run that has a large one."""
    try:
        from m2c.main import parse_flags, run
    except ImportError:
        return subprocess.run(["m2c", *arguments], capture_output=True, text=True, timeout=timeout)

    def expire(*_):
        raise subprocess.TimeoutExpired("m2c", timeout)

    out, err = io.StringIO(), io.StringIO()
    previous = signal.signal(signal.SIGALRM, expire) if timeout else None
    try:
        if timeout:
            signal.setitimer(signal.ITIMER_REAL, timeout)
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            status = run(parse_flags(arguments))
    except RecursionError as e:
        status = 1
        print(e, file=err)
    finally:
        if timeout:
            signal.setitimer(signal.ITIMER_REAL, 0)
            signal.signal(signal.SIGALRM, previous)
    return subprocess.CompletedProcess(arguments, status, out.getvalue(), err.getvalue())


def m2c(name, body, blocks, options=(), timeout=None):
    """m2c's run on a function. It gets the jump tables; strings are kept from
    it, so that they come out as names, which become STR_."""
    used = set(re.findall(r"%(?:hi|lo)\((\w+)\)", "\n".join(body)))
    # in a function splat had split, a table may name a piece by its old label
    tables = [re.sub(r"\.word func_([0-9A-F]{8})", r".word .L\1", blocks[n])
              for n in sorted(used) if n.startswith("jtbl_") and n in blocks]
    strings = [n for n in used if n.startswith("D_") and n in blocks and ".asciz" in blocks[n]]
    with tempfile.NamedTemporaryFile("w", suffix=".s") as f:
        if tables:
            f.write(".section .rodata\n" + "".join(tables) + ".section .text\n")
        f.write(for_m2c(function_text(name, body)))
        f.flush()
        run = run_m2c(["--target", "mipsee-gcc-c", *options, f.name], timeout)
    for string in strings:
        run.stdout = re.sub(rf"^.*\bextern\b.*\b{string}\b.*\n", "", run.stdout, flags=re.M)
        run.stdout = re.sub(rf"&?\b{string}\b", "STR_" + string[2:], run.stdout)
    return run


def cmd_draft(args):
    body = lookup(asm_functions(args.binary), args.func)[1]
    run = m2c(args.func, body, rodata_blocks(args.binary))
    print(run.stdout + run.stderr, end="")


def add(binary, name, functions, join=True):
    """Cut the function out of its asm segment into a C file (the one before it
    when that ends where the function starts, unless join is False)."""
    address, body = lookup(functions, name)
    b = BY_NAME[binary]
    start = address - b.vram
    end = start + size_of(body)
    image = (ROOT / "disc" / ("main.rom" if binary == "main" else b.path)).read_bytes()
    # hand-written code: the next function can follow inside what would be padding
    unpadded = start % 8 != 0 or any(image[end:(end + 7) & ~7])
    if not unpadded:
        end = (end + 7) & ~7
    path = ROOT / f"config/{binary}.yaml"
    lines = path.read_text().splitlines(True)
    found = [(i, int(m.group(1), 16), m.group(2), m.group(3))
             for i, line in enumerate(lines) if (m := SEGMENT.match(line))]
    k = max(k for k, s in enumerate(found) if s[1] <= start)
    index, seg_start, kind, seg_name = found[k]
    if kind != "asm":
        sys.exit(f"{name}: already in a C file")
    # where this segment ends: the next subsegment of any kind
    following = next(line for line in lines[index + 1:] if line.lstrip().startswith(("- [", "- name")))
    seg_end = int(re.search(r"0x([0-9A-F]+)", following).group(1), 16)

    new = []
    if start > seg_start:
        new.append((seg_start, "asm", seg_name))
    previous = found[k - 1] if k else None
    if join and start % 8 == 0 and start == seg_start and previous and previous[2] == "c":
        c_name = previous[3]
    else:
        c_name = f"{address:X}"
        new.append((start, "c", c_name))
    # what follows stays where it is, including padding a compiler wouldn't add
    if end < seg_end:
        new.append((end, "asm", f"{b.vram + end:X}"))
    lines[index:index + 1] = [f"      - [0x{o:06X}, {t}, {n}]\n" for o, t, n in new]
    path.write_text("".join(lines))
    source = ROOT / f"src/{binary}/{c_name}.c"
    source.parent.mkdir(parents=True, exist_ok=True)
    if not source.exists():
        source.write_text('#include "common.h"\n')
    if unpadded and (text := source.read_text()).find("/* unpadded text */\n") < 0:
        source.write_text("/* unpadded text */\n" + text)
    print(f"{name}: write it in {source.relative_to(ROOT)}")


def without(text, name):
    """`text` minus the definition of `name`."""
    start = next(m.start() for m in DEFINITION.finditer(text) if m.group(1) == name)
    end = text.index("\n}\n", start) + 3
    return text[:start].rstrip("\n") + "\n" + text[end:]


def remove(binary, source, names):
    """Give functions of a C file back to the assembly: the last ones of the
    file (which stays), or all of it (which is deleted)."""
    defined = defined_in(source.read_text())
    keep = [n for n in defined if n not in names]
    if keep and defined[:len(keep)] != keep:
        sys.exit(f"{source.name}: only its last functions can be removed, or all of {', '.join(defined)}")
    b = BY_NAME[binary]
    path = ROOT / f"config/{binary}.yaml"
    if not any(s[2] == "c" and s[3] == source.stem for s in segments(binary)):
        sys.exit(f"{source.stem}: no such C file in the config")
    layout.place(binary, source.stem, None)
    lines = path.read_text().splitlines(True)
    k, start = next((i, int(m.group(1), 16)) for i, line in enumerate(lines)
                    if (m := SEGMENT.match(line)) and m.group(2) == "c" and m.group(3) == source.stem)

    def is_asm(i):
        m = SEGMENT.match(lines[i])
        return m and m.group(2) == "asm"

    if keep:
        start = address_of(binary, defined[len(keep)]) - b.vram
    end = k + 2 if is_asm(k + 1) else k + 1
    new = [] if not keep and is_asm(k - 1) else [f"      - [0x{start:06X}, asm, {b.vram + start:X}]\n"]
    lines[k + 1 if keep else k:end] = new
    path.write_text("".join(lines))
    if keep:
        text = source.read_text()
        for name in defined[len(keep):]:
            text = without(text, name)
        source.write_text(text)
    else:
        source.unlink()


def cmd_remove(args):
    sources = {}
    for item in args.funcs:
        source = source_of(args.binary, item)
        sources.setdefault(source, set()).update(defined_in(source.read_text()) if is_file(source, item) else [item])
    for source, names in sorted(sources.items()):
        remove(args.binary, source, names)
        print(f"removed {', '.join(sorted(names))} from {source.relative_to(ROOT)}"
              + (f"; run decomp.py rodata {args.binary} {source.relative_to(ROOT)}" if source.exists() else ""))


def cmd_add(args):
    functions = asm_functions(args.binary)
    for name in sorted(args.funcs, key=lambda n: lookup(functions, n)[0]):
        add(args.binary, name, functions)
    print("then: decomp.py diff, decomp.py rodata if it has any, make check")


def source_of(binary, item):
    """The C file that is `item` (a path, or a file's name without .c) or that
    defines the function `item`."""
    if item.endswith(".c"):
        return ROOT / item
    for path in sorted((ROOT / f"src/{binary}").glob("*.c")):
        if item in defined_in(path.read_text()):
            return path
    if (path := ROOT / f"src/{binary}/{item}.c").exists():
        return path
    sys.exit(f"{item}: no definition in src/{binary}/, and no such file")


def is_file(source, item):
    """Whether `item`, which source_of took to `source`, means the whole file."""
    return item.endswith(".c") or (item == source.stem and item not in defined_in(source.read_text()))


def shape(word):
    """An instruction without its immediate, for lining up two versions."""
    op = word >> 26
    if op == 0 or (op == 0x11 and (word >> 21) & 0x1F != 8):
        return word
    if op in (2, 3):
        return op
    return word >> 16


class Comparison:
    """One C file compiled and set against the disc."""

    def __init__(self, binary, source, workdir):
        self.binary, self.source = binary, source
        self.b = BY_NAME[binary]
        self.image = (ROOT / "disc" / ("main.rom" if binary == "main" else self.b.path)).read_bytes()
        self.names = symbol_table(binary)
        obj = Path(workdir) / f"{source.stem}.o"
        self.compile(source, obj, 0)
        # jump tables are aligned by where the .rodata is, so build again for it
        if self.rodata_at is not None and self.rodata_at % 16:
            self.compile(source, obj, self.rodata_at % 16)

    def compile(self, source, obj, skew):
        compile_c(source, obj, skew=skew, binary=self.binary)
        o = self.object = Object(obj)
        self.addresses = {n: address_of(self.binary, n, self.names) for n in o.functions}
        self.ends = self.original_ends()
        self.disc = {}      # name -> the disc's words
        for name, (at, size) in o.functions.items():
            start = self.addresses[name] - self.b.vram
            stop = self.ends.get(name, self.addresses[name] + size) - self.b.vram
            words = words_of(self.image[start:stop])
            # padding up to the next function's alignment is not part of it
            while len(words) > size // 4 and words[-1] == 0:
                words.pop()
            self.disc[name] = words
        theirs = {}
        for name, (at, size) in o.functions.items():
            ours = o.text[at // 4:(at + size) // 4]
            matcher = difflib.SequenceMatcher(a=[shape(w) for w in self.disc[name]],
                                              b=[shape(w) for w in ours], autojunk=False)
            for i, j, n in matcher.get_matching_blocks():
                theirs.update((at + 4 * (j + k), self.disc[name][i + k]) for k in range(n))
        self.rodata_at, self.disagreeing = o.rodata_base(theirs)

    def original_ends(self):
        """Where the disc's functions of this file end, as the config has it."""
        for start, end, kind, name in segments(self.binary):
            if kind == "c" and name == self.source.stem and self.source.parent == ROOT / f"src/{self.binary}":
                inside = sorted(self.addresses.values())
                return {n: next((x for x in inside if x > a), self.b.vram + end)
                        for n, a in self.addresses.items()}
        return {}

    def text_base(self, offset):
        """The address .text offset 0 would have for the code at `offset`."""
        name, (at, _) = max((f for f in self.object.functions.items() if f[1][0] <= offset),
                            key=lambda f: f[1][0])
        return self.addresses[name] - at

    def functions(self):
        """(name, address, disc words, our words, offsets unresolved, names at offsets)."""
        o = self.object
        words, unknown = o.relocate(self.text_base, self.rodata_at, resolver(self.addresses, self.names))
        notes = {offset: symbol for offset, _, symbol in o.relocs[".text"] if not symbol.startswith(".")}
        for name, (at, size) in sorted(o.functions.items(), key=lambda f: f[1][0]):
            span = range(at // 4, (at + size) // 4)
            disc = self.disc[name]
            ours = [words[k] for k in span]
            # nothing to say about a field whose name has no known address
            masked = {k - at // 4 for k in span if 4 * k in unknown}
            for k in masked:
                if k < len(disc) and shape(disc[k]) == shape(ours[k]):
                    ours[k] = disc[k]
            yield (name, self.addresses[name], disc, ours, {notes.get(at + 4 * k, "?") for k in masked},
                   {k - at // 4: notes[4 * k] for k in span if 4 * k in notes})

    def rodata_problem(self):
        """Why the file's .rodata is not the disc's, or None."""
        data = self.object.relocated_rodata(self.text_base, self.rodata_at,
                                            resolver(self.addresses, self.names))
        if not data:
            return None
        if self.rodata_at is None:
            return "nothing in the code says where it goes"
        if self.disagreeing:
            return f"{self.disagreeing} references disagree with it starting at {self.rodata_at:#x}"
        start = self.rodata_at - self.b.vram
        theirs = self.image[start:start + len(data)]
        if theirs != data:
            at = next((i for i, (x, y) in enumerate(zip(theirs, data)) if x != y), len(theirs))
            return f"differs from {self.rodata_at + at:#x} on"

    def rodata_offsets(self):
        """The piece of the config's .rodata region this file needs."""
        if not self.object.rodata:
            return None
        start = self.rodata_at - self.b.vram
        return start, (start + len(self.object.rodata) + 7) & ~7


def disassemble(words, address, workdir):
    raw = Path(workdir) / "words.bin"
    raw.write_bytes(b"".join(w.to_bytes(4, "little") for w in words))
    out = subprocess.run(["mips-linux-gnu-objdump", "-D", "-b", "binary", "-EL", "-m", "mips:5900",
                          "-z", f"--adjust-vma={address:#x}", raw],
                         check=True, capture_output=True, text=True).stdout
    return [m.group(1).replace("\t", " ")
            for m in re.finditer(r"^\s*[0-9a-f]+:\s+[0-9a-f]{8}\s+(.*)$", out, re.M)]


def side_by_side(disc, ours, address, notes, workdir, full):
    """(percentage equal, lines)."""
    left, right = disassemble(disc, address, workdir), disassemble(ours, address, workdir)
    matcher = difflib.SequenceMatcher(a=[shape(w) for w in disc], b=[shape(w) for w in ours], autojunk=False)
    rows, equal = [], 0
    for tag, i1, i2, j1, j2 in matcher.get_opcodes():
        for n in range(max(i2 - i1, j2 - j1)):
            i = i1 + n if i1 + n < i2 else None
            j = j1 + n if j1 + n < j2 else None
            if i is None:
                mark = ">"
            elif j is None:
                mark = "<"
            elif disc[i] == ours[j]:
                mark, equal = " ", equal + 1
            else:
                mark = "~" if tag == "equal" else "|"
            a = f"{4 * i:4x}: {left[i]}" if i is not None else ""
            b = right[j] + (f"  ; {notes[j]}" if j in notes else "") if j is not None else ""
            rows.append((mark, f"{mark} {a:46} {b}".rstrip()))
    if not full:
        keep = {k for i, (mark, _) in enumerate(rows) if mark != " " for k in range(i - 3, i + 4)}
        shown, last = [], -1
        for i, (_, line) in enumerate(rows):
            if i in keep:
                if i > last + 1:
                    shown.append("  ...")
                shown.append(line)
                last = i
    else:
        shown = [line for _, line in rows]
    return 100 * equal / max(len(disc), len(ours), 1), shown


def cmd_diff(args):
    failed = False
    with tempfile.TemporaryDirectory() as workdir:
        sources = {}    # source -> functions asked for (none: all of the file's)
        for item in args.funcs:
            source = source_of(args.binary, item)
            sources.setdefault(source, set()).update([] if is_file(source, item) else [item])
        for source, wanted in sources.items():
            c = Comparison(args.binary, source, workdir)
            for name, address, disc, ours, unknown, notes in c.functions():
                if wanted and name not in wanted:
                    continue
                percent, lines = side_by_side(disc, ours, address, notes, workdir, args.full)
                note = f" (not checked: {', '.join(sorted(unknown))})" if unknown else ""
                if disc == ours:
                    print(f"{name}: 100% matches, {4 * len(disc)} bytes{note}")
                    if not args.full:
                        continue
                else:
                    failed = True
                    print(f"{name}: {percent:.1f}% ({4 * len(disc)} bytes on the disc, "
                          f"{4 * len(ours)} compiled){note}")
                print(f"  {'disc':46} compiled")
                print("\n".join(lines))
            if extra := c.object.own_data():
                failed = True
                print(f"{source.name}: has {', '.join(extra)} of its own, which can't be placed")
            if c.object.rodata:
                problem = c.rodata_problem()
                if problem:
                    failed = True
                    print(f"{source.name}: .rodata {problem}")
                else:
                    placed = layout.read(args.binary)[2].get(source.stem) == c.rodata_offsets()
                    failed |= not placed
                    print(f"{source.name}: .rodata matches, {len(c.object.rodata)} bytes at {c.rodata_at:#x}"
                          + ("" if placed else
                             f" — not in the config: decomp.py rodata {args.binary} {source.relative_to(ROOT)}"))
    sys.exit(failed)


def rodata_of(job):
    """(C file name, offsets or None, what is wrong or None)."""
    binary, source = job
    try:
        with tempfile.TemporaryDirectory() as workdir:
            c = Comparison(binary, source, workdir)
            if not c.object.rodata:
                return source.stem, None, None
            if any(disc != ours for _, _, disc, ours, _, _ in c.functions()):
                return source.stem, None, "its code doesn't match yet"
            if problem := c.rodata_problem():
                return source.stem, None, f".rodata {problem}"
            return source.stem, c.rodata_offsets(), None
    except subprocess.CalledProcessError:
        return source.stem, None, "doesn't compile"


def cmd_rodata(args):
    if args.funcs:
        sources = sorted({source_of(args.binary, item) for item in args.funcs})
    else:
        sources = [ROOT / f"src/{args.binary}/{name}.c"
                   for _, _, kind, name in segments(args.binary) if kind == "c"]
    with multiprocessing.Pool() as pool:
        results = pool.map(rodata_of, [(args.binary, s) for s in sources])
    failed = False
    # removals first, so that a piece can move to where another was
    for name, piece, problem in sorted(results, key=lambda r: r[1] is not None):
        if problem:
            failed = True
            print(f"{name}.c: {problem}")
            continue
        if layout.place(args.binary, name, piece):
            print(f"{name}.c: " + (f".rodata at 0x{piece[0]:X}-0x{piece[1]:X} of the file" if piece
                                   else "has no .rodata any more"))
    sys.exit(failed)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(required=True)

    def command(name, run):
        p = sub.add_parser(name)
        p.set_defaults(run=run)
        p.add_argument("binary", choices=list(BY_NAME))
        return p

    command("list", cmd_list).add_argument("-n", type=int, default=40)
    p = command("status", cmd_status)
    p.add_argument("--asm", action="store_true", help="only what is still in assembly")
    p.add_argument("--range", help="addresses FROM:TO, in hex")
    command("asm", cmd_asm).add_argument("func")
    command("draft", cmd_draft).add_argument("func")
    command("add", cmd_add).add_argument("funcs", nargs="+")
    p = command("diff", cmd_diff)
    p.add_argument("funcs", nargs="+", metavar="func|file")
    p.add_argument("--full", action="store_true", help="show every instruction")
    command("remove", cmd_remove).add_argument("funcs", nargs="+", metavar="func|file")
    command("rodata", cmd_rodata).add_argument("funcs", nargs="*", metavar="func|file")
    args = ap.parse_args()
    args.run(args)


if __name__ == "__main__":
    main()
