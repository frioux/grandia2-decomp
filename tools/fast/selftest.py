#!/usr/bin/env python3
"""Hold the scoring engine to tools/compile.py, so the two can't drift apart.

    selftest.py [-j N]        (`make fast-test`, on a built tree, outside the container)

The engine (g2score.c) repeats in C what compile.py does to the compiler's
assembly. Two checks: every C file in src/ must compile to the same code,
.rodata and relocations both ways, and the text fix-ups must agree on assembly
made to reach every rule, including ones no file in src/ happens to need.
"""

import argparse
import itertools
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

# every three of these in a row, which between them begin and end every rule
LINES = [
    # a float compare's nop
    "\t#nop\n", "\tnop\n", "\tc.lt.s\t$f0,$f1\n", "\tc.eq.d\t$f0,$f2\n",
    # a delay slot gcc filled itself (the branch and slot follow)
    "\t.set\tnoreorder\n", "\t.set\tnoreorder\n\t.set\tnomacro\n",
    # divides and square roots, and the integer divide, which is left alone
    "\tdiv.s\t$f0,$f1,$f2\n", "\tsqrt.s\t$f0,$f1\n", "\trsqrt.s\t$f0,$f1,$f2\n", "\tdiv\t$0,$4,$5\n",
    # conversions
    "\tmtc1\t$2,$f0\n", "\tcvt.s.w\t$f0,$f0\n", "\tcvt.w.s\t$f0,$f1\n", "\ttrunc.w.s\t$f0,$f1,$2\n",
    # ei, inside and outside its asm block
    "\tei\n", " #NO_APP\n", "\tei\n #NO_APP\n",
    # volatile accesses
    "\t#.set\tvolatile\n", "\t#.set\tnovolatile\n",
    # a branch after a double loaded from memory
    "\tli.d\t$4,1.00000000000000005551e-1\n", "\tli.d\t$4,1.00000000000000000000e0\n",
    # jumps and branches, likely ones, and what only looks like one
    "\tb\t$L3\n", "\tbne\t$2,$0,$L3\n", "\tbc1t\t$L3\n", "\tbeql\t$2,$0,$L3\n", "\tbc1fl\t$L3\n",
    "\tj\t$31\n", "\tj\t$L3\n", "\tjal\tf\n", "\tjal\t$31,$2\n", "\tjr\t$2\n", "\tjalr\t$2\n", "\tbreak\t7\n",
]


def fixup_cases():
    """Assembly reaching every rule of the fix-ups, alone and in threes."""
    yield "".join(LINES)
    for three in itertools.product(LINES, repeat=3):
        yield "\tmove\t$2,$0\n" + "".join(three) + "\tj\t$31\n"


def check_fixups():
    cases = list(fixup_cases())
    # one run of the engine: the marker line matches no rule and keeps cases apart
    gap = "\t# case\n"
    theirs = subprocess.run([core.ENGINE, "-F"], input=gap.join(cases), check=True,
                            capture_output=True, text=True).stdout
    ours = compile_py.fixups(gap.join(cases))
    if ours == theirs:
        print(f"fix-ups: {len(cases)} cases agree")
        return 0
    for case, a, b in zip(cases, ours.split(gap), theirs.split(gap)):
        if a != b:
            print(f"fix-ups differ on:\n{case}compile.py:\n{a}g2score:\n{b}")
            break
    return 1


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
    status = check_fixups()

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
        print(f"objects: {total} C files compile the same with compile.py and g2score")
    sys.exit(status)


if __name__ == "__main__":
    main()
