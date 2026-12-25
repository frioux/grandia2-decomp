#!/usr/bin/env python3
"""Reuse matched C for the copies and near-copies of a function.

    twins.py <binary>...

The overlays share a lot of code. For every function of <binary> still in
assembly, this looks in all seven programs for a matched function with the same
instructions apart from addresses, rewrites its C with this program's
addresses (read off the two copies) and scores it.

A near-copy has the same instructions apart from constants and offsets as well.
The donor's C is rewritten the same way, then each number in it that stands for
a differing immediate (itself, scaled by an element size, a float, or the size
of a struct's padding) is replaced, one edit at a time, keeping what scores
closest, until it matches or nothing helps.

Matches are written to build/twins/<binary>/; put them into the tree with
add_wins.py <binary> --dir build/twins/<binary>.
"""

import re
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import core  # noqa: E402
import remote  # noqa: E402
import source as csource  # noqa: E402
from binaries import BY_NAME  # noqa: E402
from decomp import in_c  # noqa: E402

OUT = core.ROOT / "build/twins"


def sext(value):
    return value - 0x10000 if value & 0x8000 else value


def analyse(words):
    """(shape, references): the words with addresses blanked, and the addresses
    blanked, in order."""
    upper = {}          # register -> what a lui left in it
    shape, refs = [], []
    for word in words:
        op, rs, rt = word >> 26, (word >> 21) & 31, (word >> 16) & 31
        if op in (2, 3):
            refs.append((word & 0x3FFFFFF) << 2)
            word = op << 26
        elif op == 0x0F:
            upper[rt] = (word & 0xFFFF) << 16
            # float and other constants are not addresses
            if (word & 0xFFFF) < 0x100:
                word &= 0xFFFF0000
        elif rs in upper and op >= 8 and op not in (0x11, 0x1C):
            refs.append((upper[rs] + sext(word & 0xFFFF)) & 0xFFFFFFFF)
            word &= 0xFFFF0000
            if op < 0x28 or op in (0x31, 0x37):     # loads and immediates replace rt
                upper.pop(rt, None)
        elif rs == 28 and op >= 8:
            refs.append(word & 0xFFFF)
            word &= 0xFFFF0000
        elif op == 0 and word & 0x3F in (0x21, 0x2D):
            rd = (word >> 11) & 31
            if rs in upper or rt in upper:
                upper[rd] = upper.get(rs, upper.get(rt))
        elif op in (9, 0x23):
            upper.pop(rt, None)
        shape.append(word)
    return tuple(shape[:core.trim(shape)]), refs


# ops whose low 16 bits are not a constant: branches and the coprocessors'
KEPT = (0, 1, 2, 3, 4, 5, 6, 7, 0x10, 0x11, 0x12, 0x14, 0x15, 0x16, 0x17, 0x1C)


def loose(words):
    """The words with every constant, offset and call target blanked."""
    out = [w & 0xFC000000 if w >> 26 in (2, 3) else w if w >> 26 in KEPT else w & 0xFFFF0000 for w in words]
    return tuple(out[:core.trim(out)])


def constants(theirs, ours):
    """[(donor's, ours)] for the immediates that differ, integers and floats."""
    found = set()
    for i, (x, y) in enumerate(zip(theirs, ours)):
        op = x >> 26
        if x == y or op in KEPT:
            continue
        a, b = x & 0xFFFF, y & 0xFFFF
        if op == 0x0F:      # lui: a float, or the upper half of a constant
            for low_a, low_b in [(0, 0), (lower(theirs, i), lower(ours, i))]:
                p, q = (a << 16) + low_a & 0xFFFFFFFF, (b << 16) + low_b & 0xFFFFFFFF
                found.add((p, q))
                found.add((as_float(p), as_float(q)))
        else:
            found.add((sext(a), sext(b)))
            found.add((a, b))
    return sorted(found, key=repr)


def lower(words, i):
    """The half an ori or addiu adds to the lui at i."""
    register = (words[i] >> 16) & 31
    for w in words[i + 1:i + 5]:
        if w >> 26 in (9, 13) and (w >> 21) & 31 == register:
            return w & 0xFFFF if w >> 26 == 13 else sext(w & 0xFFFF)
    return 0


def as_float(bits):
    return struct.unpack("<f", struct.pack("<I", bits & 0xFFFFFFFF))[0]


NUMBER = re.compile(r"(?<![\w.])(?:0x[0-9A-Fa-f]+|\d+\.\d*(?:e-?\d+)?f?|\d+)(?![\w.])")


def edits(text, pairs):
    """Sources with one number (or every copy of one) replaced."""
    start = text.index('#include')
    found = {}
    numbers = [m for m in NUMBER.finditer(text, start) if not text[:m.start()].endswith("#include \"")]
    for m in numbers:
        token = m.group(0)
        floating = "." in token
        value = float(token.rstrip("f")) if floating else int(token, 0)
        new = []
        for a, b in pairs:
            if floating:
                if isinstance(a, float) and abs(a - value) <= 1e-6 * abs(value):
                    new.append(f"{b!r}" + ("f" if token.endswith("f") else ""))
                continue
            if isinstance(a, float):
                if a == value and b == b and b == int(b):
                    new.append(str(int(b)))
                continue
            if a == value:
                new.append(f"{b:#x}" if b >= 10 else str(b))
            for scale in (2, 4, 8, 16):
                if value * scale == a and b % scale == 0:
                    new.append(str(b // scale))
            # the padding in front of a member, or an array's length
            if text[:m.start()].rstrip().endswith("[") and value + b - a > 0:
                new.append(f"{value + b - a:#x}")
                for scale in (2, 4):
                    if (b - a) % scale == 0 and value + (b - a) // scale > 0:
                        new.append(f"{value + (b - a) // scale:#x}")
        for n in dict.fromkeys(new):
            if n != token:
                found[text[:m.start()] + n + text[m.end():]] = None
                same = [x for x in numbers if x.group(0) == token]
                if len(same) > 1:
                    whole = text
                    for x in reversed(same):
                        whole = whole[:x.start()] + n + whole[x.end():]
                    found[whole] = None
    return list(found)


def climb(engine, func, text, pairs, rounds=10, width=200):
    """The matching C, or None: hill climbing over edits()."""
    score = engine.evaluate(text, [func])[func].score
    for _ in range(rounds):
        if score == 0 or score >= core.FAILED:
            break
        best, seen = None, edits(text, pairs)[:width]
        for i, result in engine.stream((i, t, [func], None) for i, t in enumerate(seen)):
            if result.score < score:
                score, best = result.score, seen[i]
        if best is None:
            break
        text = best
    return text if score == 0 else None


DEFINITION = re.compile(r"^(?!extern|typedef|static|inline|__inline__)[A-Za-z][\w \t\*]*?\b(\w+)\([^;{]*\)\s*\{.*?^\}\n", re.M | re.S)


def only(text, name):
    """The file without its other functions."""
    return DEFINITION.sub(lambda m: m.group(0) if m.group(1) == name else "", text)


def translate(text, addresses, donor, name, new_name):
    """The donor's C with each symbol moved to the address it has here."""
    def move(match):
        symbol = match.group(0)
        if symbol == name:
            return new_name
        prefix = re.fullmatch(r"(func|D|STR)_([0-9A-F]{8})", symbol)
        address = int(prefix.group(2), 16) if prefix else donor.names.get(symbol)
        if address not in addresses:
            return symbol
        return f"{prefix.group(1) if prefix else 'D'}_{addresses[address]:08X}"

    words = sorted({name, *donor.names}, key=len, reverse=True)
    pattern = r"\b(?:(?:func|D|STR)_[0-9A-F]{8}|" + "|".join(map(re.escape, words)) + r")\b"
    return re.sub(pattern, move, text)


def source_text(path):
    """A C file's text; one that includes src/lib/ is preprocessed, so that the
    functions it gets from there can be donors too."""
    text = path.read_text()
    if '#include "../lib/' not in text:
        return text
    out = subprocess.run(["cpp", "-P", "-nostdinc", "-undef", "-I", str(core.ROOT / "include"), "-iquote",
                          str(path.parent), "-"], input=text, check=True, capture_output=True, text=True).stdout
    return csource.clean(out)


def main():
    if len(sys.argv) < 2 or any(a not in BY_NAME for a in sys.argv[1:]):
        sys.exit(__doc__)
    if not core.can_compile():
        remote.forward("tools/fast/twins.py", sys.argv[1:],
                       sources=[*core.ROOT.glob("src/*/*.c"), *core.ROOT.glob("src/lib/*.[ch]")],
                       fetch=[f"build/twins/{b}" for b in sys.argv[1:]])
    binaries = {name: core.Binary(name) for name in BY_NAME}
    donors = {}             # shape -> [(binary, function, file, references)]
    near = {}               # loose shape -> the same
    matched = {}            # binary -> names in C
    for name, binary in binaries.items():
        matched[name] = set()
        for path in sorted((core.ROOT / f"src/{name}").glob("*.c")):
            text = source_text(path)
            for func in core.definitions(text):
                matched[name].add(func)
                if func in binary.targets:
                    words = binary.target(func)[1]
                    shape, refs = analyse(words)
                    donor = (name, func, text, refs)
                    donors.setdefault(shape, []).append(donor)
                    near.setdefault(loose(words), []).append(donor)
        # what the config gives to C files under other names (libgcc) is done
        covered = in_c(name)
        matched[name] |= {f for f, (address, _) in binary.targets.items() if covered(address)}

    for name in sys.argv[1:]:
        binary = binaries[name]
        jobs, climbs = [], {}

        def translated(donor, func, refs):
            donor_name, donor_func, source, theirs = donor
            # the modules are built without optimisation, the rest with it
            marker = "#pragma O2\n" if name == "modules" and donor_name != name else ""
            return marker + translate(only(source, donor_func), dict(zip(theirs, refs)), binaries[donor_name],
                             donor_func, func)

        for func in sorted(set(binary.targets) - matched[name]):
            address, words = binary.target(func)
            shape, refs = analyse(words)
            if len(shape) < 2:
                continue
            exact = donors.get(shape, [])[:4]
            for donor in exact:
                jobs.append((func, f"{donor[0]} {donor[1]}", translated(donor, func, refs)))
            others = [d for d in near.get(loose(words), []) if d not in exact]
            # one donor per file of origin and constants, a few in all
            found = {}
            for donor in exact[:1] + others:
                theirs = binaries[donor[0]].target(donor[1])[1]
                pairs = constants(theirs, words)
                if pairs:
                    found.setdefault(repr(pairs), (donor, pairs))
            climbs[func] = list(found.values())[:4]
        won = {}
        if jobs:
            found = core.batch(binary, [(text, [func], None) for func, _, text in jobs])
            for (func, origin, text), result in zip(jobs, found):
                if result[func].score == 0:
                    won.setdefault(func, (origin, text))
        with core.Engine(binary) as engine:
            for func, tries in sorted(climbs.items()):
                if func in won:
                    continue
                refs = analyse(binary.target(func)[1])[1]
                for donor, pairs in tries:
                    if text := climb(engine, func, translated(donor, func, refs), pairs):
                        won[func] = (f"{donor[0]} {donor[1]} with other constants", text)
                        break
        directory = OUT / name
        directory.mkdir(parents=True, exist_ok=True)
        for old in directory.glob("*.c"):
            old.unlink()
        for func, (origin, text) in won.items():
            (directory / f"{func}.c").write_text(text)
            print(f"  {name} {func} <- {origin}")
        print(f"{name}: {len(won)} matches from {len({f for f, _, _ in jobs} | set(climbs))} candidates, "
              f"{sum('constants' in o for o, _ in won.values())} by near-copies")


if __name__ == "__main__":
    main()
