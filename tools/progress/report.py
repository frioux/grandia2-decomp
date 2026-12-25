#!/usr/bin/env python3
"""Measure the build and write build/progress.json.

A function is matched when it is compiled from C in src/; everything still
assembled from asm/ is not. Code in the ranges of config/libraries.txt is
library code, the rest is the game's. Run `make check` first (`make progress`
does). Before anything is built, the binaries are listed with no counts.
"""

import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
from binaries import BINARIES  # noqa: E402
import modules  # noqa: E402

COUNTS = ("functions", "matched_functions", "code", "matched_code")


def libraries():
    """{binary: [(from, to, label)]}."""
    found = {}
    path = ROOT / "config/libraries.txt"
    for number, line in enumerate(path.read_text().splitlines(), 1):
        fields = line.split("#")[0].split(None, 3)
        if not fields:
            continue
        if len(fields) != 4 or fields[0] not in {b.name for b in BINARIES}:
            sys.exit(f"{path.name}:{number}: expected `binary from to label`")
        start, end = int(fields[1], 16), int(fields[2], 16)
        ranges = found.setdefault(fields[0], [])
        if start >= end or any(start < b and a < end for a, b, _ in ranges):
            sys.exit(f"{path.name}:{number}: empty or overlapping range")
        ranges.append((start, end, fields[3].strip()))
    return found


def functions(files):
    """(address, name, size) of every function defined in the ELF files."""
    found = []
    for file in files:
        out = subprocess.run(["mips-linux-gnu-readelf", "-sW", str(file)],
                             check=True, capture_output=True, text=True).stdout
        for line in out.splitlines():
            f = line.split()
            if len(f) == 8 and f[3] == "FUNC" and f[6] != "UND" and int(f[2], 0) > 0:
                found.append((int(f[1], 16), f[7], int(f[2], 0)))
    return found


def empty():
    return dict.fromkeys(COUNTS, 0)


def measure(name, ranges):
    elf = ROOT / f"build/{name}.elf"
    matched = {n for _, n, _ in functions(sorted((ROOT / "build/src" / name).rglob("*.o")))}
    total, library = empty(), {}
    for address, symbol, size in functions([elf] if elf.exists() else []):
        label = next((label for a, b, label in ranges if a <= address < b), None)
        for counts in [total] + ([library.setdefault(label, empty())] if label else []):
            counts["functions"] += 1
            counts["code"] += size
            if symbol in matched:
                counts["matched_functions"] += 1
                counts["matched_code"] += size
    game = {k: total[k] - sum(c[k] for c in library.values()) for k in COUNTS}
    return {**total, "game": game, "libraries": library}


def main():
    ranges = libraries()
    report = {
        "binaries": [{"name": b.path.split("/")[-1], **measure(b.name, ranges.get(b.name, []))}
                     for b in BINARIES],
        "milestones": json.loads((ROOT / "config/milestones.json").read_text()),
    }
    # the battle modules, kept apart from the seven files' totals: each
    # different function once, and with every copy
    if modules.INDEX.exists():
        report["modules"] = modules.stats()
    (ROOT / "build").mkdir(exist_ok=True)
    (ROOT / "build/progress.json").write_text(json.dumps(report, indent=1) + "\n")
    for b in report["binaries"]:
        print(f"{b['name']:14} {b['matched_functions']:5} / {b['functions']:5} functions"
              f"  {b['matched_code']:8} / {b['code']:8} bytes")
    if m := report.get("modules"):
        print(f"{'BTL modules':14} {m['matched_functions']:5} / {m['functions']:5} functions"
              f"  {m['matched_code']:8} / {m['code']:8} bytes (different; "
              f"{m['all_matched_code']} / {m['all_code']} with copies)")
    for label, part in (("all code", report["binaries"]), ("game code", [b["game"] for b in report["binaries"]])):
        if code := sum(b["code"] for b in part):
            print(f"{label}: {100 * sum(b['matched_code'] for b in part) / code:.2f}% of bytes matched")


if __name__ == "__main__":
    main()
