"""The .rodata entries of config/<binary>.yaml.

The config's .rodata region is a run of subsegments, either `rodata` (still
assembled from the disc's data) or `.rodata` (linked from the C file of that
name). Only the C entries carry information: the rest fills the gaps.
"""

import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ENTRY = re.compile(r"^      - \[0x([0-9A-F]+), (rodata|\.rodata), (\w+)\]\n$")


def region(lines):
    """(first line, line after, start offset, end offset) of the .rodata run."""
    where = [i for i, line in enumerate(lines) if ENTRY.match(line)]
    if not where or where[-1] - where[0] + 1 != len(where):
        raise ValueError("the config's rodata entries are not one run")
    first, after = where[0], where[-1] + 1
    end = next(m.group(1) for line in lines[after:]
               if (m := re.search(r"^\s*(?:- \[|start: )0x([0-9A-F]+)", line)))
    return first, after, int(ENTRY.match(lines[first]).group(1), 16), int(end, 16)


def read(binary):
    """(start, end, {C file: (start, end)}) in file offsets."""
    lines = (ROOT / f"config/{binary}.yaml").read_text().splitlines(True)
    first, after, start, end = region(lines)
    entries = [ENTRY.match(line) for line in lines[first:after]]
    bounds = [int(m.group(1), 16) for m in entries] + [end]
    owned = {m.group(3): (bounds[i], bounds[i + 1])
             for i, m in enumerate(entries) if m.group(2) == ".rodata"}
    return start, end, owned


def place(binary, name, piece):
    """Give the C file `name` the offsets `piece`, or none if `piece` is None.
    Returns whether the config changed."""
    path = ROOT / f"config/{binary}.yaml"
    lines = path.read_text().splitlines(True)
    first, after, *_ = region(lines)
    start, end, owned = read(binary)
    owned.pop(name, None)
    if piece:
        if not (start <= piece[0] < piece[1] <= end and piece[0] % 8 == 0):
            raise ValueError(f"{name}: 0x{piece[0]:X}-0x{piece[1]:X} is not within the .rodata region")
        for other, (a, b) in owned.items():
            if piece[0] < b and a < piece[1]:
                raise ValueError(f"{name}: its .rodata overlaps that of {other}")
        owned[name] = piece
    new, at = [], start

    def gap(to):
        if at < to:
            label = "rodata" if at == start else f"rodata_{at:X}"
            new.append(f"      - [0x{at:06X}, rodata, {label}]\n")

    for other, (a, b) in sorted(owned.items(), key=lambda o: o[1]):
        gap(a)
        new.append(f"      - [0x{a:06X}, .rodata, {other}]\n")
        at = b
    gap(end)
    if new == lines[first:after]:
        return False
    lines[first:after] = new
    path.write_text("".join(lines))
    return True
