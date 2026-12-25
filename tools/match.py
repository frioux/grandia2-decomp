"""Compare a compiled object with the disc's code, relocations applied."""

import re
import subprocess

from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
GP = 0x4096F0


def symbol_table(binary):
    """Addresses of names that don't carry one."""
    names = {}
    paths = [ROOT / "config/symbol_addrs.txt", ROOT / f"config/symbol_addrs.{binary}.txt"]
    paths += [ROOT / f"linker_scripts/{binary}.undefined_{kind}.txt" for kind in ("syms_auto", "syms", "funcs")]
    for path in paths:
        if path.exists():
            names.update((n, int(a, 16)) for n, a in
                         re.findall(r"^(\w+) = 0x([0-9A-Fa-f]+);", path.read_text(), re.M))
    return names


def readelf(option, obj):
    return subprocess.run(["mips-linux-gnu-readelf", option, "-W", obj], check=True,
                          capture_output=True, text=True).stdout


def sext(value):
    return value - 0x10000 if value & 0x8000 else value


def check_object(obj, addresses, image, vram, names):
    """The functions of `obj` that equal the disc's code at their addresses.

    addresses: {function: address}; image: the flat file loaded at vram.
    Returns the set of matching names, or an empty set if the object has data
    of its own (which would have to be placed).
    """
    sections = readelf("-S", obj)
    index_of = {}
    for m in re.finditer(r"\[\s*(\d+)\]\s+(\.\S+)\s+\S+\s+[0-9a-f]+\s+[0-9a-f]+\s+([0-9a-f]+)", sections):
        index_of[m.group(2)] = m.group(1)
        if m.group(2) in (".data", ".rodata", ".sdata", ".lit4", ".lit8", ".sbss", ".bss") and int(m.group(3), 16):
            return set()
    raw = Path(str(obj) + ".text")
    subprocess.run(["mips-linux-gnu-objcopy", "-O", "binary", "-j", ".text", obj, raw], check=True)
    text = raw.read_bytes()
    functions = {}
    for line in readelf("-s", obj).splitlines():
        f = line.split()
        if len(f) == 8 and f[3] == "FUNC" and f[6] != "UND":
            functions[f[7]] = (int(f[1], 16), int(f[2], 0))
    relocs = []
    in_text = False
    for line in readelf("-r", obj).splitlines():
        if line.startswith("Relocation section"):
            in_text = "'.rel.text'" in line
        f = line.split()
        if in_text and len(f) >= 5 and f[2].startswith("R_MIPS"):
            relocs.append((int(f[0], 16), f[2], f[4]))

    matching = set()
    for name, (at, size) in functions.items():
        if name not in addresses:
            continue
        address = addresses[name]
        words = [int.from_bytes(text[o:o + 4], "little") for o in range(at, at + size, 4)]
        ok = True
        for i, (offset, kind, symbol) in enumerate(relocs):
            if not at <= offset < at + size:
                continue
            if symbol == ".text":
                value = address - at
            elif m := re.fullmatch(r"(?:D|func|jtbl)_([0-9A-F]{8})", symbol):
                value = int(m.group(1), 16)
            elif symbol in addresses:
                value = addresses[symbol]
            elif symbol in names:
                value = names[symbol]
            else:
                ok = False
                break
            k = (offset - at) // 4
            field = words[k] & 0xFFFF
            if kind == "R_MIPS_26":
                target = ((words[k] & 0x3FFFFFF) << 2) + value
                words[k] = (words[k] & 0xFC000000) | ((target >> 2) & 0x3FFFFFF)
            elif kind == "R_MIPS_LO16":
                words[k] = (words[k] & 0xFFFF0000) | ((value + sext(field)) & 0xFFFF)
            elif kind == "R_MIPS_HI16":
                low = next((o for o, t, s in relocs[i + 1:] if t == "R_MIPS_LO16" and s == symbol), None)
                if low is None:
                    ok = False
                    break
                addend = (field << 16) + sext(int.from_bytes(text[low:low + 4], "little") & 0xFFFF)
                words[k] = (words[k] & 0xFFFF0000) | (((value + addend + 0x8000) >> 16) & 0xFFFF)
            elif kind == "R_MIPS_GPREL16":
                words[k] = (words[k] & 0xFFFF0000) | ((value + sext(field) - GP) & 0xFFFF)
            else:
                ok = False
                break
        start = address - vram
        if ok and b"".join(w.to_bytes(4, "little") for w in words) == image[start:start + size]:
            matching.add(name)
    return matching
