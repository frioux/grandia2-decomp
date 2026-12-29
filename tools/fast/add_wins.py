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
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import m2c_batch  # noqa: E402
import modules  # noqa: E402
from compile import compile_c  # noqa: E402
from binaries import BY_NAME  # noqa: E402
from decomp import ROOT, add, asm_functions  # noqa: E402


MARKER = re.compile(r'/\* G: \d+ \*/|#pragma nosched|#pragma oldas|#pragma cc 991111-01|#pragma nobuiltin|#include "[^"]+"')


NOTE = re.compile(r"/\*.*: see THIRD_PARTY\.md\. \*/")


def split_note(text):
    """(third-party note line or "", the rest): donors.py starts a file of
    library code with one."""
    first, _, rest = text.partition("\n")
    return (first + "\n", rest) if NOTE.fullmatch(first) else ("", text)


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


def add_module_wins(directory):
    """A module function is a file of its own, src/modules/<address>.c, that has
    to be the disc's in every copy."""
    disc = modules.Disc()
    found = added = size = 0
    failed = []
    for path in sorted((ROOT / directory).glob("*.c")):
        name = path.stem
        stem = modules.stem_of(name)
        target = ROOT / f"src/modules/{stem}.c"
        if stem is None or target.exists():
            continue
        found += 1
        with tempfile.TemporaryDirectory() as work:
            source = Path(work) / target.name
            source.write_text(path.read_text())
            try:
                compile_c(source, Path(work) / "a.o", skew=modules.skew(stem), binary="modules")
                why = modules.verify(disc, Path(work) / "a.o", name)
            except (subprocess.CalledProcessError, SystemExit):
                why = "does not compile"
        if why:
            failed.append(f"{name}: {why}")
            continue
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_text(path.read_text())
        added += 1
        size += disc.index["functions"][stem]["size"]
    print(f"modules: added {added} of {found} wins ({size} different bytes)")
    for line in failed:
        print(f"  {line}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("binary", choices=list(BY_NAME))
    ap.add_argument("--dir")
    ap.add_argument("--skip", action="append", default=[], help="not addresses FROM:TO, in hex")
    args = ap.parse_args()
    binary = args.binary
    if binary == "modules":
        add_module_wins(args.dir or f"build/sweep/wins/{binary}")
        return
    b = BY_NAME[binary]
    functions = asm_functions(binary)
    wins = {p.stem: p.read_text() for p in (ROOT / (args.dir or f"build/sweep/wins/{binary}")).glob("*.c")}
    config = ROOT / f"config/{binary}.yaml"
    added, failed = 0, []
    skip = [tuple(int(x, 16) for x in s.split(":")) for s in args.skip]
    todo = [n for n in set(wins) & set(functions) if not any(lo <= functions[n][0] < hi for lo, hi in skip)]
    for name in sorted(todo, key=lambda n: functions[n][0]):
        note, win = split_note(wins[name])
        marker, declarations, definition = parts(win)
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
                if note and not split_note(text)[0]:
                    text = note + text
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
