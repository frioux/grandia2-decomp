#!/usr/bin/env python3
"""Build modified code on top of the built files, without moving anything.

    python3 tools/mod_build.py MOD_NAME...      (after make check)

The C files under src/mod/<binary>/ are compiled with -DMOD_NAME for each
name given and placed right above that overlay's .bss, where nothing else
lives up to the next load address; the overlay file grows to reach there. All
original code and data keep their addresses, so this does not depend on the
disassembly being relocatable (docs/binaries.md).

A file with a line `/* needs: MOD_NAME */` is left out unless that name is
given (its hooks too).

A comment `/* hook: Original = replacement */` points every `jal Original` in
the overlay's original code at `replacement`, which may call Original itself.

The result is build/mod/: the seven files, ready for

    make iso BUILDDIR=build/mod ISO_OUT=iso/mod.iso
"""

import re
import shutil
import struct
import subprocess
import sys
from pathlib import Path

from binaries import BINARIES, BY_NAME
from compile import compile_c
from shift_test import BSS_END, data_start

ROOT = Path(__file__).resolve().parent.parent
HOOK = re.compile(r"/\* hook: (\w+) = (\w+) \*/")
NEEDS = re.compile(r"/\* needs: (MOD_\w+) \*/")


def symbols(elf):
    """{name: address} of an ELF's defined symbols."""
    out = subprocess.run(["mips-linux-gnu-nm", "--defined-only", elf],
                         check=True, capture_output=True, text=True).stdout
    return {name: int(address, 16) & 0xFFFFFFFF for address, _, name in
            (line.split() for line in out.splitlines())}


def build(name, sources, defines, out):
    b = BY_NAME[name]
    objects, hooks = [], []
    for source in sources:
        obj = out / "obj" / f"{source.stem}.o"
        compile_c(source, obj, flags=[f"-D{d}" for d in defines])
        objects.append(obj)
        hooks += HOOK.findall(source.read_text())

    # crt0 also clears the 16 bytes at the end of .bss, so start past them
    base = BSS_END[name] + 0x40
    limit = 0x178000 if b.vram < 0x178000 else 0x250000
    elf = ROOT / f"build/{name}.elf"
    script = out / f"{name}.ld"
    script.write_text(f"SECTIONS {{ .mod {base:#x} : {{ *(.text*) *(.data*) *(.rodata*) *(.sdata*) "
                      f"*(.sbss*) *(.scommon) *(.bss*) *(COMMON) }} /DISCARD/ : {{ *(.reginfo) *(.mdebug*) "
                      f"*(.pdr) *(.comment) *(.gnu.attributes) *(.MIPS.abiflags) }} }}\n")
    # names resolve to what the built overlay defines, else by their address
    subprocess.run([sys.executable, ROOT / "tools/c_syms.py", out / f"{name}.syms.ld", out / "obj"], check=True)
    mod_elf = out / f"{name}.mod.elf"
    subprocess.run(["mips-linux-gnu-ld", "-EL", "--no-check-sections", "-o", mod_elf, "-T", script,
                    f"--just-symbols={elf}", "-T", out / f"{name}.syms.ld", *objects], check=True)
    blob_path = out / f"{name}.mod.bin"
    subprocess.run(["mips-linux-gnu-objcopy", "-O", "binary", "-j", ".mod", mod_elf, blob_path], check=True)
    blob = blob_path.read_bytes()
    if base + len(blob) > limit:
        sys.exit(f"{name}: the mod is {len(blob)} bytes, only {limit - base} are free")

    image = bytearray((ROOT / "build" / b.path).read_bytes())
    text_end = data_start(name)
    original, replacements = symbols(elf), symbols(mod_elf)
    for old, new in hooks:
        jal = struct.pack("<I", 0x0C000000 | original[old] >> 2)
        sites = [o for o in range(0, text_end, 4) if image[o:o + 4] == jal]
        if not sites:
            sys.exit(f"{name}: nothing calls {old}")
        for o in sites:
            struct.pack_into("<I", image, o, 0x0C000000 | replacements[new] >> 2)
        pointers = sum(1 for o in range(text_end, len(image) - 3, 4)
                       if struct.unpack_from("<I", image, o)[0] == original[old])
        print(f"{name}: {len(sites)} calls to {old} now call {new} at {replacements[new]:#x}"
              + (f" ({pointers} pointers to it left alone)" if pointers else ""))
    image += bytes(base - b.vram - len(image)) + blob
    (out / b.path).write_bytes(image)
    print(f"{name}: {len(blob)} bytes of mod code at {base:#x}, {limit - base - len(blob)} free")


def main():
    defines = sys.argv[1:]
    if not defines or not all(re.fullmatch(r"MOD_\w+", d) for d in defines):
        sys.exit("name the mods to switch on: MOD_...")
    out = ROOT / "build/mod"
    shutil.rmtree(out, ignore_errors=True)
    (out / "BIN").mkdir(parents=True)
    for b in BINARIES:
        shutil.copyfile(ROOT / "build" / b.path, out / b.path)
    for directory in sorted((ROOT / "src/mod").iterdir()):
        if directory.name not in BSS_END:
            sys.exit(f"{directory}: not an overlay")
        sources = [s for s in sorted(directory.glob("*.c"))
                   if all(name in defines for name in NEEDS.findall(s.read_text()))]
        if sources:
            build(directory.name, sources, defines, out)


if __name__ == "__main__":
    main()
