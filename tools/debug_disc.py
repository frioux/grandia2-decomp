#!/usr/bin/env python3
"""Write changed copies of the disc's debug settings, for a test image.

    python3 tools/debug_disc.py OUTDIR [NAME=VALUE ...]

BIN/SYSTEM.INI picks the first program (PROGRAM_NUM: 0 field, 1 battle,
3 title, 4 movie); BIN/FIELD.INI sets where the field starts (start_map,
start_point, main_flag, debug, ...). Each NAME is changed in whichever of the
two has it; with none, PROGRAM_NUM=0: boot straight into the field, where the
start map opens with a message box. Then:

    make iso FILES=OUTDIR

The files are read from disc/ (make setup) or, on a machine where the disc is
only extracted, from $DISC; they are game data, so OUTDIR belongs under iso/.
"""

import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
FILES = ["BIN/SYSTEM.INI", "BIN/FIELD.INI"]


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    out = Path(sys.argv[1])
    settings = dict(a.split("=", 1) for a in sys.argv[2:]) or {"PROGRAM_NUM": "0"}
    disc = Path(os.environ.get("DISC") or Path.home() / "grandia2/disc")
    left = set(settings)
    for name in FILES:
        data = (disc / name).read_bytes()
        new = data
        for key, value in settings.items():
            new, n = re.subn(rb"^(%s[ \t]*=[ \t]*)[^\r\n]*" % re.escape(key.encode()),
                             lambda m: m[1] + value.encode(), new, flags=re.M)
            if n:
                left.discard(key)
        if new != data:
            (out / name).parent.mkdir(parents=True, exist_ok=True)
            (out / name).write_bytes(new)
            print(f"wrote {out / name}")
    if left:
        sys.exit(f"no such setting: {', '.join(sorted(left))}")


if __name__ == "__main__":
    main()
