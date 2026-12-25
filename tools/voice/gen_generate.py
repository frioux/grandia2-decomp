#!/usr/bin/env python3
"""Make the voice acting with Breeze TTS 2 under audio.cpp.

    gen_generate.py plan        what would be made (the dry run)
    gen_generate.py check       measure the clips there are
    gen_generate.py selftest    checks that need neither game data nor a GPU

gen_run.py drives the generation itself against a server it owns.

  gen/voices.json              from gen_voices.py
  gen/audio/<speaker>/<key>.wav
  gen/audio/manifest.jsonl     {id, speaker, voice, key, file, seconds, chars}
  gen/audio-post/              the clips after cleanup and loudness, same names

A clip's key is a hash of what is said and of the voice's reference, so what
exists is skipped and a change to either makes the line again.
"""

import array
import base64
import collections
import json
import math
import os
import re
import shutil
import subprocess
import sys
import tempfile
import urllib.request

import gen_common as g
import gen_voices

ATTEMPTS = 3
MARGIN, QUIET = 0.12, 0.01  # how much silence a clip keeps at either end
RESTORE_RATE = 48000  # Sidon's output
MODEL_LAG = 384  # samples the restored audio runs behind what was given
FADE = 0.03
PEAK = 10 ** (-1 / 20)
LUFS = -19.0


# Planning

def voice_stamp(voice):
    """What a clip's key takes from its voice."""
    if voice["type"] == "cloned":
        return g.digest(g.file_digest(voice["ref"]), voice["ref_text"])[:10]
    return g.digest(voice["description"], str(voice["seed"]), voice["ref_text"])[:10]


def chapter(row):
    """Where in the game a line is, roughly: the game starts at map 2000, and
    battle and tutorial lines, which have no map, come with its first areas."""
    number = int(row["map"][0], 16) if row.get("map") else 2
    return number if number >= 2 else 2


def plan(voices=None, rows=None, stamp=voice_stamp):
    """Every clip the script calls for, one per box, in the order to make them:
    by chapter, and within one the voices with the most lines first."""
    value = voices or g.read_json(g.path("voices.json"))
    rows = gen_voices.lines_to_make() if rows is None else rows
    names = set(value["speakers"])
    slugs = collections.Counter(g.slug(n) for n in names)
    lines = collections.Counter(value["speakers"][r["speaker"]] for r in rows)
    stamps = {name: stamp(v) for name, v in value["voices"].items()}
    clips = []
    for row in rows:
        text = g.spoken(row["text"], names)
        if not text:
            continue
        speaker = row["speaker"]
        voice = value["speakers"][speaker]
        folder = g.slug(speaker) + ("-" + g.digest(speaker)[:4] if slugs[g.slug(speaker)] > 1 else "")
        key = g.digest(text, stamps[voice])[:16]
        clips.append({"id": row["id"], "speaker": speaker, "voice": voice, "key": key, "text": text,
                      "file": "audio/%s/%s.wav" % (folder, key),
                      "order": (chapter(row), -lines[voice], voice, row.get("map") or "", row["id"])})
    clips.sort(key=lambda c: c["order"])
    return clips


def missing(clips):
    """The files that do not exist yet, one clip for each."""
    out = {}
    for clip in clips:
        if not os.path.exists(g.path(clip["file"])):
            out.setdefault(clip["file"], clip)
    return list(out.values())


def read_manifest():
    name = g.path("audio", "manifest.jsonl")
    return g.read_jsonl(name) if os.path.exists(name) else []


def write_manifest(clips):
    known = {r["file"]: r["seconds"] for r in read_manifest()}
    out = []
    for clip in clips:
        name = g.path(clip["file"])
        if not os.path.exists(name):
            continue
        if clip["file"] not in known:
            samples, rate = g.load_wav(name)
            known[clip["file"]] = round(len(samples) / rate, 3)
        out.append(json.dumps({"id": clip["id"], "speaker": clip["speaker"], "voice": clip["voice"],
                               "key": clip["key"], "file": clip["file"], "seconds": known[clip["file"]],
                               "chars": len(clip["text"])}) + "\n")
    g.write_atomic(g.path("audio", "manifest.jsonl"), "".join(out))


# Speaking

def request(url, route, body, timeout):
    post = urllib.request.Request(url + route, json.dumps(body).encode(),
                                  {"Content-Type": "application/json"})
    with urllib.request.urlopen(post, timeout=timeout) as reply:
        return reply.read()


def trim(samples, rate):
    loud = [i for i, v in enumerate(samples) if abs(v) > QUIET]
    if not loud:
        return []
    margin = int(rate * MARGIN)
    return samples[max(0, loud[0] - margin):loud[-1] + margin]


def speech_request(clip, voice, attempt=0):
    return {"model": "breeze", "input": clip["text"], "voice_ref": voice["ref"],
            "reference_text": voice["ref_text"],
            "options": {"seed": str(int(clip["key"][:7], 16) + 1 + attempt)}}


def design_request(voice, attempt=0):
    return {"model": "breeze", "input": voice["ref_text"],
            "options": {"instruction": voice["description"], "guidance_scale": "4",
                        "seed": str(voice["seed"] + attempt)}}


def best_take(make, chars, attempts=ATTEMPTS):
    """(samples, rate, problems) of the first take with nothing wrong, else of
    the one with the least. make(attempt) returns the model's WAV bytes."""
    takes = []
    for attempt in range(attempts):
        samples, rate = g.parse_wav(make(attempt))
        samples = trim(samples, rate)
        if not samples:
            continue
        wrong = g.problems(g.measure(samples, rate), chars)
        takes.append((samples, rate, wrong))
        if not wrong:
            break
    if not takes:
        raise ValueError("the model returned only silence")
    return min(takes, key=lambda t: (len(t[2]), abs(len(t[0]) / t[1] - 0.4 - chars / 15)))


def transcribe(url, name, timeout=120):
    body = {"model": "parakeet", "file": os.path.abspath(name)}
    return json.loads(request(url, "/v1/audio/transcriptions/details", body, timeout))["text"]


# Cleanup and loudness, as for the Xenogears job (podpipes' "Clean up audio" node).

def ffmpeg(*args):
    done = subprocess.run(["ffmpeg", "-hide_banner", "-nostdin", "-y", *args], capture_output=True)
    if done.returncode:
        raise ValueError("ffmpeg: " + done.stderr.decode(errors="replace").strip()[-300:])
    return done.stdout, done.stderr.decode(errors="replace")


def samples_of(name):
    out, _ = ffmpeg("-i", name, "-ac", "1", "-ar", str(RESTORE_RATE), "-f", "s16le", "-")
    pcm = array.array("h", out)
    if sys.byteorder == "big":
        pcm.byteswap()
    return [v / 32768 for v in pcm]


def blend(original, restored):
    """The restored voice in the original's place: moved back by the model's lag,
    at the original's loudness, within the peak, faded against the original."""
    n = len(original)
    new = restored[MODEL_LAG:MODEL_LAG + n]
    new += [0.0] * (n - len(new))
    power = lambda x: sum(v * v for v in x) / max(1, len(x))
    scale = math.sqrt((power(original) + 1e-12) / (power(new) + 1e-12))
    peak = max((abs(v) for v in new), default=0.0) * scale
    if peak > 0.98:
        scale *= 0.98 / peak
    fade = int(FADE * RESTORE_RATE)
    out = []
    for i, old in enumerate(original):
        weight = min(1.0, i / (fade - 1), (n - 1 - i) / (fade - 1))
        out.append(new[i] * scale * weight + old * (1 - weight))
    return out


def restore(name, url, timeout=120):
    """A file's samples at RESTORE_RATE with the voice rebuilt by Sidon."""
    samples = samples_of(name)
    with tempfile.TemporaryDirectory() as tmp:
        given = os.path.join(tmp, "in.wav")
        g.save_wav(given, samples + [0.0] * MODEL_LAG, RESTORE_RATE)
        reply = request(url, "/v1/tasks/run", {"model": "sidon", "request": {"audio": given}}, timeout)
    said, rate = g.parse_wav(base64.b64decode(json.loads(reply)["audio"]))
    if rate != RESTORE_RATE:
        raise ValueError("restored audio is at %d Hz" % rate)
    return blend(samples, said)


def integrated_loudness(name):
    _, report = ffmpeg("-nostats", "-i", name, "-af", "ebur128=framelog=quiet", "-f", "null", "-")
    found = re.findall(r"\bI:\s+(-?\d+(?:\.\d+)?) LUFS", report)
    return float(found[-1]) if found and float(found[-1]) > -69 else None


def post_path(file):
    return "audio-post" + file[len("audio"):]


def finish(source, target, url):
    """Cleanup, then one gain to LUFS (less where the peak would pass -1 dBFS)."""
    samples = restore(source, url)
    with tempfile.TemporaryDirectory() as tmp:
        scratch = os.path.join(tmp, "level.wav")
        g.save_wav(scratch, samples, RESTORE_RATE)
        level = integrated_loudness(scratch)
    if level is None:  # under one 400 ms block: go by the RMS
        level = g.measure(samples, RESTORE_RATE)["dbfs"]
    peak = max((abs(v) for v in samples), default=0.0)
    if not peak:
        raise ValueError("silent clip")
    gain = min(10 ** ((LUFS - level) / 20), PEAK / peak)
    g.save_wav(target, [v * gain for v in samples], RESTORE_RATE)


# Check

def check(heard=None):
    """A report on every clip in the manifest. heard is {file: transcript}."""
    texts = {c["file"]: c["text"] for c in plan()}
    out, rates, seconds, chars, flagged, done = [], [], 0.0, 0, 0, set()
    for record in read_manifest():
        file = record["file"]
        if file in done:
            continue
        done.add(file)
        found = g.measure(*g.load_wav(g.path(file)))
        seconds, chars = seconds + found["seconds"], chars + record["chars"]
        wrong = g.problems(found, record["chars"])
        if heard and file in heard and file in texts:
            rate = g.match_rate(texts[file], heard[file])
            rates.append(rate)
            if rate < 0.6:
                wrong.append("transcript has %.0f%% of the words" % (100 * rate))
        if wrong:
            flagged += 1
            out.append("%s %s: %s" % (record["id"], file, ", ".join(wrong)))
    if done:
        out.append("%d clips, %.1f h of audio, %.1f characters a second"
                   % (len(done), seconds / 3600, chars / max(seconds, 1)))
    if rates:
        out.append("transcript word match: mean %.1f%%, %d of %d exact"
                   % (100 * sum(rates) / len(rates), sum(r == 1 for r in rates), len(rates)))
    out.append("%d flagged" % flagged)
    return "".join(line + "\n" for line in out)


def selftest():
    cases = {
        "... Well...... I guess": "Well... I guess.",
        "You are NOT going. I'M staying!!!": "You are not going. I'm staying!",
        "WARNING: DANGER AHEAD!": "Warning: Danger ahead!",
        "Wha- what now?!!": "Wha, what now?!",
        "Wait for me -- please - wait": "Wait for me, please, wait.",
        "I was only trying to hel-": "I was only trying to hel...",
        "Noooooooo!": "Nooo!",
        "Press L1/R1 to pick Up/Down.": "Press L one or R one to pick Up or Down.",
        "Pay 1,000,000 G. now": "Pay one million gold. now.",
        "The 100th time, 20 of them": "The one hundredth time, twenty of them.",
        "......": "",
    }
    for given, want in cases.items():
        got = g.spoken(given)
        assert got == want, (given, got, want)
    assert g.match_rate("B-But... there are 2 of them!", "but there are two of them") == 1.0
    assert g.match_rate("one two three four", "one two") == 0.5

    rate = 24000
    tone = lambda seconds: [0.3 * math.sin(i / 8) for i in range(int(rate * seconds))]
    wav = lambda samples: (g.save_wav(name, samples, rate), open(name, "rb").read())[1]
    with tempfile.TemporaryDirectory() as tmp:
        name = os.path.join(tmp, "a.wav")
        read, got = g.parse_wav(wav(tone(1)))
        assert got == rate and len(read) == rate
        takes = [wav([0.0] * rate), wav(tone(20)), wav(tone(2))]
        samples, _, wrong = best_take(lambda n: takes[n], 25)
        assert not wrong and abs(len(samples) / rate - 2) < 0.1

        voices = {"voices": {"v": {"type": "designed"}}, "speakers": {"A": "v"}}
        rows = [{"id": "b", "speaker": "A", "map": "3000", "text": "Later."},
                {"id": "a", "speaker": "A", "map": "2000", "text": "Sooner."},
                {"id": "c", "speaker": "A", "map": None, "text": "......"}]
        clips = plan(voices, rows, stamp=lambda v: "x")
        assert [c["id"] for c in clips] == ["a", "b"]
    original = [0.1] * 4000
    out = blend(original, [0.0] * MODEL_LAG + [0.2] * 4000)
    assert len(out) == 4000 and abs(out[2000] - 0.1) < 1e-6
    print("selftest passed")


def main():
    command = sys.argv[1] if len(sys.argv) > 1 else "plan"
    if command == "selftest":
        selftest()
    elif command == "check":
        print(check(), end="")
    elif command == "plan":
        clips = plan()
        todo = missing(clips)
        chars = sum(len(c["text"]) for c in todo)
        print("%d boxes, %d distinct files, %d to make, %d characters, %d voices; longest %d characters"
              % (len(clips), len({c["file"] for c in clips}), len(todo), chars,
                 len({c["voice"] for c in todo}), max((len(c["text"]) for c in clips), default=0)))
        print("about %.1f h of speech, %.1f h to generate at 36 characters a second"
              % (chars / 15.6 / 3600, chars / 36 / 3600))
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()
