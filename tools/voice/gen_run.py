#!/usr/bin/env python3
"""The unattended generation job on the machine with the GPU.

    gen_run.py arm       start the job as the systemd user unit g2-voice
    gen_run.py status    what it is doing
    gen_run.py auto      what the unit runs: wait for the GPU, trial, then all
    gen_run.py trial     the trial alone (exit 1 if it fails)

It waits until no Xenogears voice process (~/xw-voice) is left and no game is
running, designs the voices, makes a trial of about 60 lines and writes
gen/trial-report.json. Only if the trial passes does it make every line, redo
the ones a recogniser cannot follow, check them all and write audio-post/.

It owns its audiocpp_server, so stopping the unit frees the GPU; it gives the
GPU up while anything else wants it, stops below 5 GB of disk, and resumes from
the files there are. Stop it with: systemctl --user stop g2-voice
"""

import collections
import http.client
import os
import shutil
import signal
import statistics
import subprocess
import sys
import threading
import time
import urllib.request

import gen_common as g
import gen_generate as gen
import gen_refs
import gen_voices

UNIT = "g2-voice"
PORT = 8766  # the Xenogears job's server is on 8765
URL = "http://127.0.0.1:%d" % PORT
HOME = os.path.expanduser("~")
AUDIOCPP = os.path.join(HOME, "podpipes-runner", "audiocpp")
MODELS = os.path.join(HOME, "podpipes-runner", "data", "models")
XENOGEARS = os.path.join(HOME, "xw-voice") + "/"
EMULATORS = (b"pcsx2", b"pcsx2-qt", b"retroarch", b"dolphin-emu", b"duckstation-qt", b"rpcs3")
MIN_FREE = 5 * 10**9
CLEAR_CHECKS, CHECK_EVERY = 3, 30

# The trial passes only if all of these hold.
MOST_FAILED = 2
LEAST_MEAN_MATCH = 0.85  # of the words, over lines of three words or more
MOST_UNHEARD = 0.10  # share of those lines under 60 %
MOST_FLAGGED = 0.10  # share of clips silent, clipped or of an odd length
LEAST_OWN_NEAREST = 0.5  # of the share real recordings reach, of being nearest their own speaker

server = None
yielding = threading.Event()


def log(line):
    print(time.strftime("%F %T"), line, flush=True)


def progress(line):
    log(line)
    g.write_atomic(g.path("job", "progress.txt"), "%s %s\n" % (time.strftime("%F %T"), line))


# The GPU

def competitor():
    """Why the GPU is not ours, or None."""
    for pid in filter(str.isdigit, os.listdir("/proc")):
        try:
            with open("/proc/%s/cmdline" % pid, "rb") as fh:
                args = fh.read().split(b"\0")
        except OSError:
            continue
        name = os.path.basename(args[0])
        # its scripts and server, not somebody reading one of its logs
        if any(a.startswith(XENOGEARS.encode()) and a.endswith((b".py", b".sh", b".json")) for a in args):
            return "the Xenogears voice job"
        if name == b"reaper" and b"SteamLaunch" in args:
            return "a Steam game"
        # the decompilation's own boot tests need little of the GPU
        if name in EMULATORS and not any(b"grandia2/work/isotest" in a for a in args):
            return "an emulator"
        if name == b"llama-server":
            return "a llama-server"
        if name == b"audiocpp_server" and str(PORT).encode() not in args:
            return "another model server"
    return None


def wait_for_gpu():
    """Return once nothing else has wanted the GPU for a little while."""
    clear, said = 0, None
    while clear < CLEAR_CHECKS:
        why = competitor()
        if why:
            clear = 0
            if why != said:
                progress("waiting: %s has the GPU" % why)
                said = why
        else:
            clear += 1
        if clear < CLEAR_CHECKS:
            time.sleep(CHECK_EVERY)


def healthy():
    try:
        with urllib.request.urlopen(URL + "/health", timeout=10) as reply:
            return reply.status == 200
    except (OSError, http.client.HTTPException):
        return False


def stop_server():
    global server
    if server and server.poll() is None:
        server.terminate()
        try:
            server.wait(20)
        except subprocess.TimeoutExpired:
            server.kill()
            server.wait()
    server = None


def write_config():
    models = [
        {"id": "breeze", "family": "breeze_tts", "path": os.path.join(MODELS, "breeze-tts-2-q8_0.gguf"),
         "task": "tts", "mode": "offline",
         "session_options": {"breeze_tts.bf16_activations": "on"}},
        {"id": "parakeet", "family": "parakeet_tdt",
         "path": os.path.join(MODELS, "parakeet-tdt-0.6b-v3-q8_0.gguf"), "task": "asr", "mode": "offline"},
        {"id": "sidon", "family": "sidon", "path": os.path.join(MODELS, "sidon-v0.1-f32.gguf"),
         "task": "s2s", "mode": "offline"}]
    g.write_json(g.path("job", "server.json"),
                 {"backend": "cuda", "lazy_load": True, "max_loaded_models": 1, "models": models})


def ensure_server():
    global server
    if server and server.poll() is None and not competitor() and healthy():
        return
    stop_server()
    if competitor():
        wait_for_gpu()
    yielding.clear()
    write_config()
    env = dict(os.environ, LD_LIBRARY_PATH=AUDIOCPP)
    with open(g.path("job", "server.log"), "ab") as out:
        server = subprocess.Popen(
            [os.path.join(AUDIOCPP, "audiocpp_server"), "--config", g.path("job", "server.json"),
             "--host", "127.0.0.1", "--port", str(PORT), "--no-ui"], env=env, stdout=out, stderr=out)
    for _ in range(120):
        if server.poll() is not None:
            break
        if healthy():
            return
        time.sleep(0.5)
    stop_server()
    raise RuntimeError("audiocpp_server did not come up; see job/server.log")


def watch():
    while True:
        if server and competitor():
            yielding.set()
            stop_server()
        time.sleep(1)


def check_disk():
    free = shutil.disk_usage(g.GEN).free
    if free < MIN_FREE:
        progress("stopped: only %.1f GB free" % (free / 1e9))
        sys.exit(0)


def on_server(action):
    """action() against our server. Giving the GPU up is not a failure; anything
    else is tried once more on a fresh server, which clears an out-of-memory."""
    strikes = 0
    while True:
        check_disk()
        ensure_server()
        try:
            return action()
        except (OSError, http.client.HTTPException, KeyError) as problem:
            if yielding.is_set() or competitor() or server is None or server.poll() is not None:
                stop_server()
                continue
            stop_server()
            strikes += 1
            if strikes >= 2:
                raise ValueError(str(problem))


def call(body):
    return on_server(lambda: gen.request(URL, "/v1/audio/speech", body, 600))


# Steps

def design(voices):
    todo = [(n, v) for n, v in sorted(voices["voices"].items())
            if v["type"] != "cloned" and not os.path.exists(v["ref"])]
    for number, (name, voice) in enumerate(todo, 1):
        try:
            samples, rate, wrong = gen.best_take(
                lambda attempt: call(gen.design_request(voice, attempt)), len(voice["ref_text"]))
        except ValueError as problem:
            log("design %s failed: %s" % (name, problem))
            continue
        g.save_wav(voice["ref"], samples, rate)
        progress("designed %d/%d voices%s" % (number, len(todo), " (%s: %s)" % (name, ", ".join(wrong)) if wrong else ""))


def make_clips(clips, voices, label):
    """Make the clips that are missing; returns the files that failed."""
    every = len({c["file"] for c in clips})
    todo = [c for c in gen.missing(clips) if os.path.exists(voices["voices"][c["voice"]]["ref"])]
    failed, broken = [], 0
    done, left = every - len(gen.missing(clips)), sum(len(c["text"]) for c in todo)
    recent = collections.deque(maxlen=200)  # (seconds, characters)
    for number, clip in enumerate(todo, 1):
        voice, started = voices["voices"][clip["voice"]], time.monotonic()
        try:
            samples, rate, _ = gen.best_take(
                lambda attempt: call(gen.speech_request(clip, voice, attempt)), len(clip["text"]))
            g.save_wav(g.path(clip["file"]), samples, rate)
            done, broken = done + 1, 0
        except ValueError as problem:
            failed.append(clip["file"])
            broken += 1
            log("failed %s %s: %s" % (clip["id"], clip["file"], problem))
            if broken >= 30:
                raise RuntimeError("thirty lines in a row failed")
        left -= len(clip["text"])
        recent.append((time.monotonic() - started, len(clip["text"])))
        if number % 20 == 0 or number == len(todo):
            seconds, chars = (sum(x) for x in zip(*recent))
            progress("%s %d/%d done, %d failed, %.1f/min, %.1f chars/s, ETA %.1f h"
                     % (label, done, every, len(failed), len(recent) * 60 / seconds,
                        chars / seconds, left * seconds / max(chars, 1) / 3600))
        if number % 500 == 0 and label == "lines":
            gen.write_manifest(clips)
    return failed


def transcripts(files):
    """{file: text}, remembered in gen/asr.jsonl under the audio's hash."""
    cache_file = g.path("asr.jsonl")
    cache = {r["hash"]: r["text"] for r in g.read_jsonl(cache_file)} if os.path.exists(cache_file) else {}
    out = {}
    with open(cache_file, "a", encoding="utf-8") as fh:
        for number, file in enumerate(files, 1):
            key = g.file_digest(g.path(file))
            if key not in cache:
                try:
                    cache[key] = on_server(lambda: gen.transcribe(URL, g.path(file)))
                except ValueError as problem:
                    log("cannot transcribe %s: %s" % (file, problem))
                    continue
                fh.write('{"hash": "%s", "text": %s}\n' % (key, gen.json.dumps(cache[key])))
                fh.flush()
            out[file] = cache[key]
            if number % 500 == 0:
                progress("transcribed %d/%d" % (number, len(files)))
    return out


def similarity(clips, files):
    """{file: (cosine to its speaker, whether that speaker is the nearest)} for
    cloned lines, {} if it cannot be measured."""
    calibration = g.read_json(g.path("refs.json")).get("similarity")
    if not calibration:
        return {}
    centres = calibration["centroids"]
    wanted = {f: clips[f]["speaker"] for f in files if clips[f]["speaker"] in centres}
    found = gen_refs.probe(embed=[g.path(f) for f in wanted])
    if not found:
        return {}
    out = {}
    for file, speaker in wanted.items():
        near = {s: gen_refs.dot(found["embed"][g.path(file)], c) for s, c in centres.items()}
        best = max(near, key=near.get)
        out[file] = (round(near[speaker], 3), best.split("/")[0] == speaker.split("/")[0])
    return out


def spread(clips, count):
    """count clips from short to long."""
    ordered = sorted(clips, key=lambda c: (len(c["text"]), c["id"]))
    if len(ordered) <= count:
        return ordered
    return [ordered[int(len(ordered) * (i + 1) / (count + 1))] for i in range(count)]


def trial_clips(clips, voices):
    """About 60 lines across cloned, designed and pool voices."""
    by_voice = collections.defaultdict(list)
    for clip in clips:
        by_voice[clip["voice"]].append(clip)
    ranked = sorted(by_voice, key=lambda v: (-len(by_voice[v]), v))
    kind = lambda v: voices["voices"][v]["type"]
    chosen = []
    cloned = [v for v in ranked if kind(v) == "cloned"]
    for number, voice in enumerate(cloned[:22]):
        chosen += spread(by_voice[voice], 3 if number < 8 else 1)
    for voice in [v for v in ranked if kind(v) == "designed"][:12]:
        chosen += spread(by_voice[voice], 1)
    for voice in [v for v in ranked if kind(v) == "pool"][:12]:
        chosen += spread(by_voice[voice], 1)
    # the spellings most likely to trip the model
    rows = {r["id"]: r["text"] for r in gen_voices.lines_to_make()}
    main = [c for c in clips if c["voice"] in cloned[:8]]
    for mark in (lambda t: any(w.isupper() and len(w) > 2 for w in t.split()),
                 lambda t: len(t) > 2 and t[0].isalpha() and t[1] == "-",
                 lambda t: t.startswith("..."), lambda t: "ooo" in t or "aaa" in t):
        chosen += [c for c in main if mark(rows[c["id"]]) and c not in chosen][:1]
    return list({c["file"]: c for c in chosen}.values())


def compare_references(clips, voices):
    """Measure on this model which reference to clone from: for three speakers
    with plenty of material, the same lines from a short, the usual, a long and
    a differently chosen reference, and from the usual one restored by Sidon."""
    note = g.path("ref-choice.json")
    if os.path.exists(note):
        return
    refs = g.read_json(g.path("refs.json"))["speakers"]
    by_voice = collections.defaultdict(list)
    for clip in clips:
        if voices["voices"][clip["voice"]]["type"] == "cloned" and len(g.words(clip["text"])) >= 4:
            by_voice[clip["voice"]].append(clip)
    full = [v for v in by_voice if {"short", "long"} <= set(refs[v.split(":", 1)[1]].get("variants", {}))]
    top = sorted(full, key=lambda v: (-len(by_voice[v]), v))[:3]

    def restored(source):
        target = g.path("refs-sidon", os.path.basename(source))
        if not os.path.exists(target):
            samples = on_server(lambda: gen.restore(source, URL))
            g.save_wav(target, samples, gen.RESTORE_RATE)
        return target

    arms, meta, lost = collections.defaultdict(list), {}, collections.Counter()
    for name in top:
        ref = refs[name.split(":", 1)[1]]
        picked = dict({"target": ref}, **ref["variants"])
        for arm in ("short", "target", "long", "alternate", "sidon"):
            if arm == "sidon":
                voice = {"ref": restored(ref["file"]), "ref_text": ref["text"]}
            elif arm in picked:
                voice = {"ref": picked[arm]["file"], "ref_text": picked[arm]["text"]}
            else:
                continue
            for clip in spread(by_voice[name], 4):
                file = "trial/ab/%s-%s.wav" % (arm, clip["key"])
                if not os.path.exists(g.path(file)):
                    try:
                        samples, rate, _ = gen.best_take(
                            lambda n: call(gen.speech_request(clip, voice, n)), len(clip["text"]), 1)
                    except ValueError as problem:
                        log("reference trial %s failed: %s" % (file, problem))
                        lost[arm] += 1
                        continue
                    g.save_wav(g.path(file), samples, rate)
                arms[arm].append(file)
                meta[file] = clip
    heard = transcripts(list(meta))
    near = similarity(meta, list(meta))
    result = {"speakers": [v.split(":", 1)[1] for v in top], "arms": {}}
    for arm, files in arms.items():
        alike = [near[f][0] for f in files if f in near]
        paces = [len(meta[f]["text"]) / (len(x) / r) for f in files for x, r in [g.load_wav(g.path(f))]]
        result["arms"][arm] = {
            "clips": len(files), "failed": lost[arm],
            "match": round(statistics.mean(g.match_rate(meta[f]["text"], heard.get(f, "")) for f in files), 3),
            "similarity": round(statistics.mean(alike), 3) if alike else None,
            "chars_per_second": round(statistics.mean(paces), 1)}
    result.update(choose_reference(result["arms"]))
    if result["cleanup"] == "sidon":
        for ref in refs.values():
            for one in [ref] + list(ref.get("variants", {}).values()):
                if "file" in one:
                    restored(one["file"])
    g.write_json(note, result)
    log("reference comparison: %s" % result)


def choose_reference(arms):
    """The usual raw reference unless a measurement is clearly better. Without
    similarity figures nothing can be better."""
    base = arms.get("target", {})
    measured = lambda a: base.get("similarity") is not None and arms.get(a, {}).get("similarity") is not None

    def beats(arm):
        return (measured(arm) and not arms[arm]["failed"]
                and arms[arm]["similarity"] >= base["similarity"] + 0.02
                and arms[arm]["match"] >= base["match"] - 0.02)

    better = [a for a in ("short", "long") if beats(a)]
    short_is_poor = measured("short") and arms["short"]["similarity"] < base["similarity"] - 0.04
    return {"length": max(better, key=lambda a: arms[a]["similarity"]) if better else "target",
            "cleanup": "sidon" if beats("sidon") else "raw",
            "least_seconds": 6.0 if short_is_poor else gen_refs.LEAST,
            "rule": "another length or Sidon only if 0.02 more similar without losing 0.02 word match; "
                    "references under 6 s are dropped if the short ones are 0.04 less similar"}


def judge(records, failed, calibrated):
    """(summary, reasons it fails) of the trial's per-clip records."""
    long_enough = [r for r in records if len(g.words(r["text"])) >= 3]
    near = [r for r in records if "similarity" in r]
    summary = {
        "clips": len(records), "failed": failed,
        "mean_match": round(statistics.mean(r["match"] for r in long_enough), 3) if long_enough else 0,
        "unheard_share": round(sum(r["match"] < 0.6 for r in long_enough) / max(1, len(long_enough)), 3),
        "flagged_share": round(sum(bool(r["problems"]) for r in records) / max(1, len(records)), 3),
        "speaker_similarity": "not measured"}
    reasons = []
    if not long_enough:
        reasons.append("no lines to judge")
    if failed > MOST_FAILED:
        reasons.append("%d lines failed" % failed)
    if summary["mean_match"] < LEAST_MEAN_MATCH:
        reasons.append("mean word match %.2f" % summary["mean_match"])
    if summary["unheard_share"] > MOST_UNHEARD:
        reasons.append("%.0f%% of lines not understood" % (100 * summary["unheard_share"]))
    if summary["flagged_share"] > MOST_FLAGGED:
        reasons.append("%.0f%% of clips flagged" % (100 * summary["flagged_share"]))
    if near and calibrated:
        # halfway between how alike two recordings of one speaker are and how
        # alike recordings of two speakers typically are
        least = round((calibrated["own_median"] + calibrated["other_median"]) / 2, 3)
        least_nearest = round(LEAST_OWN_NEAREST * calibrated["own_nearest_share"], 3)
        median = round(statistics.median(r["similarity"] for r in near), 3)
        nearest = round(sum(r["nearest_is_own"] for r in near) / len(near), 3)
        summary["speaker_similarity"] = {"cloned_clips": len(near), "median": median, "least_passing": least,
                                         "nearest_is_own_share": nearest,
                                         "least_nearest_share": least_nearest,
                                         "recordings": {k: v for k, v in calibrated.items() if k != "centroids"}}
        if median < least:
            reasons.append("cloned lines' similarity %.2f is under %.2f" % (median, least))
        if nearest < least_nearest:
            reasons.append("only %.0f%% of cloned lines sound most like their speaker" % (100 * nearest))
    return summary, reasons


def trial():
    voices = gen_voices.build()
    design(voices)
    compare_references(gen.plan(voices), voices)
    voices = gen_voices.build()
    clips = trial_clips(gen.plan(voices), voices)
    make_clips(clips, voices, "trial")
    made = {c["file"]: c for c in clips if os.path.exists(g.path(c["file"]))}
    heard = transcripts(list(made))
    stop_server()
    near = similarity(made, list(made))
    records = []
    for file, clip in made.items():
        found = g.measure(*g.load_wav(g.path(file)))
        record = {"id": clip["id"], "speaker": clip["speaker"], "voice": clip["voice"],
                  "type": voices["voices"][clip["voice"]]["type"], "file": file, "text": clip["text"],
                  "heard": heard.get(file, ""), "match": round(g.match_rate(clip["text"], heard.get(file, "")), 3),
                  "seconds": round(found["seconds"], 2), "chars_per_second": round(len(clip["text"]) / found["seconds"], 1),
                  "dbfs": round(found["dbfs"], 1), "clipped": found["clipped"],
                  "problems": g.problems(found, len(clip["text"]))}
        if file in near:
            record["similarity"], record["nearest_is_own"] = near[file]
        records.append(record)
    summary, reasons = judge(records, len(clips) - len(made),
                             g.read_json(g.path("refs.json")).get("similarity"))
    g.write_json(g.path("trial-report.json"),
                 {"passed": not reasons, "reasons": reasons, "summary": summary,
                  "by_type": {t: {"clips": len(rs), "mean_match": round(statistics.mean(r["match"] for r in rs), 3)}
                              for t in ("cloned", "designed", "pool")
                              for rs in [[r for r in records if r["type"] == t]] if rs},
                  "reference_choice": g.read_json(g.path("ref-choice.json")), "clips": records})
    progress("trial %s: %s" % ("passed" if not reasons else "FAILED (%s)" % "; ".join(reasons), summary))
    return not reasons


def redo_unheard(clips, voices):
    """One more take of each line the recogniser cannot follow, kept if better."""
    unique = {c["file"]: c for c in clips if os.path.exists(g.path(c["file"]))}
    heard = transcripts(sorted(unique))
    bad = [f for f, c in unique.items()
           if f in heard and len(g.words(c["text"])) >= 4 and g.match_rate(c["text"], heard[f]) < 0.5]
    progress("redoing %d lines that were not understood" % len(bad))
    takes = {}
    for file in bad:
        clip, take = unique[file], "redo/%s.wav" % unique[file]["key"]
        if not os.path.exists(g.path(take)):
            try:
                samples, rate, _ = gen.best_take(
                    lambda n: call(gen.speech_request(clip, voices["voices"][clip["voice"]], n + 10)),
                    len(clip["text"]), 1)
            except ValueError as problem:
                log("redo failed %s: %s" % (file, problem))
                continue
            g.save_wav(g.path(take), samples, rate)
        takes[file] = take
    again = transcripts(list(takes.values()))
    better = 0
    for file, take in takes.items():
        text = unique[file]["text"]
        if g.match_rate(text, again.get(take, "")) > g.match_rate(text, heard[file]):
            os.replace(g.path(take), g.path(file))
            if os.path.exists(g.path(gen.post_path(file))):
                os.remove(g.path(gen.post_path(file)))
            better += 1
    progress("redone: %d of %d better" % (better, len(bad)))


def post():
    files = sorted({r["file"] for r in gen.read_manifest()})
    todo = [f for f in files if not os.path.exists(g.path(gen.post_path(f)))]
    failed, started = 0, time.monotonic()
    for number, file in enumerate(todo, 1):
        try:
            on_server(lambda: gen.finish(g.path(file), g.path(gen.post_path(file)), URL))
        except ValueError as problem:
            failed += 1
            log("post failed %s: %s" % (file, problem))
        if number % 100 == 0 or number == len(todo):
            rate = number / (time.monotonic() - started)
            progress("post %d/%d, %d failed, ETA %.1f h" % (number, len(todo), failed, (len(todo) - number) / rate / 3600))


def everything():
    voices = gen_voices.build()
    design(voices)
    clips = gen.plan(voices)
    make_clips(clips, voices, "lines")
    # the lines that failed get one more round now that the rest are done
    failed = make_clips(clips, voices, "lines")
    redo_unheard(clips, voices)
    gen.write_manifest(clips)
    heard = transcripts(sorted({c["file"] for c in clips if os.path.exists(g.path(c["file"]))}))
    g.write_atomic(g.path("job", "check.txt"), gen.check(heard))
    post()
    progress("finished: %d of %d files, %d failed; report in job/check.txt, audio in audio-post/"
             % (len({c["file"] for c in clips}) - len(gen.missing(clips)), len({c["file"] for c in clips}), len(failed)))


def passed():
    name = g.path("trial-report.json")
    return os.path.exists(name) and g.read_json(name)["passed"]


def arm():
    if subprocess.run(["systemctl", "--user", "is-active", "-q", UNIT]).returncode == 0:
        print("already running")
        return
    subprocess.run(["systemctl", "--user", "reset-failed", UNIT], stderr=subprocess.DEVNULL)
    os.makedirs(g.path("job"), exist_ok=True)
    out = "append:" + g.path("job", "run.log")
    subprocess.run(
        ["systemd-run", "--user", "--collect", "--unit=" + UNIT,
         "-p", "StandardOutput=" + out, "-p", "StandardError=" + out,
         "-p", "Restart=on-failure", "-p", "RestartSec=60",
         "-p", "StartLimitIntervalSec=1h", "-p", "StartLimitBurst=5",
         "systemd-inhibit", "--what=sleep:idle", "--who=" + UNIT, "--why=Grandia II voice generation",
         sys.executable, "-B", os.path.abspath(__file__), "auto"], check=True)


def status():
    subprocess.run(["systemctl", "--user", "--no-pager", "status", UNIT])
    for name in (g.path("job", "progress.txt"), g.path("job", "run.log")):
        if os.path.exists(name):
            print("==", name)
            with open(name, errors="replace") as fh:
                print("".join(collections.deque(fh, 8)), end="")


def main():
    command = sys.argv[1] if len(sys.argv) > 1 else ""
    if command == "arm":
        return arm()
    if command == "status":
        return status()
    if command not in ("auto", "trial"):
        sys.exit(__doc__)
    signal.signal(signal.SIGTERM, lambda *_: sys.exit(0))
    os.makedirs(g.path("job"), exist_ok=True)
    wait_for_gpu()
    threading.Thread(target=watch, daemon=True).start()
    try:
        if command == "trial":
            sys.exit(0 if trial() else 1)
        if not passed() and not trial():
            return  # a failed trial is an answer, not a crash: no restart
        everything()
    finally:
        stop_server()


if __name__ == "__main__":
    main()
