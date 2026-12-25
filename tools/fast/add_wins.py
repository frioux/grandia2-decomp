#!/usr/bin/env python3
"""Put sweep.py's wins into the tree.

    add_wins.py <binary> [--skip FROM:TO]... [--dir build/sweep/wins/<binary>]

--skip leaves an address range (hex) alone, for code someone else is working on.

For the build container, after `make split`: tools/remote.sh python3
tools/fast/add_wins.py field. Each function is cut out with decomp.py's `add`
and appended to its C file, and kept only if that file still compiles to the
disc's code (a file of its own if its declarations clash). Wins for functions
already in C are skipped, so it can be run again after a merge. `make check`
afterwards is the proof.
"""

import argparse
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import m2c_batch  # noqa: E402
from binaries import BY_NAME  # noqa: E402
from decomp import ROOT, add, asm_functions  # noqa: E402


MARKER = re.compile(r'/\* G: \d+ \*/|#pragma nosched|#include "[^"]+"')


def parts(text):
    """(marker lines or "", declarations, definition) of a win file. The markers
    are the small-data limit and `#pragma nosched`: options of a whole file."""
    lines = [line for line in text.splitlines() if line != '#include "common.h"']
    marker = "".join(line + "\n" for line in lines if MARKER.fullmatch(line))
    lines = [line for line in lines if not MARKER.fullmatch(line)]
    declarations = []
    while lines and (not lines[0].strip() or lines[0].startswith("extern") and lines[0].rstrip().endswith(";")):
        if lines[0].strip():
            declarations.append(lines[0].strip())
        lines.pop(0)
    return marker, declarations, "\n".join(lines).strip() + "\n"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("binary", choices=list(BY_NAME))
    ap.add_argument("--dir")
    ap.add_argument("--skip", action="append", default=[], help="not addresses FROM:TO, in hex")
    args = ap.parse_args()
    binary = args.binary
    b = BY_NAME[binary]
    functions = asm_functions(binary)
    wins = {p.stem: p.read_text() for p in (ROOT / (args.dir or f"build/sweep/wins/{binary}")).glob("*.c")}
    config = ROOT / f"config/{binary}.yaml"
    added, failed = 0, []
    skip = [tuple(int(x, 16) for x in s.split(":")) for s in args.skip]
    todo = [n for n in set(wins) & set(functions) if not any(lo <= functions[n][0] < hi for lo, hi in skip)]
    for name in sorted(todo, key=lambda n: functions[n][0]):
        marker, declarations, definition = parts(wins[name])
        before = config.read_text()
        sources = set((ROOT / f"src/{binary}").glob("*.c"))
        for join in (True, False):
            add(binary, name, functions, join=join)
            start = functions[name][0] - b.vram
            owner = [n for o, n in re.findall(r"\[0x([0-9A-F]+), c, (\w+)\]", config.read_text())
                     if int(o, 16) <= start][-1]
            path = ROOT / f"src/{binary}/{owner}.c"
            old = path.read_text()
            marked = "".join(line + "\n" for line in old.splitlines() if MARKER.fullmatch(line))
            new_file = path not in sources
            # a file has one set of options: don't mix
            if new_file or sorted(marked.splitlines()) == sorted(marker.splitlines()):
                base = m2c_batch.HEADER + marker if new_file else old
                text = m2c_batch.assemble_file(base, declarations, definition)
                comparison = m2c_batch.builds_and_matches(binary, text, set(m2c_batch.defined_in(text)), path)
                if comparison and m2c_batch.keep(binary, path, text, comparison):
                    added += 1
                    break
            config.write_text(before)
            if new_file:
                path.unlink()
            else:
                path.write_text(old)
        else:
            failed.append(name)
    size = sum(4 * sum("/*" in line for line in functions[n][1]) for n in todo if n not in failed)
    print(f"{binary}: added {added} of {len(todo)} wins ({size} bytes); {len(wins) - len(todo)} already in C or skipped")
    for name in failed:
        print(f"  {name}: does not match in the tree")


if __name__ == "__main__":
    main()
