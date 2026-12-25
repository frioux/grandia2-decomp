#!/usr/bin/env python3
"""m2c drafts of every function still in assembly, for sweep.py.

    drafts.py <binary> [--max-instructions N] [-j N] --out file.json

Runs in the build container (m2c lives there). The drafting and its variants
are tools/m2c_batch.py's; functions with jump tables are left out.
"""

import argparse
import json
import multiprocessing
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import m2c_batch  # noqa: E402
from decomp import asm_functions, size_of  # noqa: E402


def one(job):
    name, address, body = job
    try:
        found = m2c_batch.draft(name, body)
    except (subprocess.TimeoutExpired, ValueError, IndexError):
        return name, None
    if not found:
        return name, None
    header = m2c_batch.HEADER + (m2c_batch.SMALL_DATA if m2c_batch.uses_gp(body) else "")
    texts = [m2c_batch.assemble_file(header, d, f) for d, f in m2c_batch.variants_of(*found)]
    return name, {"address": address, "size": size_of(body), "texts": texts}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("binary")
    ap.add_argument("--max-instructions", type=int, default=150)
    ap.add_argument("-j", type=int, default=4)
    ap.add_argument("--out", required=True)
    args = ap.parse_args()
    jobs = [(name, address, body) for name, (address, body) in asm_functions(args.binary).items()
            if size_of(body) <= 4 * args.max_instructions
            and not any(re.search(r"\bjr\s+\$(?!ra)", line) for line in body)]
    with multiprocessing.Pool(args.j) as pool:
        found = {n: r for n, r in pool.map(one, jobs, chunksize=4) if r}
    Path(args.out).parent.mkdir(parents=True, exist_ok=True)
    Path(args.out).write_text(json.dumps({"tried": len(jobs), "drafts": found}))
    print(f"{args.binary}: {len(found)} drafts of {len(jobs)} functions")


if __name__ == "__main__":
    main()
