#!/usr/bin/env python3
"""Measure the build and write build/progress.json.

A function is matched when it is compiled from C in src/; everything still
assembled from asm/ is not. Run `make check` first (`make progress` does).
Before anything is built, the binaries are listed with no counts.
"""

import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
from binaries import BINARIES  # noqa: E402


def functions(objects):
    """(name, size) of every global function defined in the objects."""
    found = []
    if not objects:
        return found
    out = subprocess.run(["mips-linux-gnu-readelf", "-sW", *map(str, objects)],
                         check=True, capture_output=True, text=True).stdout
    for line in out.splitlines():
        f = line.split()
        if len(f) == 8 and f[3] == "FUNC" and f[6] != "UND" and int(f[2], 0) > 0:
            found.append((f[7], int(f[2], 0)))
    return found


def measure(name):
    src = sorted((ROOT / "build/src" / name).rglob("*.o"))
    asm = sorted((ROOT / "build/asm" / name).rglob("*.o"))
    matched = functions(src)
    rest = functions(asm)
    return {
        "functions": len(matched) + len(rest),
        "matched_functions": len(matched),
        "code": sum(s for _, s in matched) + sum(s for _, s in rest),
        "matched_code": sum(s for _, s in matched),
    }


def main():
    report = {
        "binaries": [{"name": b.path.split("/")[-1], **measure(b.name)} for b in BINARIES],
        "milestones": json.loads((ROOT / "config/milestones.json").read_text()),
    }
    (ROOT / "build").mkdir(exist_ok=True)
    (ROOT / "build/progress.json").write_text(json.dumps(report, indent=1) + "\n")
    for b in report["binaries"]:
        print(f"{b['name']:14} {b['matched_functions']:5} / {b['functions']:5} functions"
              f"  {b['matched_code']:8} / {b['code']:8} bytes")
    code = sum(b["code"] for b in report["binaries"])
    matched = sum(b["matched_code"] for b in report["binaries"])
    if code:
        print(f"total: {100 * matched / code:.2f}% of code bytes matched")


if __name__ == "__main__":
    main()
