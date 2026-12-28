#!/usr/bin/env python3
"""Hold the scoring engine to the build's compiler (g2cc.c), so the two can't drift apart.

    selftest.py [-j N]        (`make fast-test`, on a built tree, outside the container)

The engine (g2score.c) shares g2cc's assembly fix-ups (g2fix.h) but runs the
compiler and lays out jump tables its own way: every C file in src/ must
compile to the same code, .rodata and relocations both ways.
"""

import argparse
import struct
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import compile as compile_py  # noqa: E402
import core  # noqa: E402

def sections(data):
    """{name: (bytes, relocations)} of the code and read-only data of an ELF32 object."""
    shoff, = struct.unpack_from("<I", data, 32)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 46)
    headers = [struct.unpack_from("<10I", data, shoff + i * shentsize) for i in range(shnum)]

    def string(table, at):
        start = headers[table][4] + at
        return data[start:data.index(b"\0", start)].decode()

    names = [string(shstrndx, h[0]) for h in headers]
    found = {n: [data[h[4]:h[4] + h[5]], []] for n, h in zip(names, headers) if n in (".text", ".rodata")}
    for h in headers:
        if h[1] != 9 or names[h[7]] not in found:          # SHT_REL
            continue
        symtab = headers[h[6]]
        for at in range(h[4], h[4] + h[5], h[9]):
            offset, info = struct.unpack_from("<II", data, at)
            name, value, _, kind, _, shndx = struct.unpack_from("<IIIBBH", data, symtab[4] + (info >> 8) * 16)
            symbol = names[shndx] if kind & 0xF == 3 else string(symtab[6], name)
            found[names[h[7]]][1].append((offset, info & 0xFF, symbol))
    return found


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-j", type=int)
    args = ap.parse_args()
    if not core.can_compile():
        sys.exit("run this on the build machine, outside the container (make fast-test)")
    jobs = args.j or core.default_jobs()
    core.build_engine()
    status = 0
    total, different = 0, []
    with tempfile.TemporaryDirectory(prefix="g2selftest-", dir=core.tmp_root()) as work:
        work = Path(work)
        for name in core.BY_NAME:
            # what make check built: a file the config leaves out has no original
            files = []
            for p in sorted((core.ROOT / f"src/{name}").glob("*.c")):
                if (core.ROOT / f"build/src/{name}/{p.stem}.o").exists():
                    files.append(p)
                else:
                    print(f"  not in the build, skipped: src/{name}/{p.name}")
            texts = [p.read_text() for p in files]
            tested = [(p, t, core.definitions(t)) for p, t in zip(files, texts)]
            tested = [x for x in tested if x[2]]
            if not tested:
                continue
            total += len(tested)

            def reference(item):
                i, (path, _, _) = item
                out = work / f"{name}-{i}.o"
                compile_py.compile_c(path, out, flags=("-w",), objcopy=False)
                return out

            with ThreadPoolExecutor(jobs) as pool:
                references = list(pool.map(reference, enumerate(tested)))
            kept = work / name
            kept.mkdir()
            with core.Engine(core.Binary(name), jobs, work, keep=kept) as engine:
                stream = ((i, text, names, None) for i, (_, text, names) in enumerate(tested))
                for i, result in engine.stream(stream):
                    if result.score >= core.FAILED:
                        print(f"  {tested[i][0].name}: {'; '.join(result.notes)[:200]}")
            # job ids count the submissions, which stream() makes in order
            for i, ((path, _, _), out) in enumerate(zip(tested, references)):
                ours = kept / f"{i}.o"
                if not ours.exists() or sections(ours.read_bytes()) != sections(out.read_bytes()):
                    different.append(f"{name}/{path.name}")
    if different:
        print(f"objects differ for {len(different)} of {total} files: {', '.join(different[:20])}")
        status = 1
    else:
        print(f"objects: {total} C files compile the same with g2cc and g2score")
    sys.exit(status)


if __name__ == "__main__":
    main()
