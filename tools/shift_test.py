#!/usr/bin/env python3
"""Link overlays with their code and data moved, and look for what did not.

    python3 tools/shift_test.py [--pad 0x40] [BINARY ...]     (after make check)

Each overlay is relinked with a gap right after its crt0, so everything behind
it, .bss included, sits higher. Names that carry an address (D_00236CC0) are
normally resolved to that address whether or not anything defines them; here
those inside the moved range move too.

With --code-from, only code moves (see relocate_text). Otherwise everything
does, and two links are made. One moves everything by 64 KiB, which changes the upper
half of every address, only to be compared with the original: a word that
still holds an address inside the moved range was not turned into a reference
by the disassembly (or is a number that looks like an address). The other
moves by --pad and is written, with the unshifted files as built, to
build/shift/, so that

    make iso BUILDDIR=build/shift ISO_OUT=iso/shift.iso

makes a disc to boot-test.

The report is the result: this does not fail for words left behind, because
some are expected until the splat configs cover them (AGENTS.md).
"""

import argparse
import re
import shutil
import struct
import subprocess
import sys
from pathlib import Path

from binaries import BINARIES, BY_NAME

ROOT = Path(__file__).resolve().parent.parent
# end of .bss, from each crt0 (docs/binaries.md)
BSS_END = {"field": 0x249A40, "battle": 0x1709A0, "title": 0x18F150,
           "movie": 0x10D228, "ending": 0x183260, "copylogo": 0x10AE20}
CRT0_SIZE = 0x40  # nops and crt0; the gap goes after it
PROBE = 0x10000
LD = "mips-linux-gnu-ld"
ASSIGN = re.compile(r"^(PROVIDE\()?(\S+) = (0x[0-9A-Fa-f]+)(\)?;.*)$")


def data_start(name):
    text = (ROOT / f"config/{name}.yaml").read_text()
    return int(re.search(r"\[(0x[0-9A-F]+), data", text)[1], 16)


def move_symbols(source, target, low, high, pad):
    out = []
    for line in source.read_text().splitlines():
        m = ASSIGN.match(line)
        if m and low <= int(m[3], 16) <= high:
            line = f"{m[1] or ''}{m[2]} = {int(m[3], 16) + pad:#x}{m[4]}"
        out.append(line)
    target.write_text("\n".join(out) + "\n")


def padded_crt0(name, out, pad):
    """The object holding the crt0 (often the program's main function too),
    reassembled with a gap behind the crt0."""
    b = BY_NAME[name]
    text = (ROOT / f"asm/{name}/{b.vram:06X}.s").read_text()
    end = re.search(rf"^endlabel func_{b.vram + 8:08X}\n(?: .*nop\n)?", text, re.M)
    if not end:
        sys.exit(f"{name}: crt0 not found")
    source = out / f"{name}.crt0.s"
    source.write_text(text[:end.end()] + f".space {pad:#x}\n" + text[end.end():])
    obj = out / f"{name}.crt0.o"
    subprocess.run(["mips-linux-gnu-as", "-EL", "-march=r5900", "-mabi=eabi", "-G0",
                    "-no-pad-sections", "-I", "asm/include", "-I", "include", "-o", obj, source],
                   check=True, cwd=ROOT)
    subprocess.run(["mips-linux-gnu-objcopy", "--set-section-alignment", ".text=8", obj], check=True)
    return obj


def link(name, out, pad):
    b = BY_NAME[name]
    script = (ROOT / f"linker_scripts/{name}.ld").read_text()
    first = f"build/asm/{name}/{b.vram:06X}.o("
    if first not in script:
        sys.exit(f"{name}: crt0 object not found in the linker script")
    script = script.replace(first, f"{padded_crt0(name, out, pad)}(")
    (out / f"{name}.ld").write_text(script)
    scripts = []
    for source in (ROOT / f"build/{name}.syms.ld",
                   ROOT / f"linker_scripts/{name}.undefined_syms.txt",
                   ROOT / f"linker_scripts/{name}.undefined_funcs.txt"):
        target = out / source.name
        move_symbols(source, target, b.vram + CRT0_SIZE, BSS_END[name], pad)
        scripts += ["-T", target]
    elf = out / f"{name}.elf"
    subprocess.run([LD, "-EL", "--no-check-sections", "-Map", out / f"{name}.map", "-o", elf,
                    "-T", out / f"{name}.ld", *scripts], check=True, cwd=ROOT)
    rom = out / f"{name}.rom"
    subprocess.run(["mips-linux-gnu-objcopy", "-O", "binary", "-j", f".{name}", elf, rom], check=True)
    return rom.read_bytes()


# registers a call does not preserve: at, v0-v1, a0-a3, t0-t9
CALLER_SAVED = set(range(1, 16)) | {24, 25}


def destination(w):
    """The general register an instruction writes, or None."""
    op, rt, rd, fn = w >> 26, (w >> 16) & 31, (w >> 11) & 31, w & 0x3F
    if op == 0:
        return None if fn in (8, 0x0F) or 0x30 <= fn <= 0x37 else rd
    if op == 0x1C:
        return rd
    if 0x08 <= op <= 0x0F or 0x20 <= op <= 0x27 or op in (0x19, 0x1A, 0x1B, 0x1E, 0x37):
        return rt
    return None


def uses(words, i):
    """(index, address) for each instruction that completes the address begun
    by the lui at words[i], following straight on through its function and
    through the registers an index is added into."""
    high = (words[i] & 0xFFFF) << 16
    holding = {(words[i] >> 16) & 31}
    end = None  # index of the last instruction, once known (a delay slot)
    for j in range(i + 1, min(i + 200, len(words))):
        w = words[j]
        op, rs, rt, fn = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 0x3F
        low = w & 0xFFFF
        if rs in holding:
            if op == 0x0D:  # ori
                yield j, high | low
            elif op in (0x08, 0x09, 0x19, 0x1A, 0x1B, 0x1E, 0x1F) or op >= 0x20:
                yield j, high + low - (0x10000 if low & 0x8000 else 0)
        written = destination(w)
        # addu, daddu: the address plus an index, or a move
        if op == 0 and fn in (0x21, 0x2D) and (rs in holding or rt in holding):
            holding.add(written)
        elif written in holding:
            holding.discard(written)
        holding.discard(0)
        if not holding or j == end:
            return
        if w == 0x03E00008:
            end = j + 1
        elif op == 3 or (op == 0 and fn == 9):  # a call, and its delay slot
            for slot in range(j + 1, min(j + 2, len(words))):
                s = words[slot]
                if (s >> 21) & 31 in holding and (s >> 26 >= 0x20 or s >> 26 in (0x08, 0x09, 0x19)):
                    l = s & 0xFFFF
                    yield slot, high + l - (0x10000 if l & 0x8000 else 0)
            holding -= CALLER_SAVED
            if not holding:
                return


def relocate_text(name, out, start):
    """Link with code moved above .bss, data and .bss staying where they are:
    a test of the references to code alone. Moves the objects from address
    `start` on, as many as fit below the next program's load address; what
    they leave behind is zeros."""
    b = BY_NAME[name]
    lines = (ROOT / f"linker_scripts/{name}.ld").read_text().splitlines()
    text = [i for i, l in enumerate(lines) if l.strip().endswith(".o(.text);")]
    data = [i for i, l in enumerate(lines) if l.strip().endswith((".o(.data);", ".o(.rodata);"))]
    address = [int(re.search(r"/([0-9A-F]+)\.o\(", lines[i])[1], 16) for i in text]
    address.append(b.vram + data_start(name))
    limit = 0x178000 if b.vram < 0x178000 else 0x250000
    room = limit - BSS_END[name] - 0x40
    moved, used = [], 0
    for k in range(1, len(text)):  # never the crt0's object
        size = address[k + 1] - address[k]
        if address[k] >= start and used + size + 16 <= room:
            moved.append(k)
            used += size + 16
        elif moved:
            break
    if not moved:
        sys.exit(f"{name}: no code from {start:#x} fits in the {room:#x} free bytes")
    code = [lines[text[k]] for k in moved]
    above = BSS_END[name] + 0x40 - b.vram
    new = []
    for i, line in enumerate(lines):
        if i in [text[k] for k in moved]:
            k = text.index(i)
            if k + 1 not in moved:  # keep what follows where it was
                new.append(f"        . = {address[k + 1] - b.vram:#x};")
            continue
        if i == min(data):
            new.append(f"        . = {data_start(name):#x};")
        new.append(line)
        if i == max(data):
            new += [f"        . = {above:#x};", *code]
    (out / f"{name}.ld").write_text("\n".join(new) + "\n")
    print(f"{name:9} {address[moved[0]]:#x}-{address[moved[-1] + 1]:#x} ({len(moved)} objects) "
          f"moved to {b.vram + above:#x}")
    scripts = []
    for source in (ROOT / f"build/{name}.syms.ld",
                   ROOT / f"linker_scripts/{name}.undefined_syms.txt",
                   ROOT / f"linker_scripts/{name}.undefined_funcs.txt"):
        scripts += ["-T", source]
    elf = out / f"{name}.elf"
    subprocess.run([LD, "-EL", "--no-check-sections", "-Map", out / f"{name}.map", "-o", elf,
                    "-T", out / f"{name}.ld", *scripts], check=True, cwd=ROOT)
    rom = out / f"{name}.rom"
    subprocess.run(["mips-linux-gnu-objcopy", "-O", "binary", "-j", f".{name}", elf, rom], check=True)
    return rom.read_bytes()


def check(name, image, pad):
    """What still points into the moved range. Returns (jumps, data, pairs):
    jumps, data words, and addresses built by an unrelocated lui."""
    b = BY_NAME[name]
    original = (ROOT / "disc" / b.path).read_bytes()
    low, high = b.vram + CRT0_SIZE, BSS_END[name]
    text_end = data_start(name)  # file offset
    words = struct.unpack(f"<{len(original) // 4}I", original[:len(original) // 4 * 4])
    jumps, data, pairs = [], [], []
    for off in range(0, len(original) - 3, 4):
        old, = struct.unpack_from("<I", original, off)
        new_off = off if off < CRT0_SIZE else off + pad
        new, = struct.unpack_from("<I", image, new_off)
        if old != new:
            continue
        address = b.vram + off
        if off < text_end:
            if old >> 26 in (2, 3) and low <= (old & 0x3FFFFFF) << 2 < high:
                jumps.append((address, (old & 0x3FFFFFF) << 2))
            elif old >> 26 == 0x0F:
                target = next((t for _, t in uses(words, off // 4) if low <= t <= high), None)
                if target is not None:
                    pairs.append((address, target))
        elif low <= old < high and old % 4 == 0:
            data.append((address, old))
    return jumps, data, pairs


def main():
    p = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    p.add_argument("--pad", type=lambda s: int(s, 0), default=0x40)
    p.add_argument("--list", type=int, default=0, help="how many of each kind to show")
    p.add_argument("--code-from", type=lambda s: int(s, 0), metavar="ADDR",
                   help="move only code, from this address on, to above .bss")
    p.add_argument("binaries", nargs="*", default=list(BSS_END))
    args = p.parse_args()
    if args.pad % 8:
        sys.exit("--pad must keep functions 8-byte aligned")
    out = ROOT / "build/shift"
    shutil.rmtree(out, ignore_errors=True)
    (out / "BIN").mkdir(parents=True)
    probe = out / "probe"
    probe.mkdir()
    for b in BINARIES:
        shutil.copyfile(ROOT / "build" / b.path, out / b.path)
    for name in args.binaries:
        if name not in BSS_END:
            sys.exit(f"{name}: only overlays can be shifted ({', '.join(BSS_END)})")
        room = (0x178000 if BY_NAME[name].vram < 0x178000 else 0x250000) - BSS_END[name]
        if args.pad > room:
            sys.exit(f"{name}: only {room:#x} bytes free above its .bss")
        if args.code_from is not None:
            (out / BY_NAME[name].path).write_bytes(relocate_text(name, out, args.code_from))
            continue
        jumps, data, constants = check(name, link(name, probe, PROBE), PROBE)
        (out / BY_NAME[name].path).write_bytes(link(name, out, args.pad))
        print(f"{name:9} {room:#x} bytes free above .bss; left behind: "
              f"{len(jumps)} jumps, {len(data)} data words, {len(constants)} lui addresses")
        for kind, found in (("jump", jumps), ("data", data), ("lui", constants)):
            for address, value in found[:args.list]:
                print(f"    {kind:5} at {address:#010x} holds {value:#010x}")


if __name__ == "__main__":
    main()
