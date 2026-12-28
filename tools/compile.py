#!/usr/bin/env python3
"""Compile one C file the way the game was built: tools/fast/g2cc.c, which says
how, as a function for the tools.

    compile.py in.c out.o

Here too is what the scoring tools need to know about a source before they give
it to their own engine.
"""

import os
import platform
import re
import subprocess
import sys
import threading
from pathlib import Path

from binaries import BY_NAME

ROOT = Path(__file__).resolve().parent.parent
SOURCES = [ROOT / "tools/fast/g2cc.c", ROOT / "tools/fast/g2fix.h"]
# one per C library: the container's and the build machine's share this tree
G2CC = ROOT / "build/tools" / "-".join(platform.libc_ver()) / "g2cc"


NOSCHED = re.compile(r"^#pragma nosched$", re.M)
# a library file whose volatile accesses may be in delay slots (g2fix.h)
VOLATILE_SLOTS = re.compile(r"^/\* volatile in delay slots \*/$", re.M)
# the 1999 assembler, the later build of the compiler, and no builtins
OLDAS = re.compile(r"^#pragma oldas$", re.M)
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


def build_g2cc():
    """make has the same rule."""
    if G2CC.exists() and G2CC.stat().st_mtime >= max(s.stat().st_mtime for s in SOURCES):
        return
    G2CC.parent.mkdir(parents=True, exist_ok=True)
    part = f"{G2CC}.{os.getpid()}.{threading.get_ident()}"
    subprocess.run(["gcc", "-O2", "-Wall", "-o", part, str(SOURCES[0])], check=True)
    os.replace(part, G2CC)


def compile_c(source, out, skew=None, binary=None, flags=(), objcopy=True):
    """`binary` and `skew` default to what the source's path and the config say.
    Without `objcopy` the object is left as ee-as wrote it (same sections; for
    machines without the MIPS binutils)."""
    build_g2cc()
    options = [*(["-b", binary] if binary else []), *([] if skew is None else ["-s", str(skew)]),
               *([] if objcopy else ["-n"])]
    subprocess.run([G2CC, *options, source, out, *flags], check=True)


if __name__ == "__main__":
    compile_c(sys.argv[1], sys.argv[2])
