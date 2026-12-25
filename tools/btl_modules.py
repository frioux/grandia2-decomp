#!/usr/bin/env python3
"""The relocatable code modules of BTL/BIN.AFS (docs/battle-modules.md).

    btl_modules.py list                  every module: sizes and function count
    btl_modules.py info N                its sections and relocations
    btl_modules.py dis N [--base ADDR]   disassemble it, naming what it refers to
    btl_modules.py refs ADDR...          modules that use a slot address
    btl_modules.py stats                 code size, and how much of it repeats
    btl_modules.py exports               the table BATTLE.BIN offers the modules

Reads the disc (--disc DIR, default /disc or disc/) and prints to stdout.
Nothing it reads belongs in the repository. Disassembly needs `rabbitizer`,
which splat depends on, so it is in the build container."""

import argparse
import collections
import hashlib
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ARCHIVE = "BTL/BIN.AFS"

# ELF section types and the relocations the modules use
SHT_PROGBITS, SHT_REL, SHT_NOBITS = 1, 9, 8
R_MIPS_32, R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16 = 2, 4, 5, 6

# Main executable: the tables of pointers it copies to low addresses
# (docs/binaries.md), as (copied to, copied from, bytes).
MAIN_TABLES = [
    (0x100000, 0x3E9A00, 0x200), (0x100200, 0x3E9B28, 0x100), (0x100300, 0x3E9BD4, 0x100),
    (0x100400, 0x3E9C88, 0x1000), (0x101400, 0x3EA348, 0x100), (0x101500, 0x3EA434, 0x100),
    (0x101600, 0x3EA530, 0x100), (0x101700, 0x3EA6C4, 0x200), (0x101900, 0x3EA5F4, 0x100),
    (0x102000, 0x3EA820, 0x200), (0x102200, 0x3EA9E0, 0x100), (0x103300, 0x3EA920, 0xB00),
    (0x103E00, 0x3EAA60, 0x200), (0x104000, 0x3EAA40, 0x200),
]
EXPORT_FIRST, EXPORT_END = 0x108050, 0x1083B0
BATTLE_BASE = 0x108000


class Module:
    def __init__(self, data):
        self.data = data
        fields = struct.unpack_from("<HHIIIIIHHHHHH", data, 16)
        self.type, shoff = fields[0], fields[5]
        shsize, count, strings = fields[10], fields[11], fields[12]
        heads = [struct.unpack_from("<10I", data, shoff + i * shsize) for i in range(count)]
        names = heads[strings][4]
        self.sections = {}
        for head in heads[1:]:
            start = names + head[0]
            name = data[start:data.index(b"\0", start)].decode()
            self.sections[name] = dict(type=head[1], addr=head[3], offset=head[4], size=head[5])

    def body(self, name):
        section = self.sections.get(name)
        if section is None or section["type"] == SHT_NOBITS:
            return b""
        return self.data[section["offset"]:section["offset"] + section["size"]]

    def relocations(self, name):
        """(offset in section `name`, type) pairs; every one is against the load base."""
        return [(offset, info & 0xFF) for offset, info in
                struct.iter_unpack("<II", self.body(".rel" + name))]

    @property
    def end(self):
        return max(s["addr"] + s["size"] for n, s in self.sections.items()
                   if n in (".text", ".rodata", ".data", ".bss"))

    def words(self):
        text = self.body(".text")
        return list(struct.unpack("<%dI" % (len(text) // 4), text))

    def targets(self):
        """{text offset: value relative to the load base} for relocated code."""
        words = self.words()
        out, high = {}, None
        for offset, kind in self.relocations(".text"):
            index = offset // 4
            if kind == R_MIPS_26:
                out[offset] = (words[index] & 0x3FFFFFF) << 2
            elif kind == R_MIPS_HI16:
                high = (offset, (words[index] & 0xFFFF) << 16)
            elif kind == R_MIPS_LO16 and high:
                low = words[index] & 0xFFFF
                value = high[1] + low - (0x10000 if low & 0x8000 else 0)
                out[offset] = out[high[0]] = value
        return out

    def functions(self):
        """Start offsets in .text: offset 0, every call target, every pointer
        into .text, and whatever follows a `jr ra` (with its delay slot and
        padding)."""
        words = self.words()
        size = len(words) * 4
        starts = {0}
        for offset, value in self.targets().items():
            word = words[offset // 4]
            if word >> 26 == 3 and value < size:
                starts.add(value)
            elif word >> 26 == 9 and value < size and value % 4 == 0:  # addiu: a pointer
                starts.add(value)
        for i, word in enumerate(words):
            if word == 0x03E00008:
                j = i + 2
                while j < len(words) and words[j] == 0:
                    j += 1
                # an early return is followed by code its own function branches to
                if j < len(words) and words[j] >> 16 == 0x27BD and words[j] & 0x8000:
                    starts.add(j * 4)
        return sorted(starts)


def disc_dir(given):
    for candidate in [given] if given else ["/disc", ROOT / "disc"]:
        if candidate and (Path(candidate) / ARCHIVE).is_file():
            return Path(candidate)
    sys.exit(f"no {ARCHIVE} under the disc directory; pass --disc")


def entries(disc):
    data = (disc / ARCHIVE).read_bytes()
    count = struct.unpack_from("<I", data, 4)[0]
    for i in range(count):
        offset, size = struct.unpack_from("<II", data, 8 + i * 8)
        yield data[offset:offset + size] if size else b""


def load(disc):
    return {i: Module(e) for i, e in enumerate(entries(disc)) if e[:4] == b"\x7fELF"}


def symbol_names(binary):
    names = {}
    files = ["symbol_addrs.txt"] + ([f"symbol_addrs.{binary}.txt"] if binary else [])
    for file in files:
        path = ROOT / "config" / file
        for line in path.read_text().splitlines() if path.is_file() else []:
            code = line.split("//")[0]
            if "=" in code:
                name, value = code.split("=", 1)
                names[int(value.strip().rstrip(";"), 0)] = name.strip()
    return names


def battle_exports(disc):
    """{slot address: value}: ExportTableInit, run over BATTLE.BIN's own code."""
    names = symbol_names("battle")
    start = next(a for a, n in names.items() if n == "ExportTableInit")
    code = (disc / "BIN/BATTLE.BIN").read_bytes()
    regs, out, pc = {0: 0}, {}, start - BATTLE_BASE
    while True:
        word = struct.unpack_from("<I", code, pc)[0]
        op, rs, rt = word >> 26, (word >> 21) & 31, (word >> 16) & 31
        imm = word & 0xFFFF
        simm = imm - 0x10000 if imm & 0x8000 else imm
        if op == 15:
            regs[rt] = imm << 16
        elif op == 9:
            regs[rt] = (regs.get(rs, 0) + simm) & 0xFFFFFFFF
        elif op == 13:
            regs[rt] = regs.get(rs, 0) | imm
        elif op == 0 and word & 0x3F == 45:  # daddu as a move
            regs[(word >> 11) & 31] = regs.get(rs, 0) + regs.get(rt, 0)
        elif op == 43:
            out[regs.get(rs, 0) + simm] = regs.get(rt, 0)
        pc += 4
        if word == 0x03E00008:  # the delay slot still stores
            word = struct.unpack_from("<I", code, pc)[0]
            if word >> 26 == 43:
                simm = word & 0xFFFF
                out[regs.get((word >> 21) & 31, 0) + simm] = regs.get((word >> 16) & 31, 0)
            return out


def slot_names(disc):
    """{slot address: what it points to} for both kinds of table."""
    out = {}
    battle = symbol_names("battle")
    for slot, value in battle_exports(disc).items():
        out[slot] = battle.get(value, ("D_%08X" if value >= 0x161000 else "func_%08X") % value)
    main = symbol_names("main")
    image = (disc / "SLUS_201.94").read_bytes()
    for base, source, size in MAIN_TABLES:
        for offset in range(0, size, 4):
            at = source - 0x250000 + 0x1000 + offset
            value = struct.unpack_from("<I", image, at)[0]
            if value:
                out.setdefault(base + offset, main.get(value, "main_%08X" % value))
    return out


def slot_uses(module):
    """{text offset: address} of the fixed addresses the code builds with lui
    (below the programs' own), which is how it reaches both tables."""
    relocated = module.targets()
    high, out = {}, {}
    for i, word in enumerate(module.words()):
        op, rs, rt = word >> 26, (word >> 21) & 31, (word >> 16) & 31
        imm = word & 0xFFFF
        if op == 15:
            high[rt] = (i, imm << 16) if i * 4 not in relocated else None
        elif high.get(rs) and op in (9, 13, 35, 43, 33, 37, 32, 36, 40, 41, 49, 57):
            value = high[rs][1] + (imm if op == 13 else imm - 0x10000 if imm & 0x8000 else imm)
            if 0x100000 <= value < 0x110000:
                out[i * 4] = value
            if op in (9, 13, 35) and rt == rs:
                high[rt] = None
    return out


def cmd_list(disc, args):
    print("entry   text rodata    bss  functions  relocations")
    for i, m in load(disc).items():
        size = lambda n: m.sections.get(n, {}).get("size", 0)
        relocations = sum(len(m.relocations(n)) for n in (".text", ".rodata", ".data"))
        print(f"{i:5} {size('.text'):6} {size('.rodata'):6} {size('.bss'):6} "
              f"{len(m.functions()):10} {relocations:12}")


def cmd_info(disc, args):
    m = load(disc)[args.n]
    print(f"entry {args.n}: ELF type {m.type:#x}")
    for name, s in m.sections.items():
        print(f"  {name:12} address {s['addr']:#7x} size {s['size']:#7x}")
    for name in (".text", ".rodata", ".data"):
        counts = collections.Counter(kind for _, kind in m.relocations(name))
        if counts:
            print(f"  relocations of {name}: {dict(sorted(counts.items()))}")


def cmd_dis(disc, args):
    import rabbitizer

    m = load(disc)[args.n]
    names = slot_names(disc)
    targets, uses = m.targets(), slot_uses(m)
    starts = set(m.functions())
    for i, word in enumerate(m.words()):
        offset = i * 4
        if offset in starts:
            print(f"\nsub_{args.base + offset:08X}:")
        note = ""
        if offset in targets:
            note = f"  # base+{targets[offset]:#x}"
        if offset in uses:
            note = f"  # {uses[offset]:#x} {names.get(uses[offset], '')}"
        if word >> 26 == 3 and offset in targets:
            note = f"  # sub_{args.base + targets[offset]:08X}"
        ins = rabbitizer.Instruction(word, vram=args.base + offset,
                                     category=rabbitizer.InstrCategory.R5900)
        print(f"  {args.base + offset:08X}  {word:08X}  {ins.disassemble()}{note}")


def cmd_refs(disc, args):
    names = slot_names(disc)
    wanted = {int(a, 0) for a in args.address}
    for a in sorted(wanted):
        print(f"{a:#x} {names.get(a, '?')}")
    for i, m in load(disc).items():
        found = collections.Counter(v for v in slot_uses(m).values() if v in wanted)
        if found:
            print(f"  entry {i:3}: " + ", ".join(f"{a:#x} x{n}" for a, n in sorted(found.items())))


def cmd_stats(disc, args):
    modules = load(disc)
    seen, total, unique, count = {}, 0, 0, 0
    for m in modules.values():
        words = m.words()
        relocated = dict(m.relocations(".text"))
        for offset, kind in relocated.items():
            words[offset // 4] &= 0xFC000000 if kind == R_MIPS_26 else 0xFFFF0000
        starts = m.functions() + [len(words) * 4]
        for a, b in zip(starts, starts[1:]):
            body = words[a // 4:b // 4]
            while body and body[-1] == 0:
                body.pop()
            key = hashlib.sha1(struct.pack("<%dI" % len(body), *body)).digest()
            count += 1
            total += len(body) * 4
            if key not in seen:
                seen[key] = True
                unique += len(body) * 4
    print(f"modules {len(modules)}, functions {count}, code {total} bytes")
    print(f"different functions {len(seen)}, {unique} bytes (relocated fields ignored)")


def cmd_exports(disc, args):
    names = slot_names(disc)
    for slot in sorted(battle_exports(disc)):
        print(f"{slot:#x} {names.get(slot, '?')}")


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--disc", help="extracted disc")
    sub = parser.add_subparsers(dest="command", required=True)
    sub.add_parser("list")
    sub.add_parser("info").add_argument("n", type=int)
    dis = sub.add_parser("dis")
    dis.add_argument("n", type=int)
    dis.add_argument("--base", type=lambda s: int(s, 0), default=0)
    sub.add_parser("refs").add_argument("address", nargs="+")
    sub.add_parser("stats")
    sub.add_parser("exports")
    args = parser.parse_args()
    globals()["cmd_" + args.command](disc_dir(args.disc), args)


if __name__ == "__main__":
    main()
