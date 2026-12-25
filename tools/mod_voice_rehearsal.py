#!/usr/bin/env python3
"""The generated clips in the game: are the ones that play the right ones?
Runs on the build machine itself, after make check:

    tools/remote.sh --host make voice-rehearsal [MAPS="2000 2010"]

Builds a pack from what the generation job has finished, boots each map, opens
its messages that have the most clips (their pages advancing by themselves,
each held for its clip), cuts what was recorded at each clip the mod started,
transcribes that on the CPU, and compares it with the text of the box on
screen. A clip matches when, of all the map's boxes, its box's text is the most
like what was heard. Everything written is made from game data and stays in
<voice>/pack/rehearsal.
"""

import collections
import difflib
import json
import os
import re
import sys
from pathlib import Path

import numpy as np

import mod_voice_scenes as s
import mod_voice_test as t
import pack_build

g = t.g
WORK = Path(g.VOICE) / "pack/rehearsal"
MAPS = ["2000", "2010"]  # the start of the game
MESSAGES_A_MAP = 6
# faster-whisper is in this environment, not the system's
WHISPER = Path(os.environ.get("WHISPER_PYTHON") or Path.home() / "grandia2/work/venv/bin/python")
TRANSCRIBE = """
import json, sys, wave
import numpy as np
from faster_whisper import WhisperModel
def load(name):
    with wave.open(name) as w:
        x = np.frombuffer(w.readframes(w.getnframes()), "<i2").astype(np.float32) / 32768
        n = int(len(x) * 16000 / w.getframerate())
        return np.interp(np.arange(n) * w.getframerate() / 16000, np.arange(len(x)), x).astype(np.float32)
model = WhisperModel("small.en", device="cpu", compute_type="int8", cpu_threads=8)
for name in sys.argv[1:]:
    segments, _ = model.transcribe(load(name), language="en", beam_size=5, condition_on_previous_text=False)
    print(json.dumps(" ".join(x.text for x in segments)))
"""


class Generated(s.World):
    """The scenes' world with the generated clips for its pack."""

    def make_pack(self):
        WORK.mkdir(parents=True, exist_ok=True)
        t.run(sys.executable, "-B", "tools/voice/pack_build.py", "--out", WORK, "--clips", "gen")
        self.clips = pack_build.from_generation()
        manifest = g.read_jsonl(str(WORK / "script/manifest.jsonl"))
        self.boxes = {r["id"]: r for r in manifest if pack_build.place(r)}
        self.refs, self.length = {}, {}
        for ident in self.boxes:
            if ident in self.clips:
                self.refs[ident] = t.reference(self.clips[ident])
                self.length[ident] = len(self.refs[ident]) / t.RATE

    def messages(self, map_name):
        """The map's messages with the most clips, choices left out (they
        would wait for an answer)."""
        count, choices = collections.Counter(), set()
        for r in self.boxes.values():
            if r["map"] != map_name:
                continue
            for message in r.get("msg_ids", []):
                count[message] += r["id"] in self.refs
                if r.get("choices"):
                    choices.add(message)
        ordinary = [m for m, n in count.most_common() if n and m not in choices and m >= 0x2000]
        return ordinary[:MESSAGES_A_MAP]


def words(text):
    return re.sub(r"[^a-z0-9 ]", "", text.lower()).split()


def likeness(a, b):
    return difflib.SequenceMatcher(None, " ".join(words(a)), " ".join(words(b))).ratio()


def rehearse(world, map_name):
    """[(box, what was heard of its clip, correlation)] of one map."""
    messages = world.messages(map_name)
    if not messages:
        print(f"  no clips for map {map_name} yet")
        return []
    print("  messages", " ".join(f"{m:x}" for m in messages))
    steps = ["wait 14", "audio 1", "press cross", "audio 2"]
    for message in messages:
        # a message the story's flags leave empty ends at once
        # a press now and then lets through a page that does wait for one
        steps += [world.poke("voiceAuto", 1), "audio 0.3", world.poke("voiceRequest", message), "audio 12",
                  "pressuntil cross 236cc0 ffff 12 300", "audio 1"]
    run = world.boot("rehearsal-" + map_name, map_name, steps + world.dump(), timeout=1500)
    if not run.complete:
        return []
    started = [x for x in run.starts(map_name) if x[1] and x[1]["id"] in world.refs]
    found = []
    for event, box, _ in started:
        ref = world.refs[box["id"]]
        head = ref[int(np.argmax(np.abs(ref) > 0.05)):][:int(1.5 * t.RATE)]
        score, at = t.find(run.audio, head)
        found.append((score, at / t.RATE - event["blank"] / t.FRAMES))
    if not found:
        return []
    # the recording's clock against the game's, from the clips found clearly
    lag = float(np.median([x[1] for x in sorted(found, reverse=True)[:max(1, len(found) // 2)]]))
    out = []
    for i, ((event, box, stop), (score, _)) in enumerate(zip(started, found)):
        begin = event["blank"] / t.FRAMES + lag
        length = world.length[box["id"]]
        if stop:
            length = min(length, s.seconds(event, stop))
        part = run.audio[max(0, int((begin - 0.2) * t.RATE)):int((begin + length + 0.2) * t.RATE)]
        name = WORK / f"heard-{map_name}-{i}.wav"
        g.save_wav(str(name), part.tolist(), t.RATE)
        out.append((box, name, score))
    return out


def main():
    maps = sys.argv[1:] or MAPS
    s.WORK = WORK
    world = Generated()
    heard = []
    for map_name in maps:
        print(f"== map {map_name}")
        heard += rehearse(world, map_name)
    if not heard:
        sys.exit("no clip was played: has the generation job made these maps' yet?")
    done = t.subprocess.run([str(WHISPER), "-c", TRANSCRIBE] + [str(x[1]) for x in heard],
                            capture_output=True, text=True)
    if done.returncode:
        sys.exit("transcribing failed:\n" + done.stderr[-2000:])
    texts = [json.loads(line) for line in done.stdout.splitlines()]
    rows, right = [], 0
    for (box, name, score), text in zip(heard, texts):
        others = [r for r in world.boxes.values() if r["map"] == box["map"]]
        own = likeness(text, box["text"])
        best = max(likeness(text, r["text"]) for r in others)
        match = own >= best and own >= 0.4
        right += match
        rows.append({"id": box["id"], "text": box["text"], "heard": text, "likeness": round(own, 2),
                     "correlation": round(score, 2), "match": match})
    g.write_atomic(str(WORK / "rehearsal.jsonl"), "".join(json.dumps(r) + "\n" for r in rows))
    scores = sorted(r["likeness"] for r in rows)
    print(f"{right} of {len(rows)} clips played were their box's (median likeness of the transcript "
          f"{scores[len(scores) // 2]}); {WORK / 'rehearsal.jsonl'}")
    for r in rows:
        if not r["match"]:
            words_ = len(words(r["text"]))
            print(f"  not matched: {r['id']} ({words_} words, likeness {r['likeness']}, "
                  f"correlation {r['correlation']})")


if __name__ == "__main__":
    main()
