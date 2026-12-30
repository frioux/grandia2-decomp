#!/usr/bin/env python3
"""Run decomp-permuter on one function that is close but does not match.

    permute.py <binary> <func> [--minutes N] [-j N] [--source file.c]

The C comes from parked/<binary>/<func>.c (work in progress, never linked),
else from the file in src/<binary>/ that defines the function. The permuter
makes random small edits, each compiled and scored by g2score
(tools/fast/g2score.c), and stops at score 0 or after --minutes (default 5;
0 only scores the C as it is).

Prints `RESULT ZERO|BETTER|NONE` with the scores, the best candidate's source
diff, and saves it to build/permute/<binary>/<func>/best.c, which is written as
soon as anything beats the start (a run cut short leaves it; the next run keeps
it as best.previous.c). Confirm a zero the usual way (decomp.py add / diff, make check).

decomp-permuter is fetched into build/fast/vendor/ on first use. The directory
build/permute/<binary>/<func>/ is a normal permuter directory (base.c,
compile.sh, target.o), except that scoring is replaced by g2score, so there is
no objdump, shell or temporary object per candidate.
"""

import argparse
import hashlib
import json
import multiprocessing
import os
import re
import shutil
import signal
import struct
import subprocess
import sys
import tempfile
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent / "fast"))
import core  # noqa: E402
import remote  # noqa: E402
import source as csource  # noqa: E402
import compile as compile_py  # noqa: E402
import vendor  # noqa: E402

ROOT = core.ROOT


def strip_other_fns(source, keep):
    """Keep `keep` and every inline helper (its body must stay to be inlined);
    other function definitions become prototypes."""
    result = ""
    remain = source
    pattern = re.compile(r"^.*\s+\**(\w+)\(.*\)\s*?{", re.M)
    while True:
        fn = pattern.search(remain)
        if fn is None:
            result += remain
            break
        name = fn.group(1)
        decl = remain[:fn.end()].rsplit("\n", 1)[-1]
        level, i = 1, fn.end()
        while level:
            if remain[i] == "{":
                level += 1
            elif remain[i] == "}":
                level -= 1
            i += 1
        if name == keep:
            result += "\n\n" + remain[:i] + "\n\n"
        elif name.startswith("PERM") or "inline" in decl:
            result += remain[:i]
        else:
            result += remain[:fn.end() - 1].rstrip() + ";"
        remain = remain[i:]
    return result


def setup(binary, func, path):
    """Write the permuter directory; returns it."""
    vendor.use()
    text = Path(path).read_text()
    if func not in core.definitions(text):
        sys.exit(f"{func}: not defined in {path}")
    g = core.gp_limit(text)
    nosched = " -fno-schedule-insns" if compile_py.NOSCHED.search(text) else ""
    if compile_py.NOBUILTIN.search(text):
        nosched += " -fno-builtin"
    address, words = binary.target(func)
    assembler = "-g" if compile_py.optimisation(text, binary.name) == "-O0" else ""

    d = ROOT / f"build/permute/{binary.name}/{func}"
    # an earlier run's best stays, as best.previous.c
    kept = [p.read_text() for p in (d / "best.c", d / "best.previous.c") if p.exists()][:1]
    shutil.rmtree(d, ignore_errors=True)
    d.mkdir(parents=True)
    if kept:
        (d / "best.previous.c").write_text(kept[0])
    (d / "base.c").write_text(strip_other_fns(csource.preprocess(text), func))
    (d / "settings.toml").write_text(f'func_name = "{func}"\ncompiler_type = "gcc"\n')
    (d / "job.json").write_text(json.dumps({"binary": binary.name, "func": func, "g": g}))
    (d / "compile.sh").write_text(f"""#!/bin/sh
# compile.sh <in.c> -o <out.o>, as g2score does it
{core.cc1_of(text)} "$1" -G{g} -lang-c -quiet {compile_py.optimisation(text, binary.name)}{nosched} -o "$3.s" && {core.OLD_AS if compile_py.OLDAS.search(text) else core.AS} -EL -mcpu=r5900 -mabi=eabi -G{g} {assembler} "$3.s" -o "$3" && rm "$3.s"
""")
    (d / "compile.sh").chmod(0o755)
    # the original's code, for the permuter directory to be complete
    (d / "target.s").write_text(f"\t.text\n\t.set noreorder\n\t.globl {func}\n\t.ent {func}\n{func}:\n"
                                + "".join(f"\t.word 0x{w:08x}\n" for w in words) + f"\t.end {func}\n")
    subprocess.run([core.AS, "-EL", "-mcpu=r5900", "-mabi=eabi", d / "target.s", "-o", d / "target.o"], check=True)
    return d


def permuter_main(d, argv):
    """decomp-permuter with compiling and scoring replaced; runs in a child."""
    vendor.use()
    from src import candidate, main as permuter
    job = json.loads((Path(d) / "job.json").read_text())
    binary = core.Binary(job["binary"])
    func = job["func"]
    base = os.environ["G2_PERMUTE_TMP"]
    engines = {}

    def engine():
        pid = os.getpid()       # one per worker process, made after the fork
        if pid not in engines:
            engines[pid] = core.Engine(binary, 1, base)
        return engines[pid]

    class Scorer:
        PENALTY_INF = 10**9

        def __init__(self, *_, **__):
            pass

    class Compiler:
        def __init__(self, *_, show_errors=False, **__):
            self.show_errors = show_errors

    def compile_candidate(self, compiler, show_errors=False):
        result = engine().evaluate(self.get_source(), [func], job["g"])[func]
        if result.score >= core.FAILED:
            if show_errors:
                print("\n".join(result.notes))
            return None
        return result

    def score_candidate(self, scorer, result):
        if result is None:
            score, digest = scorer.PENALTY_INF, "failed"
        else:
            score = result.score
            digest = hashlib.sha256(struct.pack(f"<{len(result.ours)}I", *result.ours)).hexdigest()
        self.score_value, self.score_hash = score, digest
        return candidate.CandidateResult(score=score, hash=digest, source=self.get_source())

    candidate.Candidate.compile = compile_candidate
    candidate.Candidate.score = score_candidate
    permuter.Scorer = Scorer
    permuter.Compiler = Compiler
    multiprocessing.set_start_method("fork", force=True)   # the patches must reach the workers
    sys.argv = ["permuter.py", str(d), *argv]
    permuter.main()


def outputs(d):
    """(score, directory) of the candidates the permuter saved, best first."""
    found = []
    for path in d.glob("output-*"):
        try:
            found.append((int((path / "score.txt").read_text()), path))
        except (OSError, ValueError):
            continue        # cut off mid-write
    return sorted(found)


def save_best(d, g, base):
    """Write the best candidate so far to best.c, so that a run cut short still
    leaves it; returns its (score, directory), or None if nothing beats `base`."""
    found = outputs(d)
    if not found or found[0][0] >= base:
        return None
    try:
        source = (found[0][1] / "source.c").read_text()
        if source.rstrip().endswith("}"):       # not cut off mid-write
            part = d / "best.c.part"
            part.write_text(csource.with_marker(csource.clean(source), g))
            part.replace(d / "best.c")
    except OSError:
        pass
    return found[0]


def rescore(d, job):
    """best.c's score as check.py sees it. The permuter scores its own copy of
    the source, which can differ from what it saves (it has dropped the body of
    a `static inline`)."""
    with core.Engine(core.Binary(job["binary"]), 1) as engine:
        return engine.evaluate((d / "best.c").read_text(), [job["func"]])[job["func"]].score


def run(d, minutes, jobs, seed_args=()):
    """Run the permuter on a set-up directory for up to `minutes`.

    Returns {base, best, claimed, iterations, seconds, output}; output is the
    best candidate's directory, or None if nothing beat the base. best is the
    score of best.c; claimed is what the permuter said, where that differs, else
    None."""
    job = json.loads((d / "job.json").read_text())
    log = d / "log.txt"
    tmp = tempfile.mkdtemp(prefix="g2perm-", dir=core.tmp_root())
    command = [sys.executable, "-u", str(Path(__file__).resolve()), "--permuter-main", str(d), "-j", str(jobs),
               "--stop-on-zero", "--best-only", *seed_args]
    start = time.time()
    began = base = None
    saved = 0
    try:
        with open(log, "w") as out:
            child = subprocess.Popen(command, cwd=ROOT, stdout=out, stderr=subprocess.STDOUT, start_new_session=True,
                                     env=dict(os.environ, G2_PERMUTE_TMP=tmp))
            deadline = None
            try:
                while child.poll() is None:
                    time.sleep(0.1)
                    now = time.time()
                    # the clock starts once the base is scored
                    if deadline is None:
                        if m := re.search(r"base score = (\d+)", log.read_text(errors="replace")):
                            began, deadline, base = now, now + minutes * 60, int(m.group(1))
                        elif now - start > 120:
                            deadline = now
                    elif base is not None and now - saved >= 2:
                        saved = now
                        save_best(d, job["g"], base)
                    if deadline is not None and now >= deadline:
                        break
            finally:
                if child.poll() is None:
                    os.killpg(child.pid, signal.SIGKILL)
                    child.wait()
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    text = log.read_text(errors="replace")
    m = re.search(r"base score = (\d+)", text)
    if not m:
        raise RuntimeError(f"the permuter could not parse or compile {job['func']}:\n{text[-2000:]}")
    base = int(m.group(1))
    iterations = re.findall(r"iteration (\d+)", text)
    best = save_best(d, job["g"], base)
    for _, path in outputs(d)[3:]:
        shutil.rmtree(path)
    result = {"base": base, "best": best[0] if best else base, "output": None, "claimed": None,
              "iterations": int(iterations[-1]) if iterations else 0, "seconds": time.time() - (began or start)}
    if best:
        result["output"] = best[1]
        if (d / "best.c").exists() and (score := rescore(d, job)) != best[0]:
            result["best"], result["claimed"] = score, best[0]
    return result


def main():
    if len(sys.argv) > 2 and sys.argv[1] == "--permuter-main":
        return permuter_main(sys.argv[2], sys.argv[3:])
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("binary", choices=list(core.BY_NAME))
    ap.add_argument("func")
    ap.add_argument("--minutes", type=float, default=5)
    ap.add_argument("-j", type=int, help="permuter processes (default: half the cores)")
    ap.add_argument("--source", help="C file to start from")
    args = ap.parse_args()

    if not core.can_compile():
        path = Path(args.source) if args.source else core.source_of(args.binary, args.func)
        argv = sys.argv[1:]
        if args.source:
            argv = [str(path.resolve().relative_to(ROOT)) if a == args.source else a for a in argv]
        remote.forward("tools/permute.py", argv, [path], fetch=[f"build/permute/{args.binary}/{args.func}/best.c"])

    binary = core.Binary(args.binary)
    path = Path(args.source) if args.source else core.source_of(args.binary, args.func)
    d = setup(binary, args.func, path)
    jobs = args.j or core.default_jobs()
    result = run(d, args.minutes, jobs)
    tag = "ZERO" if result["best"] == 0 else "BETTER" if result["best"] < result["base"] else "NONE"
    seconds = max(result["seconds"], 0.001)
    print(f"RESULT {tag} {args.binary} {args.func} base={result['base']} best={result['best']} "
          f"iterations={result['iterations']} seconds={seconds:.0f} rate={result['iterations'] / seconds:.0f}/s -j{jobs}")
    if result["claimed"] is not None:
        score = "does not compile" if result["best"] >= core.FAILED else f"scores {result['best']}"
        print(f"DISAGREEMENT: the permuter scored its best {result['claimed']}, but check.py says best.c {score}. "
              "Do not use best.c as it is: compare it with the source it started from.")
    if result["base"] == 0:
        print(f"{path.relative_to(ROOT) if path.is_relative_to(ROOT) else path} already matches.")
    if result["output"]:
        print(f"--- best candidate vs base; full source in {(d / 'best.c').relative_to(ROOT)}")
        lines = (result["output"] / "diff.txt").read_text().splitlines()
        print("\n".join(lines[:150]))
        if result["best"]:
            print("--- what still differs")
            with core.Engine(binary, 1) as engine:
                core.show_diff(engine.evaluate((d / "best.c").read_text(), [args.func])[args.func])


if __name__ == "__main__":
    main()
