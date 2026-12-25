#!/usr/bin/env python3
"""m2c drafts of every function still in assembly, for sweep.py.

    drafts.py <binary> [--max-instructions N] [-j N] --out file.json

Runs in the build container (m2c lives there). The drafting and its variants
are tools/m2c_batch.py's.
"""

import argparse
import json
import multiprocessing
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
sys.path.insert(0, str(Path(__file__).resolve().parent))
import context as context_of  # noqa: E402
import m2c_batch  # noqa: E402
from decomp import asm_functions, m2c, rodata_blocks, size_of  # noqa: E402


def one(job):
    """(name, its draft or None): plain, or with the context when there is one."""
    name, address, body, blocks, known, context = job
    try:
        options = ["--context", context] if context else []
        found = m2c_batch.draft(name, body, blocks, options)
        if found and context:
            declarations, definition = found
            here = {d.split("(")[0].split()[-1].lstrip("*") for d in declarations if "(" in d}
            added = [d for d in context_of.used_by(known, definition)
                     if d.split("(")[0].split()[-1].lstrip("*") not in here | {name} and d not in declarations]
            found = declarations + added, definition
    except (subprocess.TimeoutExpired, ValueError, IndexError):
        return name, None
    return name, found


def texts_of(name, body, found):
    header = m2c_batch.HEADER + (m2c_batch.SMALL_DATA if m2c_batch.uses_gp(body) else "")
    return [m2c_batch.assemble_file(header, d, f) for d, f in m2c_batch.variants_of(*found)]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("binary")
    ap.add_argument("--max-instructions", type=int, default=150)
    ap.add_argument("-j", type=int, default=4)
    ap.add_argument("--out", required=True)
    args = ap.parse_args()
    blocks = rodata_blocks(args.binary)
    functions = asm_functions(args.binary)
    wanted = {n: f for n, f in functions.items() if size_of(f[1]) <= 4 * args.max_instructions}
    known = context_of.from_sources(args.binary)

    def jobs(names, context):
        return [(n, functions[n][0], functions[n][1], blocks, known if context else None, context) for n in names]

    with multiprocessing.Pool(args.j) as pool, tempfile.TemporaryDirectory() as work:
        plain = dict(pool.map(one, jobs(wanted, None), chunksize=4))
        # what is not written yet is declared as m2c itself drafted it
        for name, found in plain.items():
            if found and name not in known and (line := context_of.from_draft(name, found[1])):
                known[name] = line
        context = Path(work) / "context.c"
        # the whole context first: if m2c can't read it, say so once
        context.write_text(context_of.text_of(known))
        check = next(iter(n for n, f in plain.items() if f))
        run = m2c(check, functions[check][1], blocks, ["--context", str(context)], timeout=300)
        if run.returncode:
            sys.exit(f"m2c can't read the context:\n{run.stdout[-2000:]}{run.stderr[-2000:]}")
        # workers forked now inherit the context that run parsed
        with multiprocessing.Pool(args.j) as typing:
            typed = dict(typing.map(one, jobs(wanted, str(context)), chunksize=4))
    found = {}
    for name in wanted:
        texts = []
        for draft in (typed.get(name), plain.get(name)):
            if draft:
                texts += [t for t in texts_of(name, functions[name][1], draft) if t not in texts]
        if texts:
            found[name] = {"address": functions[name][0], "size": size_of(functions[name][1]), "texts": texts}
    Path(args.out).parent.mkdir(parents=True, exist_ok=True)
    Path(args.out).write_text(json.dumps({"tried": len(wanted), "drafts": found}))
    print(f"{args.binary}: {len(found)} drafts of {len(wanted)} functions")


if __name__ == "__main__":
    main()
