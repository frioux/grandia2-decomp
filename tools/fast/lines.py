#!/usr/bin/env python3
"""Which line of the C each compiled instruction comes from.

    lines.py --verify [binary...]    how often line info leaves the code alone

cc1 is run once more with -g, whose `.stabn 68` line marks are turned into
labels that survive assembly; the labels' places give each word its line. The
marks can change what the assembler puts in a delay slot, so the words are
matched to the ones compiled without them (they are the same nearly always;
--verify counts) rather than trusted by position.
"""

import difflib
import re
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

DEFINES = ["-D__GNUC__=2", "-D__GNUC_MINOR__=9", "-Dmips", "-Dee", "-D__mips__", "-D__ee__", "-D__R5900__",
           "-D_MIPS_ISA=_MIPS_ISA_MIPS3", "-D__LANGUAGE_C"]
MARK = re.compile(r"^(\$LM\d+):\n\t\.stabn 68,0,(\d+),\1\n", re.M)


def assemble(text, g, debug, work, opt="-O2"):
    """(.text words, {offset: line}, {function: (offset, size)}) of a source."""
    source = Path(work) / "a.c"
    source.write_text(text)
    out = Path(work) / "a.s"
    # as the engine runs cc1: no driver
    command = [core.cc1_of(text), "-quiet", source, f"-G{g}", "-I", core.ROOT / "include", opt, *DEFINES,
               *(["-g"] if debug else []),
               *(["-fno-schedule-insns"] if compile_py.NOSCHED.search(text) else []),
               *(["-fno-builtin"] if compile_py.NOBUILTIN.search(text) else []), "-o", out]
    subprocess.run(command, check=True, capture_output=True)
    assembly = out.read_text(errors="surrogateescape")
    if debug:
        count = iter(range(1 << 30))
        assembly = MARK.sub(lambda m: f"__line_{next(count)}_{m.group(2)}:\n", assembly)
        assembly = re.sub(r"^\s*\.stab[sn] .*\n", "", assembly, flags=re.M)
    # the fix-ups of g2fix.h, which the engine can do alone
    core.build_engine()
    fixed = subprocess.run([core.ENGINE, *(["-L"] if compile_py.LATER_CC.search(text) else []),
                            "-W" if compile_py.VOLATILE_SLOTS.search(text) else "-F"], input=assembly.encode(errors="surrogateescape"), check=True,
                           capture_output=True).stdout
    out.write_bytes(fixed)
    obj = Path(work) / "a.o"
    subprocess.run([core.OLD_AS if compile_py.OLDAS.search(text) else core.AS, "-EL", "-mcpu=r5900", "-mabi=eabi", f"-G{g}", *(["-g"] if opt == "-O0" else []),
                    out, "-o", obj], check=True,
                   capture_output=True)
    return parse(obj.read_bytes())


def parse(data):
    shoff, = struct.unpack_from("<I", data, 32)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 46)
    headers = [struct.unpack_from("<10I", data, shoff + i * shentsize) for i in range(shnum)]

    def string(table, at):
        start = headers[table][4] + at
        return data[start:data.index(b"\0", start)].decode()

    names = [string(shstrndx, h[0]) for h in headers]
    text_index = names.index(".text")
    text = headers[text_index]
    words = list(struct.unpack_from(f"<{text[5] // 4}I", data, text[4]))
    lines, functions = {}, {}
    for h in headers:
        if h[1] != 2:
            continue
        for at in range(h[4], h[4] + h[5], 16):
            name, value, size, info, _, shndx = struct.unpack_from("<IIIBBH", data, at)
            symbol = string(h[6], name)
            if shndx != text_index:
                continue
            if m := re.fullmatch(r"__line_\d+_(\d+)", symbol):
                lines[value] = int(m.group(1))
            elif info & 0xF == 2 and size:
                functions[symbol] = (value, size)
    return words, lines, functions


def lines_of(text, name, g=None, binary=None, ours=None):
    """The source line of each word of the function as compiled without line
    info (`ours`, else compiled here); None where it can't be told."""
    g = core.gp_limit(text) if g is None else g
    if used := set(re.findall(r"\bSTR_([0-9A-F]{8})\b", text)):
        header = compile_py.strings(used, binary)
        text = header + "#line 1\n" + text
    with tempfile.TemporaryDirectory(dir=core.tmp_root()) as work:
        opt = compile_py.optimisation(text, binary)
        words, marks, functions = assemble(text, g, True, work, opt)
        at, size = functions[name]
        line, debug = None, []
        for offset in range(0, at + size, 4):
            line = marks.get(offset, line)
            if offset >= at:
                debug.append((words[offset // 4], line))
        if ours is None:
            plain, _, functions = assemble(text, g, False, work, opt)
            at, size = functions[name]
            ours = plain[at // 4:(at + size) // 4]
    result = [None] * len(ours)
    # compare without the fields relocations fill
    def key(w):
        return w >> 26 if w >> 26 in (2, 3) else w >> 16 if w >> 26 else w

    matcher = difflib.SequenceMatcher(a=[key(w) for w, _ in debug], b=[key(w) for w in ours], autojunk=False)
    for i, j, n in matcher.get_matching_blocks():
        for k in range(n):
            result[j + k] = debug[i + k][1]
    # an instruction of its own is from the line of the one before
    last = next((x for x in result if x), None)
    for i, x in enumerate(result):
        last = x or last
        result[i] = last
    return result


def verify(binaries):
    total = same = 0
    different = []
    for binary in binaries:
        files = sorted((core.ROOT / f"src/{binary}").glob("*.c"))

        def one(path):
            text = path.read_text()
            if used := set(re.findall(r"\bSTR_([0-9A-F]{8})\b", text)):
                text = compile_py.strings(used, binary) + text
            opt = compile_py.optimisation(text, binary)
            with tempfile.TemporaryDirectory(dir=core.tmp_root()) as work:
                try:
                    plain = assemble(text, core.gp_limit(text), False, work, opt)
                    debug = assemble(text, core.gp_limit(text), True, work, opt)
                except subprocess.CalledProcessError:
                    return None
            return plain[0] == debug[0]

        with ThreadPoolExecutor(core.default_jobs()) as pool:
            for path, found in zip(files, pool.map(one, files)):
                if found is None:
                    continue
                total += 1
                same += found
                if not found:
                    different.append(f"{binary}/{path.name}")
    print(f"line info left .text alone in {same} of {total} files")
    if different:
        print("  changed: " + " ".join(different[:30]))


if __name__ == "__main__":
    if sys.argv[1:2] != ["--verify"]:
        sys.exit(__doc__)
    if not core.can_compile():
        import remote
        remote.forward("tools/fast/lines.py", sys.argv[1:],
                       sources=list(core.ROOT.glob("src/*/*.c")))
    verify(sys.argv[2:] or list(core.BY_NAME))
