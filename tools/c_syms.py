#!/usr/bin/env python3
"""Write a linker script giving addresses to names that carry them.

    c_syms.py out.ld objdir...

Every D_XXXXXXXX or func_XXXXXXXX that an object under an objdir uses is
PROVIDEd at that address, so it only applies when nothing else defines it
(for example a variable in an overlay's .bss, or a string in .rodata that a
C file now owns but assembly still refers to).
"""

import re
import subprocess
import sys
from pathlib import Path


def main():
    out = sys.argv[1]
    objects = sorted(p for d in sys.argv[2:] for p in Path(d).rglob("*.o"))
    names = set()
    if objects:
        symbols = subprocess.run(["mips-linux-gnu-nm", "-u", *map(str, objects)],
                                 check=True, capture_output=True, text=True).stdout
        names = set(re.findall(r"\b((?:D|func)_[0-9A-F]{8})$", symbols, re.M))
    Path(out).write_text("".join(f"PROVIDE({n} = 0x{n[-8:]});\n" for n in sorted(names)))


if __name__ == "__main__":
    main()
