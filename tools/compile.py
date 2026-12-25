#!/usr/bin/env python3
"""Compile one C file the way the game was built.

    compile.py in.c out.o

The compiler is Sony's ee-gcc 2.9-ee-991111; its assembly goes through the
assembler shipped with ee-gcc 2.96, which reproduces the original delay slots
and float instructions (the current GNU assembler does not). A file that needs
a different small-data limit says so on a line of its own: /* G: 8 */
"""

import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CC = ROOT / "tools/compilers/ee-gcc2.9-991111/bin/ee-gcc"
AS = ROOT / "tools/compilers/ee-gcc2.96/bin/ee-as"


def compile_c(source, out):
    marker = re.search(r"^/\* G: (\d+) \*/$", Path(source).read_text(), re.M)
    g = f"-G{marker.group(1) if marker else 0}"
    asm = Path(out).with_suffix(".s")
    asm.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run([CC, "-O2", g, "-Wall", "-I", ROOT / "include", "-S", source, "-o", asm], check=True)
    # gcc leaves the nop a float compare needs to its assembler, which this one
    # does not add in front of a branch whose delay slot gcc has filled
    asm.write_text(re.sub(r"(\tc\.\w+\.s\t.*\n)\t#nop\n(?=\t\.set\tnoreorder\n)", r"\1\tnop\n", asm.read_text()))
    subprocess.run([AS, "-EL", "-mcpu=r5900", "-mabi=eabi", g, asm, "-o", out], check=True)
    # ee-as writes a symbol table modern ld rejects; objcopy rewrites it.
    # Functions are only 8-aligned, so a file can start on such an address.
    subprocess.run(["mips-linux-gnu-objcopy", "--set-section-alignment", ".text=8", out], check=True)


if __name__ == "__main__":
    compile_c(sys.argv[1], sys.argv[2])
