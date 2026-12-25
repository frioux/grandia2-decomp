"""Compare a compiled object with the disc's code, relocations applied."""

import re
import subprocess
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
GP = 0x4096F0
OWN_DATA = (".data", ".sdata", ".lit4", ".lit8", ".sbss", ".bss")


# what ee-gcc calls libgcc's double routines, which carry GCC's own names in
# src/lib and config/
ALIASES = {"dpadd": "__adddf3", "dpsub": "__subdf3", "dpmul": "__muldf3", "dpdiv": "__divdf3",
           "dpcmp": "__cmpdf2", "litodp": "__floatsidf", "dptoli": "__fixdfsi", "dptoul": "__fixunsdfsi",
           "fptodp": "__extendsfdf2", "dptofp": "__truncdfsf2"}


def symbol_table(binary):
    """Addresses of names that don't carry one."""
    names = {}
    paths = [ROOT / "config/symbol_addrs.txt", ROOT / f"config/symbol_addrs.{binary}.txt"]
    paths += [ROOT / f"linker_scripts/{binary}.undefined_{kind}.txt" for kind in ("syms_auto", "syms", "funcs")]
    for path in paths:
        if path.exists():
            names.update((n, int(a, 16)) for n, a in
                         re.findall(r"^(\w+) = 0x([0-9A-Fa-f]+);", path.read_text(), re.M))
    names.update((alias, names[name]) for alias, name in ALIASES.items() if name in names)
    return names


def readelf(option, obj):
    return subprocess.run(["mips-linux-gnu-readelf", option, "-W", obj], check=True,
                          capture_output=True, text=True).stdout


def sext(value):
    return value - 0x10000 if value & 0x8000 else value


def section_bytes(obj, name):
    raw = Path(f"{obj}{name}")
    subprocess.run(["mips-linux-gnu-objcopy", "-O", "binary", "-j", name,
                    "--set-section-flags", f"{name}=alloc,load,contents", obj, raw], check=True)
    return raw.read_bytes()


def words_of(data):
    return [int.from_bytes(data[o:o + 4], "little") for o in range(0, len(data), 4)]


class Object:
    """What matters of one compiled C file."""

    def __init__(self, obj):
        self.sizes = {m.group(1): int(m.group(2), 16) for m in re.finditer(
            r"\]\s+(\.\S+)\s+\S+\s+[0-9a-f]+\s+[0-9a-f]+\s+([0-9a-f]+)", readelf("-S", obj))}
        self.text = words_of(section_bytes(obj, ".text"))
        self.rodata = section_bytes(obj, ".rodata") if self.sizes.get(".rodata") else b""
        self.functions = {}     # name -> (offset in .text, size)
        for line in readelf("-s", obj).splitlines():
            f = line.split()
            if len(f) == 8 and f[3] == "FUNC" and f[6] != "UND":
                self.functions[f[7]] = (int(f[1], 16), int(f[2], 0))
        self.relocs = {".text": [], ".rodata": []}     # [(offset, type, symbol)]
        section = None
        for line in readelf("-r", obj).splitlines():
            if line.startswith("Relocation section"):
                section = next((s for s in self.relocs if f"'.rel{s}'" in line), None)
            f = line.split()
            if section and len(f) >= 5 and f[2].startswith("R_MIPS"):
                self.relocs[section].append((int(f[0], 16), f[2], f[4]))

    def own_data(self):
        return [s for s in OWN_DATA if self.sizes.get(s)]

    def hi_lo(self):
        """(HI16 index, LO16 offset, symbol) for every pair in .text."""
        relocs = self.relocs[".text"]
        for i, (offset, kind, symbol) in enumerate(relocs):
            if kind == "R_MIPS_HI16":
                low = next((o for o, t, s in relocs[i + 1:] if t == "R_MIPS_LO16" and s == symbol), None)
                yield offset, low, symbol

    def rodata_base(self, theirs):
        """Where the disc's code says this object's .rodata starts, or None.

        theirs: {offset in our .text: the disc's word for that instruction}.
        Returns (address, number of references that disagree).
        """
        found = Counter()
        for high, low, symbol in self.hi_lo():
            if symbol == ".rodata" and low is not None and high in theirs and low in theirs:
                ours = ((self.text[high // 4] & 0xFFFF) << 16) + sext(self.text[low // 4] & 0xFFFF)
                disc = ((theirs[high] & 0xFFFF) << 16) + sext(theirs[low] & 0xFFFF)
                found[disc - ours] += 1
        if not found:
            return None, 0
        base, count = found.most_common(1)[0]
        return base, sum(found.values()) - count

    def relocate(self, text_base, rodata_base, value_of):
        """.text as words with relocations applied, and the offsets that
        couldn't be (unknown name or type).

        text_base(offset) gives the address .text offset 0 would have for the
        code at that offset; value_of(name) a name's address or None.
        """
        words = list(self.text)
        unknown = set()
        lows = {high: low for high, low, _ in self.hi_lo()}
        for offset, kind, symbol in self.relocs[".text"]:
            if symbol == ".text":
                value = text_base(offset)
            elif symbol == ".rodata":
                value = rodata_base
            else:
                value = value_of(symbol)
            k = offset // 4
            field = words[k] & 0xFFFF
            if value is None:
                unknown.add(offset)
            elif kind == "R_MIPS_26":
                target = ((words[k] & 0x3FFFFFF) << 2) + value
                words[k] = (words[k] & 0xFC000000) | ((target >> 2) & 0x3FFFFFF)
            elif kind == "R_MIPS_LO16":
                words[k] = (words[k] & 0xFFFF0000) | ((value + sext(field)) & 0xFFFF)
            elif kind == "R_MIPS_HI16" and lows.get(offset) is not None:
                addend = (field << 16) + sext(self.text[lows[offset] // 4] & 0xFFFF)
                words[k] = (words[k] & 0xFFFF0000) | (((value + addend + 0x8000) >> 16) & 0xFFFF)
            elif kind == "R_MIPS_GPREL16":
                words[k] = (words[k] & 0xFFFF0000) | ((value + sext(field) - GP) & 0xFFFF)
            else:
                unknown.add(offset)
        return words, unknown

    def relocated_rodata(self, text_base):
        """.rodata with its jump tables pointing where the code would be."""
        data = bytearray(self.rodata)
        for offset, kind, symbol in self.relocs[".rodata"]:
            if kind == "R_MIPS_32" and symbol == ".text":
                addend = int.from_bytes(data[offset:offset + 4], "little")
                data[offset:offset + 4] = ((text_base(addend) + addend) & 0xFFFFFFFF).to_bytes(4, "little")
        return bytes(data)


def resolver(addresses, names):
    def value_of(symbol):
        if m := re.fullmatch(r"(?:D|func|jtbl)_([0-9A-F]{8})", symbol):
            return int(m.group(1), 16)
        return addresses.get(symbol, names.get(symbol))
    return value_of


def check_object(obj, addresses, image, vram, names):
    """The functions of `obj` that equal the disc's code at their addresses.

    addresses: {function: address}; image: the flat file loaded at vram.
    Returns the set of matching names, or an empty set if the object has data
    of its own (which would have to be placed).
    """
    o = Object(obj)
    if o.rodata or o.own_data():
        return set()
    matching = set()
    for name, (at, size) in o.functions.items():
        if name not in addresses:
            continue
        words, unknown = o.relocate(lambda _: addresses[name] - at, None, resolver(addresses, names))
        start = addresses[name] - vram
        if (not any(at <= u < at + size for u in unknown)
                and words[at // 4:(at + size) // 4] == words_of(image[start:start + size])):
            matching.add(name)
    return matching
