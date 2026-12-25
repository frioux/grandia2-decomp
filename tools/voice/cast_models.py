#!/usr/bin/env python3
"""Identify the NPC models of every map and dump their textures.

    cast_models.py <disc_dir> <out_dir>

Entry 2 of a map archive holds its character models. The model id of an NPC
placement record is the index of the model (NJCM chunk) in that entry, and a
GIXL chunk names the global texture indices of the models that follow it.
Global indices mean the same texture on every map, so the list of indices (the
model "code") identifies a look across maps. The textures are GBIX/PVRT chunks
in the other entries.

Writes <out_dir>/models.json:
    {"maps": {map: {model id: code}},
     "models": {code: {textures, maps, variants, png}}}
<out_dir>/models/<code>.png (all textures of one model side by side) and
<out_dir>/models/sheet_NN.png (several models, each labelled with its code).
"""

import collections
import glob
import hashlib
import json
import os
import re
import struct
import sys

from script_extract import (afs, argb1555, argb4444, load_maps, read, rgb565,
                            unl62c, write_png)

CELL = 128                  # textures are shown at this size in the PNGs
SHEET_COLUMNS, SHEET_ROWS, MODEL_CELLS = 2, 8, 4


def blocks(entry):
    """Decompressed L62C blocks of an archive entry (or the entry itself)."""
    if entry[:4] != b"L62C":
        return [entry]
    found, at = [], 0
    while True:
        at = entry.find(b"L62C", at)
        if at < 0:
            return found
        try:
            found.append(unl62c(entry[at:]))
        except (IndexError, AssertionError, struct.error):
            at += 4
            continue
        at += max(struct.unpack_from("<I", entry, at + 4)[0], 4)


def model_codes(entry):
    """[code] per model of entry 2; a model without its own list keeps the last."""
    codes, current = [], None
    for data in blocks(entry):
        for match in re.finditer(rb"GIXL|NJCM", data):
            if match.group() == b"NJCM":
                codes.append(current)
                continue
            count = struct.unpack_from("<H", data, match.start() + 8)[0]
            ids = struct.unpack_from("<%dI" % count, data, match.start() + 12)
            current = tuple(ids)
    return codes


def textures(entries):
    """global index -> PVRT chunk, for every GBIX texture of a map."""
    found = {}
    for entry in entries[1:]:
        for data in blocks(entry):
            for match in re.finditer(rb"GBIX", data):
                at = match.start()
                length, index = struct.unpack_from("<II", data, at + 4)
                start = at + 8 + length
                if data[start:start + 4] != b"PVRT":
                    continue
                size = struct.unpack_from("<I", data, start + 4)[0]
                found[index] = data[start:start + 8 + size]
    return found


def twiddle(x, y):
    out = 0
    for bit in range(10):
        out |= (y >> bit & 1) << (2 * bit) | (x >> bit & 1) << (2 * bit + 1)
    return out


def decode(chunk):
    """(width, height, RGB rows) of a square twiddled or (small) VQ PVR."""
    size = struct.unpack_from("<I", chunk, 4)[0] - 8
    pixel, layout, width, height = struct.unpack_from("<BB2xHH", chunk, 8)
    convert = {0: argb1555, 1: rgb565, 2: argb4444}[pixel]
    rows = [bytearray(width * 4) for _ in range(height)]
    if layout == 1:
        texels = struct.unpack_from("<%dH" % (width * height), chunk, 16)
        for y in range(height):
            for x in range(width):
                rows[y][4 * x:4 * x + 4] = convert(texels[twiddle(x, y)])
    elif layout in (3, 16):
        colours = (size - width * height // 4) // 2
        book = [convert(p)
                for p in struct.unpack_from("<%dH" % colours, chunk, 16)]
        indices = chunk[16 + 2 * colours:]
        for y in range(height // 2):
            for x in range(width // 2):
                code = indices[twiddle(x, y)] * 4
                for n, (dx, dy) in enumerate(((0, 0), (0, 1), (1, 0), (1, 1))):
                    px = 4 * (2 * x + dx)
                    rows[2 * y + dy][px:px + 4] = book[code + n]
    else:
        raise ValueError("unsupported PVR layout %d" % layout)
    for row in rows:                       # alpha is not wanted for looking
        row[3::4] = b"\xff" * width
    return width, height, rows


def paste(canvas, image, left, top, size):
    """Nearest-neighbour scale a square image into the canvas."""
    width, height, rows = image
    for y in range(size):
        source = rows[y * height // size]
        line = canvas[top + y]
        for x in range(size):
            sx = x * width // size
            line[4 * (left + x):4 * (left + x) + 4] = source[4 * sx:4 * sx + 4]


# 3x5 glyphs for labelling sheets with model codes.
FONT = {
    "0": "75557", "1": "26227", "2": "71747", "3": "71717", "4": "55711",
    "5": "74717", "6": "74757", "7": "71111", "8": "75757", "9": "75717",
    "a": "25755", "b": "65656", "c": "74447", "d": "65556", "e": "74647",
    "f": "74644", "+": "02720", "-": "00700",
}


def label(canvas, text, left, top, scale=3):
    for number, char in enumerate(text):
        for y, bits in enumerate(FONT[char]):
            for x in range(3):
                if int(bits) >> (2 - x) & 1:
                    for dy in range(scale):
                        at = 4 * (left + (4 * number + x) * scale)
                        canvas[top + y * scale + dy][at:at + 4 * scale] = \
                            b"\xff\xff\x00\xff" * scale


def blank(width, height):
    return [bytearray(b"\x30\x30\x30\xff" * width) for _ in range(height)]


def natural(code):
    return tuple(int(x, 16) for x in code.split("+"))


def main(argv):
    if len(argv) != 3:
        sys.exit(__doc__)
    disc, out = argv[1], argv[2]
    folder = os.path.join(out, "models")
    os.makedirs(folder, exist_ok=True)

    maps, models, images = {}, {}, {}
    unresolved = []
    for name, data, words in load_maps(disc):
        if data is None:
            continue
        count, offset = words[18], words[19]
        used = sorted({struct.unpack_from("<H", data, offset + 120 * i + 4)[0]
                       for i in range(count)})
        entries = afs(read(os.path.join(disc, "MAP", name + ".AFS")))
        codes = model_codes(entries[2])
        found = textures(entries)
        table = {}
        for model in used:
            ids = codes[model] if model < len(codes) else None
            if not ids:
                unresolved.append("%s/m%d" % (name, model))
                continue
            code = "+".join("%x" % i for i in ids)
            table[str(model)] = code
            info = models.setdefault(code, {
                "textures": ["%x" % i for i in ids], "maps": [],
                "variants": {}, "png": None})
            info["maps"].append(name)
            chunks = [found[i] for i in ids if i in found]
            digest = hashlib.md5(b"".join(chunks)).hexdigest()[:8]
            info["variants"].setdefault(digest, []).append(name)
            if code not in images and chunks:
                images[code] = [decode(c) for c in chunks]
        maps[name] = table

    for code, pictures in images.items():
        pictures = sorted(pictures, key=lambda p: -p[0])
        canvas = blank(CELL * len(pictures) * 2, CELL * 2)
        for number, picture in enumerate(pictures):
            paste(canvas, picture, number * CELL * 2, 0, CELL * 2)
        write_png(os.path.join(folder, code + ".png"), len(canvas[0]) // 4,
                  len(canvas), canvas)
        models[code]["png"] = "models/%s.png" % code

    ordered = sorted(images, key=natural)
    per_sheet = SHEET_COLUMNS * SHEET_ROWS
    for sheet in range(0, len(ordered), per_sheet):
        width = SHEET_COLUMNS * (MODEL_CELLS * CELL + 8)
        canvas = blank(width, SHEET_ROWS * (CELL + 24))
        for slot, code in enumerate(ordered[sheet:sheet + per_sheet]):
            left = slot % SHEET_COLUMNS * (MODEL_CELLS * CELL + 8)
            top = slot // SHEET_COLUMNS * (CELL + 24)
            label(canvas, code, left + 4, top + 4)
            biggest = sorted(images[code], key=lambda p: -p[0])[:MODEL_CELLS]
            for number, picture in enumerate(biggest):
                paste(canvas, picture, left + number * CELL, top + 24, CELL)
            models[code]["sheet"] = "models/sheet_%02d.png" % (sheet // per_sheet)
        write_png(os.path.join(folder, "sheet_%02d.png" % (sheet // per_sheet)),
                  width, len(canvas), canvas)

    with open(os.path.join(out, "models.json"), "w") as f:
        json.dump({"maps": maps, "models": models}, f, indent=1, sort_keys=True)
    print("maps: %d, distinct model codes used by NPCs: %d (%d with textures)"
          % (len(maps), len(models), len(images)))
    print("sheets: %d" % len(glob.glob(os.path.join(folder, "sheet_*.png"))))
    print("codes with differing texture content across maps: %d"
          % sum(len(m["variants"]) > 1 for m in models.values()))
    print("unresolved (map/model): %d %s" % (len(unresolved), unresolved[:10]))


if __name__ == "__main__":
    main(sys.argv)
