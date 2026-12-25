#!/usr/bin/env python3
"""Copy the game's code files from an extracted disc into disc/ and check them.

    python3 tools/setup.py /path/to/extracted/disc

Also writes disc/main.rom, the flat image of the ELF's loadable segment,
which is what splat disassembles. With no argument, checks what is in disc/.
"""

import hashlib
import shutil
import sys
from pathlib import Path

from binaries import BINARIES, MAIN_FILE_OFFSET, MAIN_LOAD_SIZE

ROOT = Path(__file__).resolve().parent.parent
DISC = ROOT / "disc"


def main():
    source = Path(sys.argv[1]).expanduser() if len(sys.argv) > 1 and sys.argv[1] else DISC
    files = {}
    bad = []
    for b in BINARIES:
        path = source / b.path
        if not path.is_file():
            bad.append(f"{path}: missing")
            continue
        data = path.read_bytes()
        if hashlib.sha1(data).hexdigest() != b.sha1:
            bad.append(f"{path}: not the USA release's file (SHA-1 differs)")
        files[b.path] = data
    if bad:
        sys.exit("\n".join(bad) + "\nPass the extracted disc with make setup DISC=<dir>.")
    if source.resolve() != DISC:
        for name in files:
            (DISC / name).parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(source / name, DISC / name)
    elf = files["SLUS_201.94"]
    (DISC / "main.rom").write_bytes(elf[MAIN_FILE_OFFSET:MAIN_FILE_OFFSET + MAIN_LOAD_SIZE])
    print(f"{len(files)} code files verified in disc/")


if __name__ == "__main__":
    main()
