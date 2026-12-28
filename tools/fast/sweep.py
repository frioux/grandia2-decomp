#!/usr/bin/env python3
"""Match what can be matched without a person: every function still in assembly.

    sweep.py <binary> [--minutes N] [-j N] [--max-instructions N] [--skip FROM:TO]...
             [--only FILE] [--game] [--nosched] [--oldas] [--no-levers] [--no-permute] [--permute-max-score N] [--budget X]
             [--retry] [--redo]

For each function up to the size limit: m2c's draft and its variants (for the
battle modules, built without optimisation, o0.py's readings) are
scored; the near ones go through levers.py, closest first; what is left goes to
the permuter, -j functions side by side, with time in proportion to how close
each is. A match is written to build/sweep/wins/<binary>/<func>.c as a
complete file, the best C so far of the rest to build/sweep/near/<binary>/, and
every outcome to build/sweep/results.tsv. Stopping is safe: the next run skips
what is recorded. --retry runs the levers or permuter again on the unmatched
(after the tools improve), --redo forgets everything, --no-levers runs only the
permuter on recorded near misses. Add the wins with tools/fast/add_wins.py.

-j defaults to half the cores. --game leaves out the ranges of
config/libraries.txt, --skip a range of addresses (hex, TO exclusive).
--only takes a file of function names and tries just those. --nosched tries the drafts as built without the first scheduling pass
(`#pragma nosched`; with --redo or --retry to revisit what is recorded). --oldas does the same with `#pragma oldas`.
"""

import argparse
import json
import multiprocessing
import os
import re
import shutil
import subprocess
import sys
import tempfile
import time
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import core  # noqa: E402
import remote  # noqa: E402
import source as csource  # noqa: E402

OUT = core.ROOT / "build/sweep"
RESULTS = OUT / "results.tsv"
FIELDS = ["binary", "func", "bytes", "draft", "levers", "permute", "stage", "seconds", "how"]
LEVER_MAX_SCORE = 1500


def skipped(binary, ranges, game):
    """(from, to) address ranges to leave alone."""
    out = [tuple(int(x, 16) for x in r.split(":")) for r in ranges]
    if game:
        for line in (core.ROOT / "config/libraries.txt").read_text().splitlines():
            words = line.split("#")[0].split()
            if words and words[0] == binary:
                out.append((int(words[1], 16), int(words[2], 16)))
    return out


def done(binary):
    """{func: row} from earlier runs, last row winning."""
    if not RESULTS.exists():
        return {}
    rows = (line.split("\t") for line in RESULTS.read_text().splitlines()[1:])
    return {r[1]: dict(zip(FIELDS, r)) for r in rows if len(r) == len(FIELDS) and r[0] == binary}


def record(**row):
    OUT.mkdir(parents=True, exist_ok=True)
    if not RESULTS.exists():
        RESULTS.write_text("\t".join(FIELDS) + "\n")
    with RESULTS.open("a") as f:
        f.write("\t".join(str(row.get(k, "")) for k in FIELDS) + "\n")


MEMBER = re.compile(r"\(\s*struct\s*\{\s*u8 pad\[(\w+)\];\s*(\w+) v;\s*\}\s*\*\)\s*")


def members(text):
    """o0.py's M(type, pointer, offset) back again where preprocessing spelled it out."""
    at, used = 0, False
    while found := MEMBER.search(text, at):
        start, at = found.start(), found.end()
        if not start or text[start - 1] != "(":
            continue
        # the pointer: up to the paren that closes the one before the cast
        depth, end = 1, at
        while end < len(text) and depth:
            depth += (text[end] == "(") - (text[end] == ")")
            end += 1
        if depth or not text.startswith("->v", end):
            continue
        pointer = text[at:end - 1]
        new = f"M({found[2]}, {pointer}, {found[1]})"
        text = text[:start - 1] + new + text[end + 3:]
        at, used = start - 1, True
    if used and "#define M(" not in text:
        text = text.replace('#include "common.h"\n', '#include "common.h"\n\n'
                            "#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)\n", 1)
    return text


def tree_form(binary, text):
    """A candidate as it is written out."""
    if binary == "modules" and "PERMUTER" not in text:
        if text.startswith('#include "common.h"'):
            return text             # o0.py's own, as readable as it gets
        return members(csource.clean(csource.preprocess(text)))
    return csource.clean(csource.preprocess(text))


def keep_near(binary, func, text, g):
    """The best C so far of a function that doesn't match, to work on."""
    path = OUT / f"near/{binary}/{func}.c"
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(csource.with_marker(tree_form(binary, text), g))


def win(binary, func, text, g):
    path = OUT / f"wins/{binary}/{func}.c"
    path.parent.mkdir(parents=True, exist_ok=True)
    text = tree_form(binary, text)
    # the permuter's inline helpers would otherwise be emitted on their own too
    text = re.sub(r"^inline ", "static inline ", text, flags=re.M)
    path.write_text(csource.with_marker(text, g))


def o0_drafts(binary, jobs):
    """The modules were built without optimisation: o0.py writes their drafts."""
    import o0
    source = o0.Source(binary.name)
    with core.Engine(binary, jobs) as engine:
        best, _ = o0.search(source, sorted(source.functions), engine)
    return {name: {"texts": [found[1]], "address": source.functions[name][0],
                   "size": 4 * sum("/*" in line for line in source.functions[name][1])}
            for name, found in best.items()}


def drafts_of(binary, limit, jobs):
    path = OUT / f"drafts-{binary}.json"
    stamp = core.ROOT / "build/.split"
    if path.exists() and (not stamp.exists() or path.stat().st_mtime > stamp.stat().st_mtime):
        found = json.loads(path.read_text())
        if found.get("limit", 0) >= limit:
            return found["drafts"]
    command = ["python3", "tools/fast/drafts.py", binary, "--max-instructions", str(limit), "-j", str(jobs),
               "--out", str(path.relative_to(core.ROOT))]
    if not shutil.which("m2c"):
        command = ["tools/docker.sh", *command]
    subprocess.run(command, cwd=core.ROOT, check=True, timeout=900)
    found = json.loads(path.read_text())
    path.write_text(json.dumps(dict(found, limit=limit)))
    return found["drafts"]


# --- levers, one function per worker process -----------------------------------

_engine = None


def init_worker(binary, tmp):
    global _engine
    _engine = core.Engine(core.Binary(binary), 1, tmp)


def lever_job(job):
    import levers
    func, texts, deadline = job
    start = time.time()
    if start > deadline:
        return func, None
    try:
        # big functions have more places to try
        limit = max(2500, min(20000, 8 * len(_engine.binary.target(func)[1]) * 4))
        search = levers.Search(_engine, func, texts, rounds=3, keep=3, limit=limit)
        score, chain, text, g = search.run()
    except Exception as e:     # noqa: B902 - one function must not stop the sweep
        return func, {"score": core.FAILED, "chain": (("error", repr(e)[:80]),), "text": texts[0], "g": 0,
                      "tried": 0, "seconds": time.time() - start}
    return func, {"score": score, "chain": chain, "text": text, "g": g, "tried": search.tried,
                  "seconds": time.time() - start}


def permute_budget(score):
    """Seconds of one process: the closer, the longer. Measured: most of what
    the permuter closes, it closes within a few seconds."""
    return 20 if score <= 60 else 12 if score <= 200 else 8


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("binary", choices=list(core.BY_NAME))
    ap.add_argument("--minutes", type=float, default=30)
    ap.add_argument("-j", type=int)
    ap.add_argument("--max-instructions", type=int, default=400)
    ap.add_argument("--permute-max-score", type=int, default=700)
    ap.add_argument("--no-permute", action="store_true")
    ap.add_argument("--no-levers", action="store_true")
    ap.add_argument("--budget", type=float, default=1.0, help="multiply the permuter's time per function")
    ap.add_argument("--skip", action="append", default=[], help="not addresses FROM:TO, in hex")
    ap.add_argument("--only", help="a file of function names to try")
    ap.add_argument("--game", action="store_true")
    ap.add_argument("--nosched", action="store_true")
    ap.add_argument("--oldas", action="store_true")
    ap.add_argument("--retry", action="store_true")
    ap.add_argument("--redo", action="store_true")
    args = ap.parse_args()

    if not core.can_compile():
        remote.forward("tools/fast/sweep.py", sys.argv[1:], fetch=["build/sweep/results.tsv",
                                                                   f"build/sweep/wins/{args.binary}",
                                                                   f"build/sweep/near/{args.binary}"])

    start = time.time()
    deadline = start + args.minutes * 60
    jobs = args.j or core.default_jobs()
    binary = core.Binary(args.binary)
    if args.binary == "modules":
        drafts = o0_drafts(binary, jobs)
        args.max_instructions = max(args.max_instructions, 4000)
        args.retry = True           # its drafts change as o0.py learns
    else:
        drafts = drafts_of(args.binary, args.max_instructions, jobs)
    if args.nosched:
        for d in drafts.values():
            d["texts"] = ["#pragma nosched\n" + text for text in d["texts"]]
    if args.oldas:
        for d in drafts.values():
            d["texts"] = ["#pragma oldas\n" + text for text in d["texts"]]
    old = {} if args.redo else done(args.binary)
    skip = skipped(args.binary, args.skip, args.game)
    finished = ("match", "levers", "permute")
    if not args.retry:
        finished += ("tried", "stuck")
    todo = {f: d for f, d in drafts.items()
            if d["size"] <= 4 * args.max_instructions and (args.binary == "modules" or d["address"] - binary.info.vram >= 0x40)
            and not any(lo <= d["address"] < hi for lo, hi in skip)
            and (args.no_levers or old.get(f, {}).get("stage") not in finished)}
    if args.only:
        only = set(Path(args.only).read_text().split())
        todo = {f: d for f, d in todo.items() if f in only}
    for func, d in todo.items():
        binary.targets[func] = (d["address"], d["size"])
    print(f"{len(todo)} functions with a draft to try ({len(old)} already recorded)", flush=True)

    # 1. the drafts as they are
    # start from what earlier runs got furthest with, not only from the draft
    for func, d in todo.items():
        path = OUT / f"near/{args.binary}/{func}.c"
        if path.exists():
            d["texts"] = [path.read_text(), *d["texts"]]
    best = {}           # func -> (score, text)
    t0 = time.time()
    compiles = 0
    if args.no_levers:
        todo_drafts, todo = todo, {}
    with core.Engine(binary, jobs) as engine:
        ranked = {}
        for i, (func, result) in enumerate(engine.stream(
                ((f, i), text, [f], None) for f, d in todo.items() for i, text in enumerate(d["texts"]))):
            compiles += 1
            ranked.setdefault(func[0], []).append((result.score, func[1]))
    for func, scores in ranked.items():
        scores.sort()
        best[func] = (scores[0][0], [todo[func]["texts"][i] for s, i in scores[:2] if s < core.FAILED]
                      or todo[func]["texts"][:1])
    print(f"drafts: {compiles} compiles in {time.time() - t0:.1f}s ({compiles / max(time.time() - t0, .01):.0f}/s); "
          f"{sum(s == 0 for s, _ in best.values())} match, "
          f"{sum(0 < s <= LEVER_MAX_SCORE for s, _ in best.values())} near, "
          f"{sum(s >= core.FAILED for s, _ in best.values())} do not compile", flush=True)
    wins = 0
    for func, (score, found) in sorted(best.items()):
        if score == 0:
            win(args.binary, func, found[0], core.gp_limit(found[0]))
            record(binary=args.binary, func=func, bytes=todo[func]["size"], draft=0, stage="match", how="m2c")
            wins += 1
    counts = {"drafts": (wins, time.time() - t0)}

    # 2. levers, closest first
    # nearest first; drafts that don't compile last (a lever can fix that)
    queue = sorted((f for f, (s, _) in best.items() if 0 < s <= LEVER_MAX_SCORE or s >= core.FAILED),
                   key=lambda f: (best[f][0], todo[f]["size"]))
    # leave the permuter its share of the time
    lever_deadline = deadline if args.no_permute else time.time() + 0.6 * (deadline - time.time())
    near = {}           # func -> lever outcome, for the permuter
    t0, compiles = time.time(), 0
    tmp = core.tmp_root()
    workdir = tempfile.mkdtemp(prefix="g2sweep-", dir=tmp)
    try:
        with multiprocessing.Pool(jobs, init_worker, (args.binary, workdir)) as pool:
            for func, out in pool.imap(lever_job, [(f, best[f][1], lever_deadline) for f in queue]):
                if out is None:
                    continue
                compiles += out["tried"]
                how = "; ".join(d for _, d in out["chain"])
                row = dict(binary=args.binary, func=func, bytes=todo[func]["size"], draft=best[func][0],
                           levers=out["score"], seconds=f"{out['seconds']:.1f}", how=how)
                if out["score"] == 0:
                    win(args.binary, func, out["text"], out["g"])
                    record(stage="levers", **row)
                    wins += 1
                    print(f"  {func}: {best[func][0]} -> 0 by {how}", flush=True)
                else:
                    record(stage="tried", **row)
                    near[func] = out
                    if out["score"] < core.FAILED:
                        keep_near(args.binary, func, out["text"], out["g"])
    finally:
        shutil.rmtree(workdir, ignore_errors=True)
    print(f"levers: {compiles} compiles in {time.time() - t0:.0f}s "
          f"({compiles / max(time.time() - t0, .01):.0f}/s); {wins} wins so far", flush=True)
    counts["levers"] = (wins - counts["drafts"][0], time.time() - t0)

    # 3. the permuter, on what is closest
    t0 = time.time()
    if args.no_levers:
        todo = todo_drafts
        for func, row in done(args.binary).items():
            path = OUT / f"near/{args.binary}/{func}.c"
            if func in todo and path.exists() and (row["stage"] == "tried" or args.retry and row["stage"] == "stuck"):
                text = path.read_text()
                near[func] = {"score": int(row["levers"] or core.FAILED), "text": text, "g": core.gp_limit(text)}
                best[func] = (int(row["draft"]), [])
    if not args.no_permute:
        import permute
        queue = sorted((f for f, o in near.items() if o["score"] <= args.permute_max_score),
                       key=lambda f: (near[f]["score"], todo[f]["size"]))
        permute.vendor.use()

        def one(func):
            out = near[func]
            budget = min(args.budget * permute_budget(out["score"]), deadline - time.time())
            if budget < 4:
                return func, None
            try:
                directory = permute.setup(binary, func, OUT / f"near/{args.binary}/{func}.c")
                return func, (directory, permute.run(directory, budget / 60, 1))
            except (Exception, SystemExit) as e:    # noqa: B014 - pycparser rejects some drafts
                return func, f"permuter: {str(e)[-80:]!r}"

        iterations, spent, ran, won = 0, 0.0, 0, 0
        with ThreadPoolExecutor(jobs) as pool:
            for future in as_completed([pool.submit(one, f) for f in queue]):
                func, outcome = future.result()
                if outcome is None:
                    continue
                out = near[func]
                row = dict(binary=args.binary, func=func, bytes=todo[func]["size"], draft=best[func][0],
                           levers=out["score"])
                if isinstance(outcome, str):
                    record(stage="stuck", how=outcome.replace("\n", " ").replace("\t", " "), **row)
                    continue
                directory, found = outcome
                closest = directory / "best.c"
                if not closest.exists():    # nothing beat the C it started from
                    closest = directory / "base.c"
                ran += 1
                iterations += found["iterations"]
                spent += found["seconds"]
                row.update(permute=found["best"], seconds=f"{found['seconds']:.0f}")
                if found["best"] == 0:
                    win(args.binary, func, closest.read_text(), out["g"])
                    record(stage="permute", how="permuter", **row)
                    wins += 1
                    won += 1
                    print(f"  {func}: {out['score']} -> 0 by the permuter in {found['seconds']:.0f}s", flush=True)
                else:
                    if found["best"] < out["score"]:
                        keep_near(args.binary, func, closest.read_text(), out["g"])
                    record(stage="stuck", **row)
        elapsed = time.time() - t0
        counts["permuter"] = (won, elapsed)
        print(f"permuter: {won} of {ran} functions; {iterations} candidates, {iterations / max(elapsed, 1):.0f}/s "
              f"over {jobs} processes, load {os.getloadavg()[0]:.0f}", flush=True)

    for stage, (n, seconds) in counts.items():
        print(f"stage {stage}: {n} matches in {seconds:.0f}s ({n / max(seconds, 1) * 3600:.0f}/hour)")
    elapsed = time.time() - start
    print(f"RESULT {wins} matches in {elapsed / 60:.1f} minutes ({wins / elapsed * 3600:.0f}/hour), -j{jobs}; "
          f"wins in {(OUT / 'wins' / args.binary).relative_to(core.ROOT)}")


if __name__ == "__main__":
    main()
