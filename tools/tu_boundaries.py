#!/usr/bin/env python3
"""Propose where the original translation units of each binary begin.

    tu_boundaries.py [-o docs/translation-units.md]    (in the build container, after `make check`)

It reads the built images (the disc's bytes) and takes the function starts
from the ELF symbols. Evidence for a boundary between two functions:

  text     the second starts on 16 bytes after at least 8 bytes of padding
           that the 8-byte alignment of functions doesn't need: an object's
           .text is 16-aligned
  rodata   the same kind of padding in .rodata, before the next function's
           strings (strings need 8, an object's .rodata 16)

These are the only direct marks, and they are rare: functions start 0 or 8 past
a 16-byte boundary about equally often with no extra padding, so the original
.text was mostly 8-aligned. Hence a second, weaker kind of proposal:

  locality nothing holds the two sides together, and the data that only nearby
           functions use is in the same order as they are (data and bss are
           laid out in link order)

Against any of them, things that hold functions together:

  data     an address in data or bss used on both sides and nowhere far away
  call     a call across it between neighbours that nothing far away calls

A unit proposed here may hold several original objects, and a "locality" one
may be only part of an object.
"""

import argparse
import re
import subprocess
from collections import defaultdict
from pathlib import Path

import layout
from binaries import BINARIES
from match import GP, sext

ROOT = Path(__file__).resolve().parent.parent
# how many functions apart two users may be for what they share to tie them
NEAR = 30
MINIMUM = 4      # functions between proposals that rest on locality
ACCESS = {0x08, 0x09, 0x0D, 0x1A, 0x1B, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28,
          0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x31, 0x37, 0x39, 0x3F}
STORES = {0x1F, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x39, 0x3F}


def function_starts(elf, low, high):
    out = subprocess.run(["mips-linux-gnu-readelf", "-sW", str(elf)], check=True,
                         capture_output=True, text=True).stdout
    return sorted({int(f[1], 16) for line in out.splitlines()
                   if len(f := line.split()) == 8 and f[3] == "FUNC" and f[6] != "UND"
                   and low <= int(f[1], 16) < high})


def references(words, gp):
    """(addresses of data used, addresses called) by one function's code."""
    high, data, calls = {}, set(), set()
    if gp:
        high[28] = GP
    for word in words:
        op, rs, rt, rd = word >> 26, (word >> 21) & 31, (word >> 16) & 31, (word >> 11) & 31
        if op == 3:
            calls.add((word & 0x3FFFFFF) << 2)
        elif op == 0x0F:
            high[rt] = (word & 0xFFFF) << 16
        elif op == 0:
            # indexing: the sum of an address's upper half and something else
            if (word & 0x3F) in (0x21, 0x2D) and (rs in high) != (rt in high):
                high[rd] = high[rs] if rs in high else high[rt]
            else:
                high.pop(rd, None)
        elif op in ACCESS:
            if rs in high:
                data.add(high[rs] + sext(word & 0xFFFF))
            if op not in STORES and rt != 28:
                high.pop(rt, None)
    return data, calls


class Image:
    def __init__(self, b):
        self.name, self.vram = b.name, b.vram
        self.data = (ROOT / f"build/{b.name}.rom").read_bytes()
        config = (ROOT / f"config/{b.name}.yaml").read_text()
        self.text_end = b.vram + int(re.search(r"\[0x([0-9A-F]+), (?:data|bin), ", config).group(1), 16)
        low, high, _ = layout.read(b.name)
        self.rodata = (b.vram + low, b.vram + high)

    def section(self, address):
        if address < self.rodata[0]:
            return "data"
        bss = 0x401A00 if self.name == "main" else self.vram + len(self.data)
        return "small" if address < bss else "bss"

    def word(self, address):
        at = address - self.vram
        return int.from_bytes(self.data[at:at + 4], "little")

    def words(self, start, end):
        return [self.word(a) for a in range(start, end, 4)]

    def code_end(self, start, end):
        """Where the function's last instruction ends, before any padding."""
        last = next((a for a in range(end - 4, start - 4, -4) if self.word(a)), start)
        word = self.word(last)
        jump = word >> 26 in (2, 4, 5) or (word >> 26 == 0 and word & 0x3F == 8)
        return last + (8 if jump else 4)

    def item_end(self, address):
        """Where the string or jump table at `address` ends."""
        low, high = self.vram, self.text_end
        if low <= self.word(address) < high:
            while address < self.rodata[1] and low <= self.word(address) < high:
                address += 4
            return address
        end = self.data.find(b"\0", address - self.vram)
        return self.vram + end + 1


def analyse(b):
    """(function starts, {index: evidence for a unit starting there}, {index: ties across it})."""
    image = Image(b)
    starts = function_starts(ROOT / f"build/{b.name}.elf", b.vram, image.text_end)
    ends = starts[1:] + [image.text_end]
    uses, calls, literals = [], [], []
    for start, end in zip(starts, ends):
        data, called = references(image.words(start, end), b.name == "main")
        uses.append({a for a in data if image.text_end <= a < 0x2000000 and
                     not image.rodata[0] <= a < image.rodata[1]})
        calls.append(called)
        literals.append(sorted(a for a in data if image.rodata[0] <= a < image.rodata[1] and a % 8 == 0))

    evidence = defaultdict(set)
    for i in range(1, len(starts)):
        used = image.code_end(starts[i - 1], starts[i])
        if starts[i] % 16 == 0 and starts[i] - ((used + 7) & ~7) >= 8:
            evidence[i].add("text")

    previous = None     # (function index, end of its last literal)
    for i, found in enumerate(literals):
        if not found:
            continue
        first = found[0]
        if previous and first > previous[1] and first % 16 == 0:
            end = previous[1]
            if (first - ((end + 7) & ~7) >= 8 and not any(image.data[end - b.vram:first - b.vram])
                    and not b.vram <= image.word(first) < image.text_end):
                # somewhere after the previous user, at the latest here
                candidates = range(previous[0] + 1, i + 1)
                padded = [k for k in candidates if "text" in evidence.get(k, ())]
                evidence[padded[-1] if padded else i].add("rodata" if padded or len(candidates) == 1
                                                          else "rodata (or earlier)")
        previous = i, max(image.item_end(found[-1]), previous[1] if previous else 0)

    users = defaultdict(set)
    for i, found in enumerate(uses):
        for address in found:
            users[address].add(i)
    index = {a: i for i, a in enumerate(starts)}
    callers = defaultdict(set)
    for i, called in enumerate(calls):
        for address in called:
            if address in index:
                callers[index[address]].add(i)

    ties = defaultdict(lambda: defaultdict(int))
    for kind, groups in (("data", users.values()),
                         ("call", (c | {callee} for callee, c in callers.items()))):
        for group in groups:
            if len(group) > 1 and max(group) - min(group) <= NEAR:
                for i in range(min(group) + 1, max(group) + 1):
                    ties[i][kind] += 1
    private = [{a for a in found if max(users[a]) - min(users[a]) <= NEAR} for found in uses]
    last = 0
    for i in range(1, len(starts)):
        if ties[i]["data"] or ties[i]["call"] or i - last < MINIMUM or i in evidence:
            if i in evidence:
                last = i
            continue
        before = set().union(*private[max(0, i - NEAR):i])
        after = set().union(*private[i:i + NEAR])
        # in order within every section both sides have data in, with enough
        # on each side of one of them to mean something
        sides = [([a for a in before if image.section(a) == s], [a for a in after if image.section(a) == s])
                 for s in ("data", "small", "bss")]
        if any(private[max(0, i - 4):i]) and any(private[i:i + 4]) \
                and any(len(x) >= 2 and len(y) >= 2 for x, y in sides) \
                and all(max(x) < min(y) for x, y in sides if x and y):
            evidence[i].add("locality")
            last = i
    return starts, evidence, ties, image.text_end


def report(b):
    starts, evidence, ties, text_end = analyse(b)
    # data ties are addresses, so strong; calls alone don't outweigh padding
    boundaries = {0: "start of the file"}
    doubtful = []
    for i, found in sorted(evidence.items()):
        note = ", ".join(sorted(found))
        if ties[i]["data"] > (1 if len(found) > 1 else 0):
            doubtful.append((starts[i], note, ties[i]["data"]))
        else:
            boundaries[i] = note
    cuts = sorted(boundaries)
    lines = [f"## {b.path.split('/')[-1]}", "",
             f"{len(starts)} functions, {len(cuts)} proposed units.", "",
             "| Start | Functions | Bytes | Evidence |", "| --- | --- | --- | --- |"]
    for i, j in zip(cuts, cuts[1:] + [len(starts)]):
        end = starts[j] if j < len(starts) else text_end
        lines.append(f"| {starts[i]:08X} | {j - i} | {end - starts[i]} | {boundaries[i]} |")
    if doubtful:
        lines += ["", "Padding that functions on both sides argue against (shared data addresses):",
                  ", ".join(f"{a:08X} ({note}; {n})" for a, note, n in doubtful) + "."]
    return "\n".join(lines) + "\n", len(cuts)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-o", "--output", default="docs/translation-units.md")
    args = ap.parse_args()
    parts = ["# Proposed translation units\n\n"
             "Written by `tools/tu_boundaries.py`, which explains the evidence. A proposal: addresses\n"
             "only, for naming and grouping source files by module. A unit may still hold several\n"
             "original objects, and an entry marked \"or earlier\" starts somewhere at or before it.\n"]
    for b in BINARIES:
        text, count = report(b)
        parts.append(text)
        print(f"{b.name}: {count} units")
    (ROOT / args.output).write_text("\n".join(parts))


if __name__ == "__main__":
    main()
