#!/usr/bin/env python3
"""Try m2c's draft of every small function; keep the ones that already match.

    m2c_batch.py [--max-instructions N] <binary>...   (in the build container, after `make split`)

A kept function is written to src/ only if the file it lands in compiles to
exactly the disc's code (and jump tables and strings, whose place in the config
is then set). Run `make check` afterwards.
"""

import argparse
import multiprocessing
import os
import re
import struct
import subprocess
import tempfile
from pathlib import Path

import layout
from binaries import BY_NAME
from decomp import (JUMP_TABLE, ROOT, Comparison, add, asm_functions, defined_in, m2c,
                    rodata_blocks, size_of)

HEADER = '#include "common.h"\n'
SMALL_DATA = "/* G: 8 */\n"   # for code that addresses data through $gp
FIELD = re.compile(r"M2C_FIELD\(")


def rewrite_fields(code):
    """M2C_FIELD(p, T *, n) -> *(T *)((u8 *)(p) + n)"""
    while m := FIELD.search(code):
        depth, i, parts, last = 1, m.end(), [], m.end()
        while depth:
            c = code[i]
            depth += c == "("
            depth -= c == ")"
            if c == "," and depth == 1:
                parts.append(code[last:i].strip())
                last = i + 1
            i += 1
        parts.append(code[last:i - 1].strip())
        pointer, kind, offset = parts
        code = code[:m.start()] + f"(*({kind})((u8 *)({pointer}) + {offset}))" + code[i:]
    return code


# the compiler's own names for double arithmetic, which no C calls by name
SOFT_CAST = {"fptodp": "(double)", "litodp": "(double)(s32)", "dptofp": "(f32)", "dptoli": "(s32)"}
SOFT_BINARY = {"dpadd": "+", "dpsub": "-", "dpmul": "*", "dpdiv": "/"}
SOFT_CALL = re.compile(r"\b(fptodp|litodp|dptofp|dptoli|dpadd|dpsub|dpmul|dpdiv|dpcmp)\(")


def arguments_at(code, start):
    """The arguments of a call whose "(" ends at `start`, and where it ends."""
    depth, i, parts, last = 1, start, [], start
    while depth:
        c = code[i]
        depth += c == "("
        depth -= c == ")"
        if c == "," and depth == 1:
            parts.append(code[last:i].strip())
            last = i + 1
        i += 1
    parts.append(code[last:i - 1].strip())
    return parts, i


CONSTANT = re.compile(r"(0x[0-9A-F]+|\d+)(?: << (0x[0-9A-F]+|\d+))?")


def double_constant(text):
    """A double m2c wrote as the integer with its bits, as a number; or None."""
    if not (m := CONSTANT.fullmatch(text.strip("() "))):
        return None
    bits = int(m.group(1), 0) << int(m.group(2) or "0", 0)
    if bits >> 64 or bits and bits < 1 << 52:
        return None
    return repr(struct.unpack("<d", bits.to_bytes(8, "little"))[0])


def soft_doubles(declarations, definition):
    """Calls of the double routines back into double arithmetic."""
    if not SOFT_CALL.search(definition):
        return declarations, definition
    at = len(definition)
    doubles = set()
    while found := list(SOFT_CALL.finditer(definition, 0, at)):
        m = found[-1]          # innermost first
        parts, end = arguments_at(definition, m.end())
        name, at = m.group(1), m.start()
        operands = [] if name in ("fptodp", "litodp") else parts
        doubles.update(p for p in operands if re.fullmatch(r"[A-Za-z_]\w*", p))
        if operands:
            parts = [double_constant(p) or p for p in parts]
        if name in SOFT_CAST and len(parts) == 1:
            new = f"({SOFT_CAST[name]} ({parts[0]}))"
        elif name in SOFT_BINARY and len(parts) == 2:
            new = f"(({parts[0]}) {SOFT_BINARY[name]} ({parts[1]}))"
        elif name == "dpcmp" and len(parts) == 2 and (c := re.match(r" (<|<=|>|>=|==|!=) 0\b", definition[end:])):
            new = f"(({parts[0]}) {c.group(1)} ({parts[1]}))"
            end += c.end()
        else:
            continue
        if name not in ("dptofp", "dptoli", "dpcmp"):      # the result is one
            if held := re.search(r"\b(\w+) = $", definition[:m.start()]):
                doubles.add(held.group(1))
        definition = definition[:m.start()] + new + definition[end:]
    declarations = [d for d in declarations if not SOFT_CALL.search(d)]
    # what is copied into a double is one too
    for target, source in re.findall(r"^\s+(\w+) = (\w+);$", definition, re.M)[::-1]:
        if target in doubles and re.match(r"(D|temp|var)_", source):
            doubles.add(source)
    for n in doubles:
        definition = re.sub(rf"^(\s+)(?:s32|u32|s64|f32|f64) {n};$", rf"\1double {n};", definition, flags=re.M)
        definition = re.sub(rf"\b{n} = ([^;]+);",
                            lambda m: f"{n} = {double_constant(m.group(1)) or m.group(1)};", definition)
        declarations = [re.sub(rf"^extern (?:s32|u32|s64|f64) {n};$", f"extern double {n};", d)
                        for d in declarations]
    return declarations, definition


def draft(name, body, blocks, options=()):
    """(declarations, definition) from m2c, or None."""
    run = m2c(name, body, blocks, ["--valid-syntax", *options], timeout=60)
    code = run.stdout
    if run.returncode or "M2C_ERROR" in code or "Decompilation failure" in code:
        return None
    code = re.sub(r"/\*.*?\*/", "", code, flags=re.S)
    code = re.sub(r"[ \t]*//.*$", "", code, flags=re.M)
    # an unknown return type is a function nothing uses the value of
    code = re.sub(r"^M2C_UNK (?=\w+\()", "void ", code, flags=re.M)
    code = re.sub(r"\bM2C_UNK(8|16|32|64)\b", r"s\1", code)
    code = rewrite_fields(code.replace("M2C_UNK", "s32")).replace("NULL", "0")
    # a call through a pointer whose type m2c couldn't tell
    code = re.sub(r"\*\((?:void|s32) \*\)(0x10[0-9A-F]{4})\(", r"(*(s32 (**)())\1)(", code)
    # a call through a pointer at a fixed address needs parentheses
    code = re.sub(r"\*\(([\w \*]+\(\*\*\)\([^()]*\))\)(0x[0-9A-F]+)\(", r"(*(\1)\2)(", code)
    start = re.search(rf"^[\w \*]*\b{name}\([^;]*\{{", code, re.M)
    if not start:
        return None
    declarations = [d.strip() for d in code[:start.start()].split("\n") if d.strip()]
    declarations = [d if d.startswith("extern") else "extern " + d for d in declarations]
    declarations = [d for d in declarations if not re.search(rf"\b{name}\(", d)]
    definition = code[start.start():].strip() + "\n"
    definition = bitwise(definition)
    definition = definition.replace("*(void *)", "*(s32 *)")
    definition = re.sub(r"\((s32|void) \(\*\)(\([^()]*\))\)(0x[0-9A-F]+)\(", r"(*(s32 (**)\2)\3)(", definition)
    # an address computed as a number is dereferenced as if it were a pointer
    definition = re.sub(r"(?<![\w\)\]] )\*\((?=0x[0-9A-F]+ \+ )", "*(s32 *)(", definition)
    # m2c calls the stack frame sp: it is the locals, below the saved registers
    saved = [int(m.group(1), 16) for line in body if (m := re.search(r"\bsd\s+\$\w+, (0x\w+)\(\$sp\)", line))]
    frame = min(saved, default=0)
    if re.search(r"(?<![\w.>])sp\b(?!\w)", definition):
        if not frame:
            return None
        definition = definition.replace("{\n", f"{{\n    u8 sp[{frame}];\n", 1)
    if frame:
        definition = stack_slots(definition, frame)
    return soft_doubles(declarations, definition)


def bitwise(definition):
    """M2C_BITWISE(T, x): the same bits seen as a T."""
    while m := re.search(r"M2C_BITWISE\(", definition):
        (kind, value), end = arguments_at(definition, m.end())
        if kind == "f32" and re.fullmatch(r"0x[0-9A-F]+|\d+", value):
            new = repr(struct.unpack("<f", struct.pack("<I", int(value, 0) & 0xFFFFFFFF))[0]) + "f"
        elif re.fullmatch(r"[A-Za-z_]\w*", value):
            new = f"(*({kind} *)&{value})"
        else:
            new = f"(({kind}) ({value}))"
        definition = definition[:m.start()] + new + definition[end:]
    return definition


def stack_slots(definition, size, declared_too=False):
    """m2c's spNN variables that it did not declare (they lie in what it also
    addresses as the frame) as places in one array; with `declared_too`, all of
    them, so that the frame has one layout."""
    declared = dict((name, kind) for kind, name in
                    re.findall(r"^\s+([A-Za-z_]\w*(?: \*+)?) ?(sp[0-9A-F]+);$", definition, re.M))
    used = set(re.findall(r"(?<![\w.>])sp[0-9A-F]+\b", definition))
    slots = {n for n in used if declared_too or n not in declared}
    if not slots or (declared_too and not declared):
        return definition
    for name in sorted(slots):
        kind = declared.get(name, "s32").strip()
        place = f"(sp + 0x{name[2:]})"
        definition = re.sub(rf"^\s+{re.escape(kind)} ?{name};\n", "", definition, flags=re.M)
        definition = re.sub(rf"(?<![\w&])&{name}\b", place, definition)
        definition = re.sub(rf"(?<![\w.>]){name}\b", f"(*({kind} *){place})", definition)
    if not re.search(r"^\s+u8 sp\[", definition, re.M):
        definition = definition.replace("{\n", f"{{\n    u8 sp[{size}];\n", 1)
    return definition


def int_derefs(definition, kind):
    """`*(a + b)` where neither is a pointer: load a `kind` there."""
    out, last = [], 0
    for m in re.finditer(r"(?<![\w\)\]] )(?<![\w\)\]])\*\((?!\w+ \*|\w+ \(\*)", definition):
        out.append(definition[last:m.start()] + f"*({kind} *)(")
        last = m.end()
    return "".join(out) + definition[last:]


def unscaled(definition):
    """m2c sometimes counts a typed pointer's steps in bytes; count elements."""
    sizes = {"s16": 2, "u16": 2, "s32": 4, "u32": 4, "f32": 4, "s64": 8}
    for kind, name in re.findall(r"\b(s16|u16|s32|u32|f32|s64) \*(\w+)", definition):
        definition = re.sub(rf"(?<![\w*])({name} [+-]= )(0x[0-9A-F]+|\d+)\b",
                            lambda m: m.group(1) + str(int(m.group(2), 0) // sizes[kind]), definition)
    return definition


def variants_of(declarations, definition):
    """Ways to say the same draft; m2c can't see what decides between them."""
    found = [(declarations, definition)]
    # a tail call's value may or may not be returned
    if m := re.match(r"(?!void )[\w \*]+?\b(\w+\()", definition):
        body = re.sub(r"\breturn (\w+\()", r"\1", definition)
        found.append((declarations, "void " + body[m.start(1):]))
    # a global that is dereferenced is a pointer
    pointers = [re.sub(r"^extern (?:s32|u32) (D_\w+);$", r"extern u8 *\1;", d)
                if (m := re.match(r"extern \w+ (D_\w+);$", d))
                and re.search(rf"\*\({m.group(1)}\b|{m.group(1)} \+ |\+ {m.group(1)}\)", definition) else d
                for d in declarations]
    if pointers != declarations:
        found += [(pointers, f) for _, f in found[:]]
    found += [(d, unscaled(f)) for d, f in found if unscaled(f) != f]
    # loads through numbers, at the widths they may have
    found += [(d, int_derefs(f, kind)) for d, f in found[:1] for kind in ("s32", "u8", "u16", "s16")
              if int_derefs(f, kind) != f]
    if m := re.search(r"^\s+u8 sp\[(\d+)\];$", definition, re.M):
        found += [(d, one) for d, f in found[:1] if (one := stack_slots(f, m.group(1), True)) != f]
    # the sources seem to lack prototypes: functions return int whether or not
    # the value is used, and take what they are given
    def as_int(declarations, definition):
        return ([re.sub(r"^extern void (?=\w+\()", "extern s32 ", d) for d in declarations],
                definition.replace("(*(void (**)", "(*(s32 (**)"))

    def unprototyped(declarations, definition):
        return ([re.sub(r"^(extern [\w \*]+?\b\w+)\([^()]*\);$", r"\1();", d) for d in declarations], definition)

    # calls through a fixed address: m2c types each from its own arguments,
    # which need not agree with each other
    def untyped_pointers(declarations, definition):
        return declarations, re.sub(r"(\(\*\*?\w*\))\([^()]+\)([);])", r"\1()\2", definition)

    for change in (as_int, unprototyped, untyped_pointers):
        for d, f in found[:]:
            if (new := change(d, f)) not in found:
                found.append(new)
    return found


def assemble_file(text, declarations, definition):
    """`text` with the new declarations after the existing ones and the function appended."""
    new = [d for d in declarations if d not in text]
    if new:
        lines = text.split("\n")
        at = max(i for i, l in enumerate(lines) if l.startswith(("#include", "extern"))) + 1
        if lines[at - 1].startswith("#include"):
            new = [""] + new
        lines[at:at] = new
        text = "\n".join(lines)
    return text.rstrip("\n") + "\n\n" + definition


def builds_and_matches(binary, text, wanted, path):
    """The comparison of `text` as the file `path`, if everything in it is the
    disc's; else None."""
    with tempfile.TemporaryDirectory() as workdir:
        source = Path(workdir) / path.name
        source.write_text(text)
        # compiler messages from failed guesses are noise
        saved = os.dup(2)
        with open(os.devnull, "w") as null:
            os.dup2(null.fileno(), 2)
            try:
                c = Comparison(binary, source, workdir)
            except (subprocess.CalledProcessError, SystemExit, ValueError):
                return None
            finally:
                os.dup2(saved, 2)
                os.close(saved)
        found = {name: disc == ours and not unknown for name, _, disc, ours, unknown, _ in c.functions()}
        if c.object.own_data() or c.rodata_problem() or not all(found.values()) or not wanted <= set(found):
            return None
        return c


def uses_gp(body):
    return any("%gp_rel(" in line for line in body)


def attempt(job):
    binary, name, body, blocks = job
    try:
        found = draft(name, body, blocks)
    except (subprocess.TimeoutExpired, ValueError, IndexError):
        return name, None
    if not found:
        return name, None
    declarations, definition = found
    header = HEADER + (SMALL_DATA if uses_gp(body) else "")
    for d, f in variants_of(declarations, definition):
        text = assemble_file(header, d, f)
        if builds_and_matches(binary, text, {name}, Path("t.c")):
            return name, (d, f)
    return name, None


def keep(binary, path, text, comparison):
    """Write the file and place its .rodata; False if that can't be done."""
    try:
        layout.place(binary, path.stem, comparison.rodata_offsets())
    except ValueError:
        return False
    path.write_text(text)
    return True


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--max-instructions", type=int, default=120)
    ap.add_argument("--range", help="only addresses FROM:TO, in hex")
    ap.add_argument("--skip", action="append", default=[], help="not addresses FROM:TO, in hex")
    ap.add_argument("--tables", action="store_true", help="only functions with jump tables")
    ap.add_argument("binaries", nargs="+", choices=list(BY_NAME))
    args = ap.parse_args()
    for binary in args.binaries:
        b = BY_NAME[binary]
        functions = asm_functions(binary)
        blocks = rodata_blocks(binary)
        low, _, high = (args.range or "0:0xFFFFFFFF").partition(":")
        skip = [tuple(int(x, 16) for x in s.split(":")) for s in args.skip]
        jobs = [(binary, name, body, blocks)
                for name, (address, body) in functions.items()
                # not the crt0
                if address - b.vram >= 0x40 and size_of(body) <= 4 * args.max_instructions
                and int(low, 16) <= address < int(high, 16)
                and not any(a <= address < z for a, z in skip)
                and (not args.tables or any(JUMP_TABLE.search(x) for x in body))]
        with multiprocessing.Pool() as pool:
            found = {n: r for n, r in pool.map(attempt, jobs, chunksize=4) if r}
        done = 0
        for name in sorted(found, key=lambda n: functions[n][0]):
            address = functions[name][0]
            declarations, definition = found[name]
            config = ROOT / f"config/{binary}.yaml"
            before = config.read_text()
            add(binary, name, functions)
            start = address - b.vram
            owner = [n for o, n in re.findall(r"\[0x([0-9A-F]+), c, (\w+)\]", config.read_text())
                     if int(o, 16) <= start][-1]
            path = ROOT / f"src/{binary}/{owner}.c"
            text = assemble_file(path.read_text(), declarations, definition)
            if uses_gp(functions[name][1]) and SMALL_DATA not in text:
                text = text.replace(HEADER, HEADER + SMALL_DATA)
            if c := builds_and_matches(binary, text, set(defined_in(text)), path):
                if keep(binary, path, text, c):
                    done += 1
                    continue
            # its declarations or .rodata clash with the file before it:
            # a file of its own
            config.write_text(before)
            add(binary, name, functions, join=False)
            path = ROOT / f"src/{binary}/{address:X}.c"
            header = HEADER + (SMALL_DATA if uses_gp(functions[name][1]) else "")
            text = assemble_file(header, declarations, definition)
            if (c := builds_and_matches(binary, text, {name}, path)) and keep(binary, path, text, c):
                done += 1
                continue
            config.write_text(before)
            if not before.count(f", c, {address:X}]"):
                path.unlink()
        print(f"{binary}: {done} of {len(jobs)} drafts match", flush=True)


if __name__ == "__main__":
    main()
