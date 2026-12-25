#!/usr/bin/env python3
"""Hear the voice mod work in the emulator (docs/voice-mod.md). Runs on the
build machine itself, after make check:

    tools/remote.sh --host make voice-test

It builds the mod with its test hooks, and a pack with known clips: a recorded
line of the game, coded again by the pack's encoder, on the box the debug disc
opens in the start map, and three made-up tone sequences on the first three
pages of one of that map's messages, keyed by their script ids. Three runs,
each recording what the emulator plays:

  voiced   every clip must be heard, begin when its page appears and end when
           the page is dismissed
  plain    the unmodified game with the same pack: no clip may be heard
  nopack   the mod without a pack: the game must run as usual

Needs numpy. Everything it writes is game data or made from it, and stays in
<voice>/pack/test and the boot test's directory.
"""

import json
import os
import shutil
import subprocess
import sys
import wave
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools/voice"))
import gen_common as g  # noqa: E402

RATE = 48000
FRAMES = 59.94
WORK = Path(g.VOICE) / "pack/test"
OUTPUT = Path.home() / "grandia2/work/isotest/out"
MAP = "2000"
MESSAGE = 0x4002
# the start map's first box, whose text is not in the script's manifest: its
# message starts at 0xB8F0 and its text is first laid out at 0xB8FE
DEBUG_BOX = [0xB8F0, 0xB8FE]
# fields of voiceStatus (src/mod/field/voice.c)
CLIP, PLAYING, STARTS, STOPS, STARTED, STOPPED, ERROR = range(3, 10)

failures = []


def check(ok, what):
    print(("  ok   " if ok else "  FAIL ") + what)
    if not ok:
        failures.append(what)


def run(*command):
    subprocess.run([str(c) for c in command], cwd=ROOT, check=True)


def symbols(program="field"):
    out = subprocess.run(["tools/docker.sh", "mips-linux-gnu-nm", f"build/mod/{program}.mod.elf"],
                         cwd=ROOT, check=True, capture_output=True, text=True).stdout
    return {f[2]: int(f[0], 16) for f in (line.split() for line in out.splitlines()) if len(f) == 3}


def tones(path, seed, seconds=8.0):
    """A tune no other seed's correlates with."""
    rng = np.random.default_rng(seed)
    rate, note = 22050, 0.17
    parts = []
    for _ in range(int(seconds / note)):
        t = np.arange(int(rate * note)) / rate
        f = rng.uniform(300, 2500)
        parts.append(0.45 * np.sin(2 * np.pi * f * t) * np.minimum(1, np.minimum(t, note - t) / 0.01))
    g.save_wav(str(path), np.concatenate(parts).tolist(), rate)


def make_clips():
    """The test pack; returns {name: WAV}."""
    shutil.rmtree(WORK / "clips", ignore_errors=True)
    (WORK / "clips").mkdir(parents=True)
    clips = {"recorded": WORK / "clips/recorded.wav"}
    # the first recorded line long enough to be cut off by a dismissal
    recorded = next(p for p in sorted((Path(g.VOICE) / "orig/stz").glob("*.wav"))
                    if 6 * 44100 < p.stat().st_size < 10 * 44100)
    shutil.copy(recorded, clips["recorded"])
    for i in range(3):
        clips[f"tones{i}"] = WORK / f"clips/tones{i}.wav"
        tones(clips[f"tones{i}"], 100 + i)

    run(sys.executable, "-B", "tools/voice/pack_build.py", "--out", WORK, "--clips", "/dev/null")
    manifest = g.read_jsonl(str(WORK / "script/manifest.jsonl"))
    pages = sorted((r for r in manifest if r.get("map") == MAP and MESSAGE in r.get("msg_ids", [])),
                   key=lambda r: r["span"])[:3]
    rows = [{"id": "test/debug-box", "file": "clips/recorded.wav", "map": MAP, "span": DEBUG_BOX}]
    rows += [{"id": r["id"], "file": f"clips/tones{i}.wav"} for i, r in enumerate(pages)]
    g.write_atomic(str(WORK / "clips.jsonl"), "".join(json.dumps(r) + "\n" for r in rows))
    run(sys.executable, "-B", "tools/voice/pack_build.py", "--out", WORK, "--clips", WORK / "clips.jsonl")
    print("keyed to", ", ".join(r["id"] for r in pages))
    return clips


def image(name, build, pack):
    files = WORK / ("files-" + name)
    shutil.rmtree(files, ignore_errors=True)
    run(sys.executable, "tools/debug_disc.py", files)
    if pack:
        os.link(WORK / "VOICE.PAK", files / "VOICE.PAK")
    iso = ROOT / f"iso/voice-{name}.iso"
    run("make", "iso", f"BUILDDIR={build}", f"FILES={files}", f"ISO_OUT={iso}")
    return iso


def boot(name, iso, steps):
    command = ["tools/boot_test.sh", "--name", "voice-" + name, "--audio", "--steps", "; ".join(steps), iso]
    status = subprocess.run([str(c) for c in command], cwd=ROOT).returncode
    check(status == 0, f"the {name} run reached every step")
    out = OUTPUT / ("voice-" + name)
    audio = np.fromfile(out / "audio.raw", dtype="<f4")
    audio = audio[:len(audio) // 2 * 2].reshape(-1, 2).mean(axis=1).astype(np.float64)
    marks, peeks = {}, []
    if (out / "marks.txt").exists():
        marks = {a: int(b) / RATE for a, b in (x.split() for x in (out / "marks.txt").read_text().split("\n") if x)}
    if (out / "peek.txt").exists():
        peeks = [np.frombuffer(bytes.fromhex(x.split()[1]), "<u4") for x in (out / "peek.txt").read_text().split("\n") if x]
    return audio, marks, peeks


def reference(path):
    """A clip at the emulator's rate."""
    with wave.open(str(path)) as w:
        x = np.frombuffer(w.readframes(w.getnframes()), "<i2").astype(np.float64) / 32768
        rate = w.getframerate()
    n = int(len(x) * RATE / rate)
    return np.interp(np.arange(n) * rate / RATE, np.arange(len(x)), x)


def find(audio, template):
    """(best normalized cross-correlation, its sample) of template in audio."""
    n, m = len(audio), len(template)
    if n < m:
        return 0.0, 0
    size = 1 << (n + m).bit_length()
    product = np.fft.irfft(np.fft.rfft(audio, size) * np.conj(np.fft.rfft(template, size)), size)[:n - m + 1]
    energy = np.concatenate(([0], np.cumsum(audio * audio)))
    local = np.sqrt(np.maximum(energy[m:] - energy[:-m], 1e-9))
    score = product / (local * np.linalg.norm(template))
    score[local < 0.02 * np.linalg.norm(template)] = 0  # near silence
    at = int(np.argmax(score))
    return float(score[at]), at


def locate(audio, clip):
    """(correlation, second the clip began, seconds of it heard)."""
    loud = int(np.argmax(np.abs(clip) > 0.05))
    head = clip[loud:loud + int(1.2 * RATE)]
    best, at = find(audio, head)
    start = at - loud
    # the last quarter second of it that can be found where it should be
    window, heard = RATE // 4, 0
    levels = [np.linalg.norm(clip[o:o + window]) for o in range(loud, len(clip) - window, window)]
    audible = 0.3 * np.median([x for x in levels if x > 0.01 * np.sqrt(window)])
    for offset, level in zip(range(loud, len(clip) - window, window), levels):
        if level < audible:
            continue  # a pause in the clip says nothing
        first = max(0, start + offset - 48)
        part = audio[first:start + offset + window + 48]
        if len(part) >= window and find(part, clip[offset:offset + window])[0] > 0.4:
            heard = offset + window
    return best, start / RATE, heard / RATE


def address(value):
    return int(value).to_bytes(4, "little").hex()


def main():
    print("building")
    run("tools/docker.sh", "make", "-j16", "mod", "MOD=MOD_VOICE MOD_VOICE_TEST")
    symbol = symbols()
    status, request = symbol["voiceStatus"], symbol["voiceRequest"]
    clips = make_clips()
    refs = {name: reference(path) for name, path in clips.items()}

    def started(n):
        return f"awaitmem {status + 4 * STARTS:x} {address(n)} 30"

    peek = f"peek {status:x} 40"
    # the first box opens while the map comes in: note when, then look
    # peeked twice a clip: while it plays, and after its page is dismissed
    steps = [started(1), "mark open", "expect field 60", "audio 2", peek, "press cross",
             "audio 2", peek, f"poke {request:x} {address(MESSAGE)}"]
    for i in range(3):
        steps += [started(2 + i), f"mark page{i}", "audio 3", peek, "press cross", "audio 0.3", peek]
    steps += ["audio 2", "mark end"]

    print("voiced run")
    audio, marks, peeks = boot("voiced", image("voiced", "build/mod", True), steps)
    ran = len(peeks) == 8 and "end" in marks
    check(ran, "the voiced run recorded its state")
    if ran:
        check(peeks[-1][ERROR] == 0, "sdPrepare never failed")
        check(peeks[-1][STARTS] == 4 and peeks[-1][STOPS] == 4 and peeks[-1][PLAYING] == 0,
              f"four clips started and were stopped ({peeks[-1][STARTS]} and {peeks[-1][STOPS]})")
    began = []
    names = ["recorded"] + [f"tones{i}" for i in range(3)]
    for i, name in enumerate(names if ran else []):
        score, at, heard = locate(audio, refs[name])
        length = len(refs[name]) / RATE
        # the mod's own times for this clip, in video frames
        start, stop = int(peeks[2 * i][STARTED]), int(peeks[2 * i + 1][STOPPED])
        played = (stop - start) / FRAMES
        began.append((at, start / FRAMES))
        shown = marks["open" if i == 0 else f"page{i - 1}"]
        print(f"  {name}: correlation {score:.2f}; begins at {at:.2f} s of sound (page seen at {shown:.2f} s); "
              f"heard {heard:.2f} of {length:.2f} s; the mod stopped it {played:.2f} s after starting it")
        check(score > 0.45, f"{name} is heard")
        check(-1.5 < at - shown < 0.7, f"{name} begins as its page appears")
        check(played < length - 0.5, f"{name} was still playing when its page was dismissed")
        # a quiet stretch of the recorded line cannot be told from the music, so
        # how far it was heard says less than it does of the tones
        check((2.5 if name == "recorded" else played - 0.9) < heard < played + 0.15,
              f"{name} ends when its page is dismissed")
    for i in range(1, len(began)):
        sound, frames = began[i][0] - began[0][0], began[i][1] - began[0][1]
        check(abs(sound - frames) < 0.25,
              f"{names[i]} is {sound:.2f} s of sound after the first clip, {frames:.2f} s of game after it")

    print("plain run (mod off)")
    plain, _, _ = boot("plain", image("plain", "build", True),
                       ["expect field 60", "audio 2.5", "press cross", "audio 8"])
    for name, ref in refs.items():
        head = ref[int(np.argmax(np.abs(ref) > 0.05)):][:int(1.2 * RATE)]
        score = find(plain, head)[0]
        check(score < 0.3, f"{name} is not heard without the mod (correlation {score:.2f})")

    print("run without a pack")
    _, _, peeks = boot("nopack", image("nopack", "build/mod", False),
                       ["expect field 60", "audio 1", "press cross", "audio 1",
                        f"poke {request:x} {address(MESSAGE)}", "audio 3", "press cross", "audio 2", peek,
                        f"peek {symbol['voiceLayoutCount']:x} 4"])
    check(len(peeks) == 2 and peeks[0][STARTS] == 0 and peeks[1][0] > 8,
          "messages are laid out and nothing is played")

    if failures:
        sys.exit(f"{len(failures)} checks failed")
    print("voice test passed")


if __name__ == "__main__":
    main()
