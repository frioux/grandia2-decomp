#!/usr/bin/env python3
"""Working on one function at a time. Run in the build container after `make split`.

    decomp.py list <binary> [-n N]     functions still in assembly, smallest first
    decomp.py asm <binary> <func>      show a function's assembly
    decomp.py draft <binary> <func>    m2c's first attempt at its C
    decomp.py add <binary> <func>...   give the functions a C file in config/<binary>.yaml
    decomp.py diff <binary> <func>...  compile and compare with the disc's code

<binary> is main, field, battle, title, movie, ending or copylogo.
"""

import argparse
import difflib
import re
import subprocess
import sys
import tempfile
from pathlib import Path

from binaries import BY_NAME, MAIN_FILE_OFFSET
from compile import compile_c

ROOT = Path(__file__).resolve().parent.parent
SEGMENT = re.compile(r"^      - \[0x([0-9A-F]+), (asm|c), (\w+)\]\n$")


def asm_functions(binary):
    """name -> (address, lines) for every function still in assembly."""
    found = {}
    config = (ROOT / f"config/{binary}.yaml").read_text().splitlines(True)
    names = [m.group(3) for line in config if (m := SEGMENT.match(line)) and m.group(2) == "asm"]
    for name in names:
        current = None
        for line in (ROOT / f"asm/{binary}/{name}.s").read_text().splitlines():
            if line.startswith("glabel "):
                current, body = line.split()[1], []
            elif current and line.startswith("endlabel "):
                address = next(int(x.split()[2], 16) for x in body if x.lstrip().startswith("/*"))
                found[current] = (address, body)
                current = None
            elif current:
                body.append(line)
    return found


def size_of(body):
    return 4 * sum(1 for line in body if line.lstrip().startswith("/*"))


def lookup(functions, name):
    if name not in functions:
        sys.exit(f"{name}: not a function still in assembly")
    return functions[name]


def cmd_list(args):
    functions = asm_functions(args.binary)
    for name, (_, body) in sorted(functions.items(), key=lambda f: (size_of(f[1][1]), f[1][0]))[:args.n]:
        print(f"{name:40} {size_of(body):6}")


def function_text(name, body):
    return f"glabel {name}\n" + "\n".join(body) + f"\nendlabel {name}\n"


def cmd_asm(args):
    print(function_text(args.func, lookup(asm_functions(args.binary), args.func)[1]), end="")


def cmd_draft(args):
    body = lookup(asm_functions(args.binary), args.func)[1]
    with tempfile.NamedTemporaryFile("w", suffix=".s") as f:
        f.write(function_text(args.func, body))
        f.flush()
        subprocess.run(["m2c", "--target", "mipsee-gcc-c", f.name], check=True)


def add(binary, name, functions, join=True):
    """Cut the function out of its asm segment into a C file (the one before it
    when that ends where the function starts, unless join is False)."""
    address, body = lookup(functions, name)
    if any(re.search(r"\bjr\s+\$(?!ra)", line) for line in body):
        sys.exit(f"{name}: has a jump table, whose rodata this tool can't place")
    b = BY_NAME[binary]
    start = address - b.vram
    end = (start + size_of(body) + 7) & ~7
    path = ROOT / f"config/{binary}.yaml"
    lines = path.read_text().splitlines(True)
    segments = [(i, int(m.group(1), 16), m.group(2), m.group(3))
                for i, line in enumerate(lines) if (m := SEGMENT.match(line))]
    k = max(k for k, s in enumerate(segments) if s[1] <= start)
    index, seg_start, kind, seg_name = segments[k]
    if kind != "asm":
        sys.exit(f"{name}: already in a C file")
    # where this segment ends: the next subsegment of any kind
    following = next(line for line in lines[index + 1:] if line.lstrip().startswith(("- [", "- name")))
    seg_end = int(re.search(r"0x([0-9A-F]+)", following).group(1), 16)

    new = []
    if start > seg_start:
        new.append((seg_start, "asm", seg_name))
    previous = segments[k - 1] if k else None
    if join and start == seg_start and previous and previous[2] == "c":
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
    print(f"{name}: write it in {source.relative_to(ROOT)}")


def cmd_add(args):
    functions = asm_functions(args.binary)
    for name in sorted(args.funcs, key=lambda n: lookup(functions, n)[0]):
        add(args.binary, name, functions)
    print("then: make check")


def disassemble(args):
    out = subprocess.run(["mips-linux-gnu-objdump", "-m", "mips:5900", "-M", "no-aliases", *args],
                         check=True, capture_output=True, text=True).stdout
    return [(int(m.group(1), 16), int(m.group(2), 16), m.group(3).replace("\t", " "))
            for m in re.finditer(r"^\s*([0-9a-f]+):\s+([0-9a-f]{8})\s+(.*)$", out, re.M)]


def address_of(binary, name):
    if m := re.fullmatch(r"func_([0-9A-F]{8})", name):
        return int(m.group(1), 16)
    for path in (ROOT / "config/symbol_addrs.txt", ROOT / f"config/symbol_addrs.{binary}.txt"):
        if path.exists() and (m := re.search(rf"^{name} = 0x([0-9A-Fa-f]+);", path.read_text(), re.M)):
            return int(m.group(1), 16)
    sys.exit(f"{name}: no address known")


# fields the linker fills in, by relocation type
MASKS = {"R_MIPS_26": 0xFC000000, "R_MIPS_HI16": 0xFFFF0000, "R_MIPS_LO16": 0xFFFF0000,
         "R_MIPS_GPREL16": 0xFFFF0000, "R_MIPS_LITERAL": 0xFFFF0000}


def cmd_diff(args):
    b = BY_NAME[args.binary]
    disc = ROOT / "disc" / ("main.rom" if args.binary == "main" else b.path)
    failed = False
    for name in args.funcs:
        sources = [p for p in sorted((ROOT / f"src/{args.binary}").glob("*.c"))
                   if re.search(rf"\b{name}\s*\([^;]*$", p.read_text(), re.M)]
        if not sources:
            sys.exit(f"{name}: no definition in src/{args.binary}/")
        obj = ROOT / "build/diff" / (sources[0].stem + ".o")
        compile_c(sources[0], obj)
        symbols = subprocess.run(["mips-linux-gnu-readelf", "-sW", obj], check=True,
                                 capture_output=True, text=True).stdout
        sym = next(f for line in symbols.splitlines() if (f := line.split()) and len(f) == 8 and f[7] == name)
        at, size = int(sym[1], 16), int(sym[2], 0)
        relocs = subprocess.run(["mips-linux-gnu-readelf", "-rW", obj], check=True,
                                capture_output=True, text=True).stdout
        masks = {int(f[0], 16): MASKS.get(f[2], 0xFFFFFFFF)
                 for line in relocs.splitlines() if len(f := line.split()) >= 3 and f[2].startswith("R_MIPS")}
        ours = [x for x in disassemble(["-d", obj]) if at <= x[0] < at + size]
        address = address_of(args.binary, name)
        theirs = disassemble(["-D", "-b", "binary", "-EL", f"--adjust-vma={b.vram:#x}",
                              f"--start-address={address:#x}", f"--stop-address={address + size:#x}", disc])
        same = len(ours) == len(theirs) and all(
            (o[1] & masks.get(o[0], 0xFFFFFFFF)) == (t[1] & masks.get(o[0], 0xFFFFFFFF))
            for o, t in zip(ours, theirs))
        if same:
            print(f"{name}: matches ({size} bytes; make check confirms the addresses)")
            continue
        failed = True
        print(f"{name}: differs\n  {'disc':44} compiled")
        a = [t[2] for t in theirs]
        c = [o[2] for o in ours]
        # compare ignoring addresses, which differ until linked
        key = lambda s: re.sub(r"(0x)?[0-9a-f]+ <.*>|-?\b\d+\b(?=\()|0x[0-9a-f]+", "#", s)
        matcher = difflib.SequenceMatcher(a=[key(s) for s in a], b=[key(s) for s in c], autojunk=False)
        for tag, i1, i2, j1, j2 in matcher.get_opcodes():
            for n in range(max(i2 - i1, j2 - j1)):
                left = a[i1 + n] if i1 + n < i2 else ""
                right = c[j1 + n] if j1 + n < j2 else ""
                print(f"{' ' if tag == 'equal' else '|'} {left:44} {right}")
    sys.exit(failed)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(required=True)
    for name, run, many in (("list", cmd_list, None), ("asm", cmd_asm, False), ("draft", cmd_draft, False),
                            ("add", cmd_add, True), ("diff", cmd_diff, True)):
        p = sub.add_parser(name)
        p.set_defaults(run=run)
        p.add_argument("binary", choices=list(BY_NAME))
        if many is True:
            p.add_argument("funcs", nargs="+")
        elif many is False:
            p.add_argument("func")
        else:
            p.add_argument("-n", type=int, default=40)
    args = ap.parse_args()
    args.run(args)


if __name__ == "__main__":
    main()
