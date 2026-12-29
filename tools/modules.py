#!/usr/bin/env python3
"""The battle modules (docs/battle-modules.md) as part of the matching build.

    modules.py split      build/modules/ and asm/modules/ from the disc's BTL/BIN.AFS
    modules.py check      every src/modules/*.c against every copy of its function
    modules.py stats      functions and bytes matched

The 160 modules are relocatable and linked at 0. `split` places module n at its
own base (a multiple of 0x10000, so that only the upper halves of addresses
change) and writes them as one flat image, build/modules/modules.rom, which the
tools treat as an eighth program, `modules`. Functions that are equal apart
from relocated fields, and refer to things in the same pattern, are one group:
it is disassembled once, written in C once (src/modules/<address>.c, named after
the first copy, the address being the module's base plus its offset) and
checked against every copy.

`check` compiles nothing: make builds the objects, this relocates each to the
address of every copy and compares the words, and requires the object to have
its relocations exactly where the module's table has them. So a module rebuilt
from them and linked at 0 is the disc's. Run in the build container.
"""

import bisect
import functools
import json
import re
import struct
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(Path(__file__).resolve().parent))
import btl_modules  # noqa: E402
from binaries import BY_NAME  # noqa: E402
from match import ALIASES, Object, resolver, symbol_table  # noqa: E402

OUT = ROOT / "build/modules"
ROM = OUT / "modules.rom"
INDEX = OUT / "index.json"
SKEWS = OUT / "skew.txt"
SYMBOLS = ROOT / "config/symbol_addrs.modules.txt"
ASM = ROOT / "asm/modules"
SRC = ROOT / "src/modules"
BASE = BY_NAME["modules"].vram
SEGMENT_OFFSET = 0x90
R_32, R_26, R_HI16, R_LO16 = 2, 4, 5, 6
RELOC_NAMES = {"R_MIPS_32": R_32, "R_MIPS_26": R_26, "R_MIPS_HI16": R_HI16, "R_MIPS_LO16": R_LO16}
BRANCHES = (1, 4, 5, 6, 7, 20, 21, 22, 23)


def sext(value):
    return value - 0x10000 if value & 0x8000 else value


class Image:
    """One module, placed at `base`."""

    def __init__(self, number, data, base):
        self.number, self.base = number, base
        m = btl_modules.Module(data)
        size = max(s["addr"] + s["size"] for n, s in m.sections.items() if n in (".text", ".rodata", ".data"))
        self.words = list(struct.unpack_from(f"<{size // 4}I", data, SEGMENT_OFFSET))
        self.original = list(self.words)
        self.text = m.sections[".text"]["size"] // 4
        self.relocs = {}        # word index -> (type, target offset in the module)
        for section in (".text", ".rodata", ".data"):
            found = m.relocations(section)
            high = None
            for k, (offset, kind) in enumerate(found):
                i = offset // 4
                word = self.original[i]
                if kind == R_32:
                    value = word
                elif kind == R_26:
                    value = (word & 0x3FFFFFF) << 2
                elif kind == R_HI16:
                    low = next(o for o, t in found[k + 1:] if t == R_LO16)
                    high = (word & 0xFFFF) << 16
                    value = high + sext(self.original[low // 4] & 0xFFFF)
                elif kind == R_LO16:
                    value = high + sext(word & 0xFFFF)
                else:
                    raise ValueError(f"module {number}: relocation type {kind}")
                value &= 0xFFFFFFFF
                self.relocs[i] = (kind, value)
                placed = (value + base) & 0xFFFFFFFF
                if kind == R_32:
                    self.words[i] = placed
                elif kind == R_26:
                    self.words[i] = word & 0xFC000000 | (placed >> 2) & 0x3FFFFFF
                elif kind == R_HI16:
                    self.words[i] = word & 0xFFFF0000 | ((placed + 0x8000) >> 16) & 0xFFFF
                else:
                    self.words[i] = word & 0xFFFF0000 | placed & 0xFFFF


def load():
    """The modules in order, each at its base."""
    disc = btl_modules.disc_dir(None)
    base, found = BASE, []
    for number, data in enumerate(btl_modules.entries(disc)):
        if data[:4] != b"\x7fELF":
            continue
        image = Image(number, data, base)
        found.append(image)
        base += (4 * len(image.words) + 0xFFFF) & ~0xFFFF
    return found


# --- finding the functions ---------------------------------------------------

def branch_target(i, word):
    """The word a conditional branch at i goes to, or None."""
    op = word >> 26
    if op in BRANCHES or op in (0x10, 0x11, 0x12) and (word >> 21) & 31 == 8:
        return i + 1 + sext(word & 0xFFFF)
    return None


def jump_tables(m):
    """{table's offset: [text offsets]}: runs of pointers into .text that the
    code indexes and jumps through."""
    pointers = {i * 4: v for i, (k, v) in m.relocs.items() if k == R_32 and i >= m.text and v < 4 * m.text}
    used = sorted({v for i, (k, v) in m.relocs.items() if k == R_LO16 and i < m.text and v >= 4 * m.text})
    tables = {}
    for start in used:
        if start not in pointers:
            continue
        end = bisect.bisect_right(used, start)
        stop = used[end] if end < len(used) else 4 * len(m.words)
        entries, at = [], start
        while at < stop and at in pointers:
            entries.append(pointers[at])
            at += 4
        tables[start] = entries
    return tables


def functions(m):
    """[(offset, size)] in bytes of the module's functions, and its jump tables
    as {function offset: [table offsets]}."""
    words = m.original[:m.text]
    tables = jump_tables(m)
    starts = {0}
    indexed = {}            # word index of a jr through a register -> nothing yet
    for i, (kind, value) in m.relocs.items():
        if value >= 4 * m.text or value % 4:
            continue
        if i < m.text and (kind == R_26 and words[i] >> 26 == 3 or kind == R_LO16):
            starts.add(value)
        elif i >= m.text and not any(t <= 4 * i < t + 4 * len(e) for t, e in tables.items()):
            starts.add(value)
    reached = {}            # word index of the instruction that refers to a table -> entries
    for i, (kind, value) in m.relocs.items():
        if kind == R_LO16 and i < m.text and value in tables:
            reached[i] = tables[value]
    calls = {v for i, (k, v) in m.relocs.items() if k == R_26 and i < m.text and words[i] >> 26 == 3}
    furthest = 0
    i = 0
    found = sorted(starts)
    extra = set()
    while i < len(words):
        if i * 4 in starts:
            furthest = i
        word = words[i]
        target = branch_target(i, word)
        if target is not None:
            furthest = max(furthest, target)
        if i in reached:
            furthest = max(furthest, max(x // 4 for x in reached[i]))
        ends = word == 0x03E00008
        if word >> 26 == 2 and i in m.relocs:
            goal = m.relocs[i][1]
            if goal in calls:
                ends = True
            elif goal < 4 * m.text:
                furthest = max(furthest, goal // 4)
        # an unconditional branch back with nothing beyond it ends a loop forever
        if word >> 16 == 0x1000 and target is not None and target <= i:
            ends = True
        if ends and furthest <= i + 1:
            j = i + 2
            while j < len(words) and words[j] == 0:
                j += 1
            if j < len(words):
                extra.add(j * 4)
                furthest = j
            i = j
            continue
        i += 1
    found = sorted(starts | extra)
    result, of_function = [], {}
    for a, b in zip(found, found[1:] + [4 * m.text]):
        end = b // 4
        while end > a // 4 and words[end - 1] == 0:
            end -= 1
        # a delay slot may be a nop
        if end > a // 4 and words[end - 1] == 0x03E00008:
            end += 1
        if end - a // 4 < 1:
            continue
        result.append((a, 4 * end - a))
        mine = [m.relocs[i][1] for i in range(a // 4, end) if i in reached]
        if mine:
            of_function[a] = mine
    return result, of_function, tables


def group_key(m, offset, size, mine, tables):
    """What copies of a function have in common."""
    words = m.original[offset // 4:(offset + size) // 4]
    classes, pattern = {}, []
    for k in range(len(words)):
        entry = m.relocs.get(offset // 4 + k)
        if entry is None:
            continue
        kind, value = entry
        words[k] &= 0xFC000000 if kind == R_26 else 0xFFFF0000
        if offset <= value < offset + size:
            what = ("in", value - offset)
        else:
            where = "text" if value < 4 * m.text else "table" if value in tables else "data"
            what = (where, classes.setdefault(value, len(classes)))
        pattern.append((k, kind, what))
    entries = tuple(tuple(x - offset for x in tables[t]) for t in mine)
    return tuple(words), tuple(pattern), entries


def analyse():
    """(modules, {canonical address: group}). A group: size, instances as
    (module, offset, targets of its relocations in order), its jump tables."""
    modules = load()
    groups, keys = {}, {}
    for m in modules:
        found, of_function, tables = functions(m)
        for offset, size in found:
            mine = of_function.get(offset, [])
            key = group_key(m, offset, size, mine, tables)
            canonical = keys.setdefault(key, m.base + offset)
            group = groups.setdefault(canonical, {"size": size, "instances": [], "module": m.number,
                                                  "tables": [m.base + t for t in mine],
                                                # the doubles it loads (`ld`)
                                                "doubles": [m.base + m.relocs[i][1]
                                                            for i in range(offset // 4, (offset + size) // 4)
                                                            if i in m.relocs and m.words[i] >> 26 == 0x37]})
            refs = [m.base + m.relocs[i][1] for i in range(offset // 4, (offset + size) // 4) if i in m.relocs]
            group["instances"].append([m.number, offset, refs])
    return modules, groups


# --- the compiler's own routines ---------------------------------------------

def find_libgcc(modules, groups):
    """{module: {name the compiler calls it by: address}} for the double
    routines that each module carries a copy of: found by their likeness to
    BATTLE.BIN's, which have names."""
    names = symbol_table("battle")
    wanted = {alias: names[name] for alias, name in ALIASES.items() if name in names}
    battle = (ROOT / "disc" / BY_NAME["battle"].path).read_bytes()
    base = BY_NAME["battle"].vram
    shapes = {}
    for alias, address in wanted.items():
        shapes[alias] = shape_of(battle, address - base)
    by_number = {m.number: m for m in modules}
    found = {}
    for address, group in groups.items():
        m = by_number[group["module"]]
        mine = shape_of(struct.pack(f"<{len(m.words)}I", *m.words), address - m.base, group["size"])
        for alias, theirs in shapes.items():
            if len(theirs) >= len(mine) and theirs[:len(mine)] == mine and len(theirs) - len(mine) < 3:
                for number, offset, _ in group["instances"]:
                    found.setdefault(str(number), {})[alias] = by_number[number].base + offset
    return found


def shape_of(image, at, size=None):
    """A function's instructions without addresses and call targets; up to its
    `jr ra` when no size is given."""
    out = []
    while size is None or 4 * len(out) < size:
        word, = struct.unpack_from("<I", image, at + 4 * len(out))
        op = word >> 26
        out.append(word & 0xFC000000 if op in (2, 3) else word & 0xFFFF0000
                   if op in (0x0F, 0x23, 0x2B, 0x37, 0x3F, 9, 0x19) and (word >> 21) & 31 != 29 else word)
        if size is None and word == 0x03E00008:
            word, = struct.unpack_from("<I", image, at + 4 * len(out))
            out.append(word)
            break
        if len(out) > 4000:
            break
    while out and not out[-1]:
        out.pop()
    return out


@functools.lru_cache(maxsize=None)
def names():
    """{stem: name} of the module functions that have been given names."""
    text = SYMBOLS.read_text() if SYMBOLS.exists() else ""
    return {f"{int(a, 16):08X}": n for n, a in re.findall(r"^(\w+) = 0x([0-9A-Fa-f]+);", text, re.M)}


def name_of(stem):
    """What the function of src/modules/<stem>.c is called."""
    return names().get(stem, f"func_{stem}")


def stem_of(name):
    """The stem of the file that defines `name`; None for no module function."""
    if m := re.fullmatch(r"func_([0-9A-F]{8})", name):
        return m[1]
    return next((s for s, n in names().items() if n == name), None)


def libgcc_names():
    """{function: {jal's operand: routine}} for the functions of the modules."""
    found = index()
    out = {}
    for name, group in found["functions"].items():
        table = found["libgcc"].get(str(group["module"]), {})
        out[name_of(name)] = {name_of(f"{a:08X}"): alias for alias, a in table.items()}
    return out


# --- disassembly -------------------------------------------------------------

def disassemble(m, groups, mine):
    """The asm of the canonical functions of one module."""
    import rabbitizer
    out = []
    for address, group in mine:
        offset, size = address - m.base, group["size"]
        labels = set()
        words = m.words[offset // 4:(offset + size) // 4]
        for k, word in enumerate(words):
            target = branch_target(k, word)
            if target is not None:
                labels.add(address + 4 * target)
            entry = m.relocs.get(offset // 4 + k)
            if entry and entry[0] == R_26 and word >> 26 == 2 and offset <= entry[1] < offset + size:
                labels.add(m.base + entry[1])
        for t in group["tables"]:
            entry = []
            at = t - m.base
            while at // 4 in m.relocs and m.relocs[at // 4][0] == R_32 \
                    and offset <= m.relocs[at // 4][1] < offset + size:
                entry.append(m.base + m.relocs[at // 4][1])
                at += 4
            labels.update(entry)
            group.setdefault("entries", []).append(entry)
        out.append(f"glabel {name_of(f'{address:08X}')}")
        for k, word in enumerate(words):
            here = address + 4 * k
            if here in labels:
                out.append(f"  .L{here:08X}:")
            instruction = rabbitizer.Instruction(word, vram=here, category=rabbitizer.InstrCategory.R5900)
            immediate = None
            entry = m.relocs.get(offset // 4 + k)
            target = branch_target(k, word)
            if target is not None:
                immediate = f".L{address + 4 * target:08X}"
            elif entry:
                kind, value = entry
                value += m.base
                symbol = f"jtbl_{value:08X}" if value in group["tables"] else \
                    name_of(f"{value:08X}") if value - m.base < 4 * m.text else f"D_{value:08X}"
                if kind == R_26:
                    immediate = f".L{value:08X}" if value in labels else name_of(f"{value:08X}")
                else:
                    immediate = f"%hi({symbol})" if kind == R_HI16 else f"%lo({symbol})"
            text = instruction.disassemble(immOverride=immediate) if immediate else instruction.disassemble()
            if text.startswith("cvt.w.s"):
                text = "trunc.w.s" + text[7:]
            out.append(f"/* {4 * (offset // 4 + k):X} {here:08X} {word:08X} */  {text}")
        out.append(f"endlabel {name_of(f'{address:08X}')}\n")
    return "\n".join(out) + "\n"


def split():
    modules, groups = analyse()
    OUT.mkdir(parents=True, exist_ok=True)
    rom = bytearray()
    for m in modules:
        rom += bytes(m.base - BASE - len(rom))
        rom += struct.pack(f"<{len(m.words)}I", *m.words)
    ROM.write_bytes(rom)
    (ASM / "data").mkdir(parents=True, exist_ok=True)
    tables = []
    for m in modules:
        mine = [(a, g) for a, g in sorted(groups.items()) if g["module"] == m.number]
        if not mine:
            continue
        (ASM / f"m{m.number:03}.s").write_text(disassemble(m, groups, mine))
        for _, g in mine:
            for at, entries in zip(g["tables"], g.get("entries", [])):
                body = "".join(f"    .word .L{x:08X}\n" for x in entries)
                tables.append(f"dlabel jtbl_{at:08X}\n{body}enddlabel jtbl_{at:08X}\n\n")
    (ASM / "data/jtbl.rodata.s").write_text("".join(tables))
    index = {"libgcc": find_libgcc(modules, groups),
             "modules": {m.number: [m.base, 4 * len(m.words)] for m in modules},
             "functions": {f"{a:08X}": {k: g[k] for k in ("size", "instances", "tables", "doubles", "module")}
                           for a, g in sorted(groups.items())}}
    INDEX.write_text(json.dumps(index))
    # for g2cc: where, modulo 16, each function's jump tables are
    SKEWS.write_text("".join(f"{a} {skew_of(f)}\n" for a, f in index["functions"].items() if f["tables"]))
    total = sum(g["size"] for g in groups.values())
    copies = sum(g["size"] * len(g["instances"]) for g in groups.values())
    print(f"modules: {len(modules)} modules, {len(groups)} different functions ({total} bytes), "
          f"{sum(len(g['instances']) for g in groups.values())} with copies ({copies} bytes)")


# --- checking ----------------------------------------------------------------

@functools.lru_cache(maxsize=None)
def index():
    return json.loads(INDEX.read_text())


def aliases(found=None):
    """{address of a copy: address of the group's first}."""
    found = found or index()
    return {found["modules"][str(m)][0] + o: int(a, 16)
            for a, g in found["functions"].items() for m, o, _ in g["instances"]}


def skew_of(group):
    """Where, modulo 16, the function's .rodata starts: its constants come
    ahead of its jump tables, padded to 16."""
    first = min(group["tables"])
    constants = [r for r in group.get("doubles", []) if first - 0x100 <= r < first]
    return min(constants, default=first) % 16


def skew(stem):
    if not INDEX.exists():
        return 0
    group = index()["functions"].get(stem, {})
    return skew_of(group) if group.get("tables") else 0


class Disc:
    """The index and the flat image."""

    def __init__(self):
        self.index = index()
        self.rom = ROM.read_bytes()
        self.names = symbol_table("modules")

    def words(self, address, size):
        return list(struct.unpack_from(f"<{size // 4}I", self.rom, address - BASE))


def verify(disc, obj, name):
    """None if the object's function is the disc's in every copy, else why not."""
    stem = stem_of(name)
    group = disc.index["functions"].get(stem)
    if group is None:
        return "not the name of a function of the modules"
    o = Object(obj)
    address, size = int(stem, 16), group["size"]
    if o.own_data() or name not in o.functions:
        return "data of its own, or no such function"
    at, ours_size = o.functions[name]
    if set(o.functions) != {name}:
        return "other functions in the file"
    theirs = disc.words(address, size)
    rodata_at = None
    if o.rodata:
        rodata_at, disagree = o.rodata_base({at + 4 * i: w for i, w in enumerate(theirs)})
        if rodata_at is None or disagree:
            return ".rodata has no place"
    # the compiler's routines are each module's own copy
    local = dict(disc.index["libgcc"].get(str(group["module"]), {}))
    value_of = resolver(local, disc.names)
    words, unknown = o.relocate(lambda _: address - at, rodata_at,
                                lambda symbol: local.get(symbol, value_of(symbol)))
    ours = words[at // 4:(at + ours_size) // 4]
    ours, rest = ours[:size // 4], ours[size // 4:]
    if unknown or any(rest) or ours != theirs:
        return "the code differs"
    # relocated where the module's table says, and nowhere else
    # (fixed addresses, below the modules, are the same wherever one is loaded:
    # a linker leaves no relocation for them)
    relocated = {(offset - at, RELOC_NAMES.get(kind, 0)): symbol
                 for offset, kind, symbol in o.relocs[".text"] if at <= offset < at + size
                 and not ((value_of(symbol) or BASE) < BASE and symbol not in local)}
    m, first, refs = group["instances"][0]
    base = disc.index["modules"][str(m)][0]
    positions = [k for k in range(0, size, 4) if (k, R_26) in relocated or (k, R_HI16) in relocated
                 or (k, R_LO16) in relocated]
    if len(positions) != len(refs) or len(positions) != len(relocated):
        return "relocations differ from the module's table"
    rodata = o.relocated_rodata(lambda _: address - at) if o.rodata else b""
    # every copy: the same words with its own targets where this one's are
    for number, offset, theirs_refs in group["instances"]:
        base = disc.index["modules"][str(number)][0]
        here = base + offset
        mapping = dict(zip(refs, theirs_refs))
        patched = list(ours)
        for k, was, now in zip(positions, refs, theirs_refs):
            word = patched[k // 4]
            target = mapping[was]
            if (k, R_26) in relocated:
                patched[k // 4] = word & 0xFC000000 | (target >> 2) & 0x3FFFFFF
            elif (k, R_HI16) in relocated:
                patched[k // 4] = word & 0xFFFF0000 | ((target + 0x8000) >> 16) & 0xFFFF
            else:
                patched[k // 4] = word & 0xFFFF0000 | target & 0xFFFF
        if patched != disc.words(here, size):
            return f"differs in module {number}"
        if rodata:
            # this copy's table: what its code refers to where ours refers to .rodata
            where = next(mapping[w] for k, w in zip(positions, refs) if relocated.get((k, R_LO16)) == ".rodata")
            where -= refs_offset(o, relocated, positions, refs, rodata_at)
            moved = bytearray(rodata)
            for i, kind, symbol in o.relocs[".rodata"]:
                value = struct.unpack_from("<I", moved, i)[0] - address + here
                struct.pack_into("<I", moved, i, value & 0xFFFFFFFF)
            end = len(moved.rstrip(b"\0")) + 3 & ~3
            if disc.rom[where - BASE:where - BASE + end] != bytes(moved[:end]):
                return f"jump table differs in module {number}"
    return None


def refs_offset(o, relocated, positions, refs, rodata_at):
    """How far into our .rodata the first reference to it points."""
    first = next(w for k, w in zip(positions, refs) if relocated.get((k, R_LO16)) == ".rodata")
    return first - rodata_at


def matched_sources():
    return sorted(SRC.glob("*.c")) if SRC.exists() else []


def check():
    sources = matched_sources()
    disc = Disc()
    with ThreadPoolExecutor(8) as pool:
        results = list(pool.map(
            lambda s: (s, verify(disc, ROOT / f"build/src/modules/{s.stem}.o", name_of(s.stem))), sources))
    failed = [(s, why) for s, why in results if why]
    for s, why in failed:
        print(f"FAILED   {s.relative_to(ROOT)}: {why}")
    if failed:
        sys.exit(1)
    copies = sum(len(disc.index["functions"][s.stem]["instances"]) for s in sources)
    print(f"OK       BTL modules ({len(sources)} functions in C, {copies} copies)")


def stats():
    """Counts of the different functions, and of every copy."""
    matched = {s.stem for s in matched_sources()}
    found = {k: 0 for k in ("functions", "matched_functions", "code", "matched_code",
                            "all_functions", "all_matched_functions", "all_code", "all_matched_code")}
    for name, group in index()["functions"].items():
        for prefix, times in (("", 1), ("all_", len(group["instances"]))):
            found[prefix + "functions"] += times
            found[prefix + "code"] += times * group["size"]
            if name in matched:
                found[prefix + "matched_functions"] += times
                found[prefix + "matched_code"] += times * group["size"]
    return found


def main():
    if sys.argv[1:] == ["split"]:
        split()
    elif sys.argv[1:] == ["check"]:
        check()
    elif sys.argv[1:] == ["stats"]:
        print(json.dumps(stats(), indent=1))
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()
