#!/usr/bin/env python3
"""Put sweep.py's wins into the tree.

    add_wins.py <binary> [--dir build/sweep/wins/<binary>]

For the build container, after `make split`: tools/remote.sh python3
tools/fast/add_wins.py field. Each function is cut out with decomp.py's `add`
and appended to its C file, and kept only if that file still compiles to the
disc's code (a file of its own if its declarations clash). Run `make check`
afterwards; it is the proof.
"""

import argparse
import re
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import m2c_batch  # noqa: E402
from binaries import BY_NAME  # noqa: E402
from decomp import ROOT, add, asm_functions  # noqa: E402
from match import symbol_table  # noqa: E402


def parts(text):
    """(marker line or "", declarations, definition) of a win file."""
    lines = [line for line in text.splitlines() if not line.startswith("#include")]
    marker = next((line + "\n" for line in lines if re.fullmatch(r"/\* G: \d+ \*/", line)), "")
    lines = [line for line in lines if line + "\n" != marker]
    declarations = []
    while lines and (not lines[0].strip() or lines[0].startswith("extern") and lines[0].rstrip().endswith(";")):
        if lines[0].strip():
            declarations.append(lines[0].strip())
        lines.pop(0)
    return marker, declarations, "\n".join(lines).strip() + "\n"


def address_in(name, names):
    return int(name[-8:], 16) if re.search(r"_[0-9A-F]{8}$", name) else names[name]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("binary", choices=list(BY_NAME))
    ap.add_argument("--dir")
    args = ap.parse_args()
    binary = args.binary
    b = BY_NAME[binary]
    image = (ROOT / "disc" / ("main.rom" if binary == "main" else b.path)).read_bytes()
    names = symbol_table(binary)
    functions = asm_functions(binary)
    wins = {p.stem: p.read_text() for p in (ROOT / (args.dir or f"build/sweep/wins/{binary}")).glob("*.c")}
    config = ROOT / f"config/{binary}.yaml"
    added, failed = 0, []
    with tempfile.TemporaryDirectory() as workdir:
        for name in sorted(set(wins) & set(functions), key=lambda n: functions[n][0]):
            address = functions[name][0]
            marker, declarations, definition = parts(wins[name])
            before = config.read_text()
            sources = set((ROOT / f"src/{binary}").glob("*.c"))
            for join in (True, False):
                add(binary, name, functions, join=join)
                owner = [n for o, n in re.findall(r"\[0x([0-9A-F]+), c, (\w+)\]", config.read_text())
                         if int(o, 16) <= address - b.vram][-1]
                path = ROOT / f"src/{binary}/{owner}.c"
                old = path.read_text()
                marked = re.search(r"^/\* G: \d+ \*/\n", old, re.M)
                new_file = path not in sources
                # a file has one small-data limit: don't mix
                if new_file or (marked.group(0) if marked else "") == marker:
                    base = m2c_batch.HEADER + marker if new_file else old
                    text = m2c_batch.assemble_file(base, declarations, definition)
                    wanted = {n: address if n == name else address_in(n, names) for n in m2c_batch.defined_in(text)}
                    if m2c_batch.builds_and_matches(text, wanted, image, b.vram, names, workdir):
                        path.write_text(text)
                        added += 1
                        break
                config.write_text(before)
                if new_file:
                    path.unlink()
                else:
                    path.write_text(old)
            else:
                failed.append(name)
    print(f"{binary}: added {added} of {len(wins)} wins")
    for name in failed:
        print(f"  {name}: does not match in the tree")


if __name__ == "__main__":
    main()
