#!/usr/bin/env python3
"""Compile one C file the way the game was built.

    compile.py in.c out.o

The compiler is Sony's ee-gcc 2.9-ee-991111; its assembly goes through the
assembler shipped with ee-gcc 2.96, which reproduces the original delay slots
and float instructions (the current GNU assembler does not). A file that needs
a different small-data limit says so on a line of its own: /* G: 8 */
Some original files (the sound requests of BATTLE.BIN among them) were built
without the first scheduling pass, which shows as struct stores staying in
source order ahead of the call's address load: `#pragma nosched` does that (a
pragma, not a comment, so that it survives the preprocessor in the permuter
and the levers).
Some library files were assembled with the 1999 assembler, which leaves delay
slots empty where the later one moves `dli`'s second half or an `mflo` into
them: `#pragma oldas`. Most of libm was compiled by the later build of the
compiler, `#pragma cc 991111-01`, and some of it with `-fno-builtin` (fabsf
is then a call), `#pragma nobuiltin`.

A string literal the file owns is written STR_XXXXXXXX (its address on the
disc), so that no game text is in the source: the definition is read from the
disc here. Where config/<binary>.yaml places the file's .rodata decides how
its jump tables are aligned.
"""

import re
import struct
import subprocess
import sys
from pathlib import Path

from binaries import BY_NAME

ROOT = Path(__file__).resolve().parent.parent
CC = ROOT / "tools/compilers/ee-gcc2.9-991111/bin/ee-gcc"
# the later build of the same compiler, for `#pragma cc 991111-01`
CC_01 = ROOT / "tools/compilers/ee-gcc2.9-991111-01/bin/ee-gcc"
# the later build of the same compiler, for `#pragma cc 991111-01`
CC_01 = ROOT / "tools/compilers/ee-gcc2.9-991111-01/bin/ee-gcc"
AS = ROOT / "tools/compilers/ee-gcc2.96/bin/ee-as"
# the 1999 assembler, for the files that say `#pragma oldas`
OLD_AS = ROOT / "tools/compilers/ee-gcc2.9-991111/ee/bin/as"


NOSCHED = re.compile(r"^#pragma nosched$", re.M)
OLDAS = re.compile(r"^#pragma oldas$", re.M)
LATER_CC = re.compile(r"^#pragma cc 991111-01$", re.M)
NOBUILTIN = re.compile(r"^#pragma nobuiltin$", re.M)
LATER_CC = re.compile(r"^#pragma cc 991111-01$", re.M)
NOBUILTIN = re.compile(r"^#pragma nobuiltin$", re.M)


def optimisation(text, binary):
    """The -O of a file. The battle modules were built without optimisation
    (frame pointers, every variable in memory), but for a few functions that
    say `#pragma O2`; `#pragma O0` says the same elsewhere."""
    marker = re.search(r"^#pragma O([0-2])$", text, re.M)
    return f"-O{marker.group(1) if marker else 0 if binary == 'modules' else 2}"


def strings(addresses, binary):
    """#defines giving STR_XXXXXXXX the text at those addresses."""
    b = BY_NAME[binary]
    image = (ROOT / "disc" / ("main.rom" if binary == "main" else b.path)).read_bytes()
    lines = []
    for address in sorted(addresses):
        at = int(address, 16) - b.vram
        end = image.find(b"\0", at)
        if not 0 <= at < len(image) or end < 0:
            sys.exit(f"STR_{address}: not a string in {binary}")
        text = "".join(f"\\{byte:03o}" for byte in image[at:end])
        lines.append(f'#define STR_{address} "{text}"\n')
    return "".join(lines)


def rodata_skew(source):
    """Where, modulo 16, the config puts the file's .rodata."""
    if source.parent == ROOT / "src/modules":
        import modules
        return modules.skew(source.stem)
    config = ROOT / f"config/{source.parent.name}.yaml"
    if source.parent.parent != ROOT / "src" or not config.exists():
        return 0
    m = re.search(rf"\[0x([0-9A-F]+), \.rodata, {source.stem}\]", config.read_text())
    return int(m.group(1), 16) % 16 if m else 0


def align_tables(assembly, skew):
    """Jump tables are 16-aligned in the original files, whose .rodata starts
    on 16 bytes; a piece of one that starts `skew` bytes after such a boundary
    has to pad differently."""
    if not skew or ".rdata" not in assembly:
        return assembly
    assembly = assembly.replace("\t.rdata\n", "\t.rdata\n$Lrodata_start:\n", 1)
    return assembly.replace("\t.align\t4\n",
                            f"\t.align\t2\n\t.space\t(0-({skew}+.-$Lrodata_start))&15\n")


def double_then_branch(match):
    """li.d of a value with low bits set is a load from memory."""
    load, value, branch = match.groups()
    if not struct.pack(">d", float(value))[4:].strip(b"\0"):
        return match.group(0)
    return f"\t.set\tnoreorder\n{load}{branch}\tnop\n\t.set\treorder\n"


def hazard_nops(assembly):
    """gcc leaves the nop a float compare or a move to or from the coprocessor
    needs to its assembler, which this one does not add in front of a branch
    whose delay slot gcc has filled. The original's did: after a c.cond.s, and
    after an mtc1 or mfc1 when the first instruction of that noreorder block
    uses the register moved."""
    assembly = re.sub(r"(\tc\.\w+\.s\t.*\n)\t#nop\n(?=\t\.set\tnoreorder\n)", r"\1\tnop\n", assembly)
    # gcc says nothing where a label stands between the compare and its branch
    assembly = re.sub(r"(\tc\.\w+\.s\t.*\n)(?=(?:\$L\w+:\n)+\t\.set\tnoreorder\n(?:\t\.set\tnomacro\n)?\tbc1)",
                      r"\1\tnop\n", assembly)
    return MOVE_HAZARD.sub(lambda m: m[1] + "\tnop\n", assembly)


# mtc1 writes its second operand, mfc1 its first
MOVE_HAZARD = re.compile(
    r"(\t(?:mtc1\t\$\w+,|mfc1\t(?=\$))(\$\w+).*\n)(?:\t#nop\n)?"
    r"(?=\t\.set\tnoreorder\n(?:\t\.set\tnomacro\n)?\t[a-z][\w.]*\t[^\n#]*\2(?![\w]))")


DIVIDE = r"\t(?:div|sqrt|rsqrt)\.s\t.*\n"
# float instructions the disc never has in a delay slot: divides, square roots
# and the int/float conversions
NOSLOT = r"\t(?:(?:div|sqrt|rsqrt)\.s|cvt\.s\.w|cvt\.w\.s|trunc\.w\.s)\t.*\n"
BRANCH = r"\t(?:j|jr|jal|jalr|(?!break\t)b\w*)\t.*\n"
# what the assembler must not move into the slot of the branch after it: those,
# ei, and a volatile load or store (gcc closes one with a commented .set)
STAYS = rf"(?:{NOSLOT}|\tei\n[ \t]*#NO_APP\n|\t#\.set\tnovolatile\n)"


def slot_rules(assembly):
    """What the original assembler never had in a branch delay slot, where gcc
    and this assembler would put it."""
    # a float instruction gcc itself put there goes back in front of its branch
    # (a branch-likely annuls its slot, so those are left alone)
    likely = r"(?<!\tbc1fl)(?<!\tbc1tl)(?<!\tbeql)(?<!\tbnel)(?<!\tblezl)(?<!\tbgtzl)(?<!\tbltzl)(?<!\tbgezl)"
    assembly = re.sub(rf"(\t\.set\tnoreorder\n\t\.set\tnomacro\n)(\t(?:j|jr|jal|jalr|(?!break\t)b\w*){likely}\t.*\n)"
                      rf"({NOSLOT})", lambda m: f"{m[3]}{m[1]}{m[2]}\tnop\n", assembly)
    # and the assembler is kept from moving one into the slot itself
    assembly = re.sub(r"(\tmtc1\t\$\w+,(\$f\d+)\n(?:\t#nop\n)?\t[a-z][\w.]*\t[^\n]*\2(?!\d)[^\n]*\n)(\tj\t\$31\n)",
                      "\\1\t.set\tnoreorder\n\\3\tnop\n\t.set\treorder\n", assembly)
    return re.sub(rf"^({STAYS})({BRANCH})", "\\1\t.set\tnoreorder\n\\2\tnop\n\t.set\treorder\n",
                  assembly, flags=re.M)


def divide_nops(assembly):
    """Every float divide and square root on the disc (all seven files) has two
    nops in front of it, even two divides in a row: a workaround for the
    R5900's divide unit."""
    return re.sub(rf"^{DIVIDE}", lambda m: "\tnop\n\tnop\n" + m[0], assembly, flags=re.M)


def fixups(assembly, later=False):
    """What is done to the compiler's assembly before it is assembled (except
    the jump tables). tools/fast/g2score.c does the same in C."""
    assembly = slot_rules(hazard_nops(assembly))
    # the later compiler writes the two nops itself (and so knows that a divide
    # does not go in a delay slot)
    if not later:
        assembly = divide_nops(assembly)
    # the original assembler leaves a branch after a double loaded from memory
    # with an empty delay slot; this one moves the load into it
    return re.sub(r"(\tli\.d\t\$\d+,(\S+)\n)(\tb\t\S+\n)", double_then_branch, assembly)


def compile_c(source, out, skew=None, binary=None, flags=(), objcopy=True):
    """`binary` and `skew` default to what the source's path and the config say.
    Without `objcopy` the object is left as ee-as wrote it (same sections; for
    machines without the MIPS binutils)."""
    source = Path(source).resolve()
    code = code_c = source.read_text()
    marker = re.search(r"^/\* G: (\d+) \*/$", code, re.M)
    g = f"-G{marker.group(1) if marker else 0}"
    asm = Path(out).with_suffix(".s")
    asm.parent.mkdir(parents=True, exist_ok=True)
    include = []
    if used := set(re.findall(r"\bSTR_([0-9A-F]{8})\b", code)):
        header = Path(out).with_suffix(".str.h")
        header.write_text(strings(used, binary or source.parent.name))
        include = ["-include", header]
    flags = [*flags, *(["-fno-schedule-insns"] if NOSCHED.search(code) else []),
             *(["-fno-builtin"] if NOBUILTIN.search(code) else [])]
    subprocess.run([CC_01 if LATER_CC.search(code) else CC, optimisation(code, binary or source.parent.name), *flags, g, "-Wall", "-I", ROOT / "include", *include, "-S", source, "-o", asm],
                   check=True)
    code = fixups(asm.read_text(errors="surrogateescape"), bool(LATER_CC.search(code_c)))
    asm.write_text(align_tables(code, rodata_skew(source) if skew is None else skew),
                   errors="surrogateescape")
    # built without optimisation, the original was assembled for debugging,
    # which leaves delay slots empty
    quiet = ["-g"] if optimisation(code_c, binary or source.parent.name) == "-O0" else []
    subprocess.run([OLD_AS if OLDAS.search(code_c) else AS, "-EL", "-mcpu=r5900", "-mabi=eabi", g, *quiet, asm, "-o", out], check=True)
    if not objcopy:
        return
    # ee-as writes a symbol table modern ld rejects; objcopy rewrites it.
    # Functions are only 8-aligned, so a file can start on such an address,
    # and so can its .rodata.
    subprocess.run(["mips-linux-gnu-objcopy", "--set-section-alignment", ".text=8",
                    "--set-section-alignment", ".rodata=8", out], check=True)


if __name__ == "__main__":
    compile_c(sys.argv[1], sys.argv[2])
