#!/usr/bin/env python3
"""Make the seven files from the built images and compare them with the disc's.

An overlay image is the file itself. The main executable is the disc's ELF
with its loadable segment replaced by the built one (headers, the unloaded
sections and the section table are not code and come from the disc).
"""

import hashlib
import sys
from pathlib import Path

from binaries import BINARIES, MAIN_FILE_OFFSET, MAIN_LOAD_SIZE

ROOT = Path(__file__).resolve().parent.parent


def build(b):
    image = (ROOT / "build" / f"{b.name}.rom").read_bytes()
    disc = (ROOT / "disc" / b.path).read_bytes()
    size = MAIN_LOAD_SIZE if b.name == "main" else len(disc)
    # the assembler rounds the last section up with zeros
    if len(image) > size and not any(image[size:]):
        image = image[:size]
    if b.name == "main" and len(image) == size:
        image = disc[:MAIN_FILE_OFFSET] + image + disc[MAIN_FILE_OFFSET + size:]
    out = ROOT / "build" / b.path
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_bytes(image)
    return image, disc


def main():
    failed = False
    for b in BINARIES:
        image, disc = build(b)
        name = b.path.split("/")[-1]
        if hashlib.sha1(image).hexdigest() == b.sha1:
            print(f"OK       {name}")
            continue
        failed = True
        diff = next((i for i, (x, y) in enumerate(zip(image, disc)) if x != y), min(len(image), len(disc)))
        base = b.vram - (MAIN_FILE_OFFSET if b.name == "main" else 0)
        print(f"FAILED   {name}: built {len(image)} bytes, disc {len(disc)}; "
              f"first difference at file offset {diff:#x} (address {base + diff:#x})")
    sys.exit(failed)


if __name__ == "__main__":
    main()
