#!/usr/bin/env python3
"""Reuse matched C for the copies of a function in the other programs.

    twins.py <binary>...

The overlays share a lot of code. For every function of <binary> still in
assembly, this looks in all seven programs for a matched function with the same
instructions apart from addresses, rewrites its C with this program's
addresses (read off the two copies) and scores it. Matches are written to
build/twins/<binary>/; put them into the tree with
add_wins.py <binary> --dir build/twins/<binary>.
"""

import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import core  # noqa: E402
import remote  # noqa: E402
from binaries import BY_NAME  # noqa: E402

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


DEFINITION = re.compile(r"^(?!extern|typedef)[A-Za-z][\w \t\*]*?\b(\w+)\([^;{]*\)\s*\{.*?^\}\n", re.M | re.S)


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


def main():
    if len(sys.argv) < 2 or any(a not in BY_NAME for a in sys.argv[1:]):
        sys.exit(__doc__)
    if not core.can_compile():
        remote.forward("tools/fast/twins.py", sys.argv[1:], sources=list(core.ROOT.glob("src/*/*.c")),
                       fetch=[f"build/twins/{b}" for b in sys.argv[1:]])
    binaries = {name: core.Binary(name) for name in BY_NAME}
    donors = {}             # shape -> [(binary, function, file, references)]
    matched = {}            # binary -> names in C
    for name, binary in binaries.items():
        matched[name] = set()
        for path in sorted((core.ROOT / f"src/{name}").glob("*.c")):
            for func in core.definitions(path.read_text()):
                matched[name].add(func)
                if func in binary.targets:
                    shape, refs = analyse(binary.target(func)[1])
                    donors.setdefault(shape, []).append((name, func, path, refs))

    for name in sys.argv[1:]:
        binary = binaries[name]
        jobs = []
        for func in sorted(set(binary.targets) - matched[name]):
            address, words = binary.target(func)
            shape, refs = analyse(words)
            if len(shape) < 2:
                continue
            for donor_name, donor_func, path, theirs in donors.get(shape, [])[:4]:
                addresses = dict(zip(theirs, refs))
                text = translate(only(path.read_text(), donor_func), addresses, binaries[donor_name],
                                 donor_func, func)
                jobs.append((func, f"{donor_name} {donor_func}", text))
        won = {}
        if jobs:
            found = core.batch(binary, [(text, [func], None) for func, _, text in jobs])
            for (func, origin, text), result in zip(jobs, found):
                if result[func].score == 0:
                    won.setdefault(func, (origin, text))
        directory = OUT / name
        directory.mkdir(parents=True, exist_ok=True)
        for old in directory.glob("*.c"):
            old.unlink()
        for func, (origin, text) in won.items():
            (directory / f"{func}.c").write_text(text)
            print(f"  {name} {func} <- {origin}")
        print(f"{name}: {len(won)} matches from {len({f for f, _, _ in jobs})} candidates")


if __name__ == "__main__":
    main()
