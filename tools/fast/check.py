#!/usr/bin/env python3
"""Compile C and compare its functions with the disc, without building or linking.

    check.py <binary> <func>...        parked/<binary>/<func>.c, else the src file
    check.py <binary> <file.c>...      every function each file defines
    check.py <binary> --all            everything in src/<binary> (all should be 0)

    --diff      side-by-side disassembly of what doesn't match
    --func F    with files: only this function
    -j N        parallel compiles (default: half the cores)

The score is 0 when the bytes are identical (5 per wrong register or operand,
60 per moved instruction, 100 per missing or extra one). `make check` stays the
judge of the tree. Runs on the build machine, or from anywhere else through ssh
(REMOTE, REMOTE_DIR as in tools/remote.sh).
"""

import argparse
import subprocess
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import core  # noqa: E402
import lines  # noqa: E402
import remote  # noqa: E402


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("binary", choices=list(core.BY_NAME))
    ap.add_argument("what", nargs="*", help="function names or .c files")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--diff", action="store_true")
    ap.add_argument("--func", action="append", default=[])
    ap.add_argument("-j", type=int)
    ap.add_argument("--repeat", type=int, default=1, help="benchmark: compile each file this many times")
    args = ap.parse_args()
    if not args.what and not args.all:
        ap.error("name a function, a file, or --all")

    if not core.can_compile():
        sources, argv = [], sys.argv[1:]
        if args.all:
            sources = list((core.ROOT / f"src/{args.binary}").glob("*.c"))
        for what in args.what:
            if what.endswith(".c"):
                path = Path(what).resolve()
                sources.append(path)
                if path.is_relative_to(core.ROOT):
                    argv = [str(path.relative_to(core.ROOT)) if a == what else a for a in argv]
            else:
                sources.append(core.source_of(args.binary, what))
        remote.forward("tools/fast/check.py", argv, sources)

    start = time.time()
    binary = core.Binary(args.binary)
    if args.all:
        args.what = [str(p) for p in sorted((core.ROOT / f"src/{args.binary}").glob("*.c"))]
    jobs = []
    for what in args.what:
        if what.endswith(".c"):
            path = Path(what)
            names = args.func or core.definitions(path.read_text())
        else:
            path, names = core.source_of(args.binary, what), [what]
        jobs.append((path.read_text(), names, None))
    files = len(jobs)
    if args.repeat > 1:
        # a different string each time, so the engine's cache of seen assembly can't help
        jobs = [(f"{text}\nint bench{i}(void) {{ return {i}; }}\n", names, g)
                for i in range(args.repeat) for text, names, g in jobs]

    results = [r for found in core.batch(binary, jobs, args.j) for r in found.values()]
    results = results[:len(results) // args.repeat]
    matched = sum(r.score == 0 for r in results)
    for r in results:
        if args.all and r.score == 0:
            continue
        if r.score == 0:
            print(f"{r.name}: MATCH (0, {4 * len(r.theirs)} bytes)")
        elif r.score >= core.FAILED:
            print(f"{r.name}: ERROR")
        else:
            print(f"{r.name}: score {r.score} ({4 * core.trim(r.ours)} bytes, disc {4 * core.trim(r.theirs)})")
        for note in r.notes:
            print(f"  {note}")
        if args.diff and 0 < r.score < core.FAILED:
            text = next(text for text, names, _ in jobs if r.name in names)
            try:
                marks = lines.lines_of(text, r.name, binary=args.binary, ours=r.ours)
            except (subprocess.CalledProcessError, KeyError):
                marks = []
            core.show_diff(r, marks)
            if marks:
                source = text.split("\n")
                for n in sorted(core.differing_lines(r, marks)):
                    print(f"  line {n}: {source[n - 1].strip()}")
    if len(results) > 1 or args.repeat > 1:
        seconds = time.time() - start
        print(f"{matched}/{len(results)} match; {len(jobs)} compiles of {files} files "
              f"in {seconds:.2f}s ({len(jobs) / seconds:.0f}/s)")
    sys.exit(matched != len(results))


if __name__ == "__main__":
    main()
