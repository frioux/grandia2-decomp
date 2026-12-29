"""Compare a compiled object with the disc's code, relocations applied."""

import re
import struct
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
GP = 0x4096F0
OWN_DATA = (".data", ".sdata", ".lit4", ".lit8", ".sbss", ".bss")
SHT_SYMTAB, STT_FUNC, STT_SECTION = 2, 2, 3
RELOCATIONS = {2: "R_MIPS_32", 4: "R_MIPS_26", 5: "R_MIPS_HI16", 6: "R_MIPS_LO16", 7: "R_MIPS_GPREL16"}


# what ee-gcc calls libgcc's double routines, which carry GCC's own names in
# src/lib and config/
ALIASES = {"dpadd": "__adddf3", "dpsub": "__subdf3", "dpmul": "__muldf3", "dpdiv": "__divdf3",
           "dpcmp": "__cmpdf2", "litodp": "__floatsidf", "dptoli": "__fixdfsi", "dptoul": "__fixunsdfsi",
           "fptodp": "__extendsfdf2", "dptofp": "__truncdfsf2", "fptoui": "__fixunssfsi"}


def symbol_table(binary):
    """Addresses of names that don't carry one."""
    names = {}
    paths = [ROOT / "config/symbol_addrs.txt", ROOT / f"config/symbol_addrs.{binary}.txt"]
    if binary == "modules":     # loaded into the battle, whose names they use
        paths.insert(1, ROOT / "config/symbol_addrs.battle.txt")
    paths += [ROOT / f"linker_scripts/{binary}.undefined_{kind}.txt" for kind in ("syms_auto", "syms", "funcs")]
    for path in paths:
        if path.exists():
            names.update((n, int(a, 16)) for n, a in
                         re.findall(r"^(\w+) = 0x([0-9A-Fa-f]+);", path.read_text(), re.M))
    names.update((alias, names[name]) for alias, name in ALIASES.items() if name in names)
    return names


def sext(value):
    return value - 0x10000 if value & 0x8000 else value


def words_of(data):
    return [int.from_bytes(data[o:o + 4], "little") for o in range(0, len(data), 4)]


class Object:
    """What matters of one compiled C file."""

    def __init__(self, obj):
        # read here, not through binutils: `make check` alone opens over a
        # thousand objects
        data = Path(obj).read_bytes()
        shoff, = struct.unpack_from("<I", data, 32)
        shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 46)
        headers = [struct.unpack_from("<10I", data, shoff + i * shentsize) for i in range(shnum)]

        def string(table, at):
            start = headers[table][4] + at
            return data[start:data.index(b"\0", start)].decode()

        names = [string(shstrndx, h[0]) for h in headers]
        contents = {n: data[h[4]:h[4] + h[5]] for n, h in zip(names, headers)}
        self.sizes = {n: h[5] for n, h in zip(names, headers) if n}
        self.text = words_of(contents[".text"])
        self.rodata = contents.get(".rodata", b"")
        self.functions = {}     # name -> (offset in .text, size)
        symbols = []            # by index, as relocations refer to them
        for h in headers:
            if h[1] != SHT_SYMTAB:
                continue
            for at in range(h[4], h[4] + h[5], 16):
                name, value, size, info, _, shndx = struct.unpack_from("<IIIBBH", data, at)
                kind = info & 0xF
                symbols.append(names[shndx] if kind == STT_SECTION else string(h[6], name))
                if kind == STT_FUNC and shndx:
                    self.functions[symbols[-1]] = (value, size)
        self.relocs = {".text": [], ".rodata": []}     # [(offset, type, symbol)]
        for section, found in self.relocs.items():
            for offset, info in struct.iter_unpack("<II", contents.get(f".rel{section}", b"")):
                kind = RELOCATIONS.get(info & 0xFF, f"R_MIPS_{info & 0xFF}")
                found.append((offset, kind, symbols[info >> 8]))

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
        # constants before a jump table: 8 lower than what is after it means the
        # piece starts 8 past a 16-byte boundary and the table needs its padding
        if base % 16 == 0 and base - 8 in found:
            base -= 8
            count = found[base]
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

    def relocated_rodata(self, text_base, rodata_at=None, value_of=lambda symbol: None):
        """.rodata with its jump tables pointing where the code would be, and
        its other pointers where value_of (or .rodata's own place) says."""
        data = bytearray(self.rodata)
        for offset, kind, symbol in self.relocs[".rodata"]:
            if kind != "R_MIPS_32":
                continue
            addend = int.from_bytes(data[offset:offset + 4], "little")
            base = (text_base(addend) if symbol == ".text" else
                    rodata_at if symbol == ".rodata" else value_of(symbol))
            if base is not None:
                data[offset:offset + 4] = ((base + addend) & 0xFFFFFFFF).to_bytes(4, "little")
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
