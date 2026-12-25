#!/usr/bin/env python3
"""Regenerate audio_labels.json from an `audio_extract.py --all-audio` run.

    CUDA_VISIBLE_DEVICES= audio_classify.py <out_dir> <cache_dir>

Optional tool: unlike the extractor it needs a venv with faster-whisper, numpy,
torch (CPU) and transformers, plus ffmpeg. Model results are cached by PCM hash,
so an interrupted run resumes where it stopped.
"""

import argparse
import hashlib
import json
import subprocess
import wave
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

LABELS = Path(__file__).with_name("audio_labels.json")
TAGGER = "MIT/ast-finetuned-audioset-10-10-0.4593"
RECOGNIZER = "small.en"

VOCAL = {
    "Speech", "Male speech, man speaking", "Female speech, woman speaking",
    "Child speech, kid speaking", "Conversation", "Narration, monologue",
    "Speech synthesizer", "Shout", "Yell", "Battle cry", "Screaming", "Grunt",
    "Groan", "Gasp", "Sigh", "Laughter", "Crying, sobbing", "Whimper",
    "Chuckle, chortle", "Giggle",
}

# Character banks reviewed by eye on spectrograms (formant tracks = voice).
# Sound numbers that are spoken or shouted; every other one is an effect.
CHARACTER_VOICE = {
    "c01": "404 377 378 379 405 406 408 409 607 410",
    "c02": "434 380 381 382 435 436 437 438 439 608 440",
    "c03": "464 383 384 465 466 468 469 609 470",
    "c04": "494 385 386 387 495 496 498 499 610 500",
    "c05": "645 524 388 389 390 525 526 528 529 611 530",
    "c06": "554 391 392 393 555 556 558 559 612 560",
    "c07": "584 394 395 396 585 586 588 589",
}
# Other clips decided by eye: {clip id: kind}. These win over the models.
REVIEWED = {
    "battle-b0842/02143": "voice",
    "battle-b0842/02144": "voice",
    "battle-b0846/00533": "voice",
    "battle-b0848/00575": "voice",
    "battle-b0856/00876": "voice",
    "battle-b0856/00877": "voice",
    "battle-b0856/00878": "voice",
    "battle-b0856/00880": "voice",
    "battle-b0860/00904": "voice",
    "battle-b0862/00912": "voice",
    "map-2c10/03536": "voice",
    "map-3e10/00709": "voice",
    "map-4020/03340": "voice",
    "map-6430/03523": "voice",
    "map-6880/01803": "voice",
    "map-6880/01805": "voice",
    "map-6880/01808": "voice",
    "map-8000/00139": "voice",
    "stz/0264": "voice",
    "stz/0272": "voice",
    "stz/0334": "voice",
    "stz/0359": "voice",
    "stz/0509": "voice",
    "map-6cf0/00295": "sfx",
    "map-6cf0/00296": "sfx",
    "map-8810/04077": "sfx",
    "map-a410/00219": "sfx",
}

VOCAL_THRESHOLD = 0.3


def pcm_key(path):
    with wave.open(str(path)) as wav:
        return hashlib.sha1(wav.readframes(wav.getnframes())).hexdigest()


def load_audio(path):
    import numpy as np

    raw = subprocess.run(
        ["ffmpeg", "-v", "error", "-i", str(path), "-ac", "1", "-ar", "16000", "-f", "s16le", "-"],
        capture_output=True, check=True,
    ).stdout
    return np.frombuffer(raw, np.int16).astype(np.float32) / 32768


class Cache:
    def __init__(self, path):
        self.path = path
        self.data = {}
        if path.exists():
            for line in path.read_text().splitlines():
                entry = json.loads(line)
                self.data[entry["key"]] = entry["value"]

    def add(self, key, value):
        self.data[key] = value
        with open(self.path, "a") as handle:
            handle.write(json.dumps({"key": key, "value": value}) + "\n")


def run_recognizer(todo, cache):
    """todo: (key, wav path). Stores transcript segments."""
    from faster_whisper import WhisperModel

    model = WhisperModel(RECOGNIZER, device="cpu", compute_type="int8", cpu_threads=2, num_workers=6)

    def one(item):
        key, path = item
        segments, _ = model.transcribe(
            load_audio(path), language="en", beam_size=1, temperature=0.0,
            condition_on_previous_text=False,
        )
        return key, [{"t": s.text, "lp": s.avg_logprob, "ns": s.no_speech_prob} for s in segments]

    with ThreadPoolExecutor(6) as pool:
        for key, value in pool.map(one, todo):
            cache.add(key, value)


def run_tagger(todo, cache):
    """todo: (key, wav path). Stores the top labels of each 10 s window."""
    import numpy as np
    import torch
    from transformers import ASTFeatureExtractor, ASTForAudioClassification

    torch.set_num_threads(8)
    extractor = ASTFeatureExtractor.from_pretrained(TAGGER)
    model = ASTForAudioClassification.from_pretrained(TAGGER).eval()
    for start in range(0, len(todo), 16):
        windows = []
        for key, path in todo[start : start + 16]:
            audio = load_audio(path)
            audio = np.pad(audio, (0, max(0, 16000 - len(audio))))
            for at in range(0, len(audio), 160000):
                if not at or len(audio) - at >= 16000:
                    windows.append((key, audio[at : at + 160000]))
        results = {}
        for first in range(0, len(windows), 16):
            batch = windows[first : first + 16]
            inputs = extractor([w for _, w in batch], sampling_rate=16000, return_tensors="pt")
            with torch.inference_mode():
                scores = torch.sigmoid(model(**inputs).logits).tolist()
            for (key, _), row in zip(batch, scores):
                top = sorted(range(len(row)), key=lambda i: -row[i])[:6]
                results.setdefault(key, []).append(
                    [[model.config.id2label[i], round(row[i], 3)] for i in top]
                )
        for key, value in results.items():
            cache.add(key, value)


def vocal_score(windows):
    """Best score of any human-voice class in any window."""
    return max((p for top in windows for label, p in top if label in VOCAL), default=0.0)


def confident_words(segments):
    return sum(len(s["t"].split()) for s in segments if s["ns"] < 0.5 and s["lp"] > -0.8)


def decide(record, tags, words):
    """(kind, basis) for one record from its model results."""
    clip, entry = record["id"], record["index_entry"]
    source, number = clip.split("/")
    if clip in REVIEWED:
        return REVIEWED[clip], "reviewed by spectrogram"
    character = source.removeprefix("battle-")
    if source.startswith("battle-") and character.startswith("c"):
        spoken = CHARACTER_VOICE["c03" if character == "c03b" else character].split()
        kind = "voice" if str(int(number.split("-")[0])) in spoken else "sfx"
        return kind, "character bank, reviewed by spectrogram"
    vocal = vocal_score(tags)
    evidence = f"AudioSet voice score {vocal:.2f}"
    if words is not None:
        evidence += f", {words} recognised words"
    if entry["type"] == "stz":
        if record["channels"] == 1:
            if vocal < 0.1 and not words and tags[0][0][0] == "Music":
                return "bgm", f"mono jingle without speech; {evidence}"
            return "voice", f"mono dialogue stream; {evidence}"
        if vocal >= VOCAL_THRESHOLD and words >= 5:
            return "voice", f"stereo stream with speech; {evidence}"
        return "bgm", f"stereo stream; {evidence}"
    if entry["type"] == "mov":
        if words >= 3 and vocal >= VOCAL_THRESHOLD:
            return "voice", f"movie track, speech mixed with music and effects; {evidence}"
        return "bgm", f"movie track without speech; {evidence}"
    if entry["slot"] == 0:
        return "sfx", f"system bank; {evidence}"
    if vocal >= VOCAL_THRESHOLD:
        return "voice", evidence
    return "sfx", evidence


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("out", type=Path)
    parser.add_argument("cache", type=Path)
    args = parser.parse_args()
    args.cache.mkdir(parents=True, exist_ok=True)
    records = [json.loads(line) for line in (args.out / "orig" / "index.jsonl").read_text().splitlines()]

    paths = {r["id"]: args.out / r["wav"] for r in records}
    keys = {clip: pcm_key(path) for clip, path in paths.items()}
    tags = Cache(args.cache / "tags.jsonl")
    words = Cache(args.cache / "words.jsonl")
    todo = {keys[c]: paths[c] for c in keys if keys[c] not in tags.data}
    run_tagger(list(todo.items()), tags)
    # Words only matter for streams and movies; bank clips are too short.
    spoken = [r["id"] for r in records if r["index_entry"]["type"] != "seb"]
    todo = {keys[c]: paths[c] for c in spoken if keys[c] not in words.data}
    if todo:
        run_recognizer(list(todo.items()), words)

    labels = {}
    for r in records:
        key = keys[r["id"]]
        count = confident_words(words.data[key]) if key in words.data else None
        labels[r["id"]] = decide(r, tags.data[key], count)
    LABELS.write_text(
        "{\n" + ",\n".join(f"{json.dumps(k)}: {json.dumps(v)}" for k, v in sorted(labels.items())) + "\n}\n"
    )
    print(f"wrote {len(labels)} labels to {LABELS}")


if __name__ == "__main__":
    main()
