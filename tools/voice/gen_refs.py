#!/usr/bin/env python3
"""Cut a cloning reference out of the game's own recordings for every speaker
who has recorded lines. CPU only.

    gen_refs.py

Writes, under <voice>/gen/: refsrc/ (decoded streams), cuts/ (one trimmed WAV
per recorded box), refs/<speaker>.wav and refs.json, which records each
reference's transcript, the boxes it was made of, why cuts were rejected, how
quiet the streams are between words, and the speaker-similarity calibration.

A box's window in its stream runs from the script's wait to the next one, so
each cut is checked three ways: its silence is trimmed, what a recogniser
hears must be the box's text, and its speaker vector must agree with the
speaker's other cuts.
"""

import collections
import difflib
import json
import math
import os
import re
import statistics
import struct
import subprocess
import sys

import audio_adpcm
import audio_formats_io as formats
import gen_common as g

# The reference window. BreezeTTS 2 publishes no length, only "clean, non-looping
# speech with minimal background noise" and the exact transcript. The bounds are
# podpipes' (internal/web/recordings.go): the model needs 3 s, takes up to 60 s,
# does best under about 20 s and narrates more slowly from a longer clip. No
# reference leaves LEAST..MOST_EVER; which length inside it is used is measured
# by the trial (gen_run.py) from the variants built here.
LEAST, MOST_EVER = 3.0, 20.0
# name: (seconds aimed at, most, least for the variant to be worth having)
VARIANTS = {"short": (4.5, 6.0, LEAST), "target": (11.0, 14.0, LEAST),
            "long": (18.0, MOST_EVER, 15.0)}
WINDOW_SOURCE = ("podpipes internal/web/recordings.go (3 s minimum, best under 20 s); "
                 "length within it chosen by the trial's A/B")
JOIN = 0.35  # silence between the lines of a reference
LEVEL = -21.0  # dBFS each line of a reference is brought to
ENOUGH = 8.0  # seconds up to which atypical lines may make up a reference
MEDIAN_LINES = 6  # fewer lines than this have no usual voice to stray from
CLIP_RATE = 24000  # the rate the speech model works at
NOT_A_VOICE = ("skip", "extra/monster-growl")


def python():
    """The interpreter gen_probe.py runs under, or None."""
    for name in (os.environ.get("GEN_PYTHON"),
                 os.path.expanduser("~/grandia2/work/venv/bin/python")):
        if name and os.path.exists(name):
            return name
    return None


def probe(**request):
    """gen_probe's measurements, or None where they cannot be made."""
    if not python():
        return None
    g.write_json(g.path("probe", "request.json"), request)
    env = dict(os.environ, HF_HOME=g.path("hf"))
    script = os.path.join(os.path.dirname(os.path.abspath(__file__)), "gen_probe.py")
    try:
        subprocess.run([python(), "-B", script, g.path("probe", "request.json"),
                        g.path("probe", "result.json")], check=True, env=env)
    except (OSError, subprocess.CalledProcessError) as problem:
        print("probe failed:", problem, file=sys.stderr)
        return None
    return g.read_json(g.path("probe", "result.json"))


def dot(a, b):
    return sum(x * y for x, y in zip(a, b))


def centroid(vectors):
    mean = [sum(column) for column in zip(*vectors)]
    size = math.sqrt(dot(mean, mean)) or 1.0
    return [v / size for v in mean]


# Cutting

def stream_index():
    """{stream number: position in STZ.IDX}."""
    with open(os.path.join(g.DISC, "STZ.IDX"), "rb") as fh:
        data = fh.read()
    out = {}
    for index, (word,) in enumerate(struct.iter_unpack("<I", data)):
        if word == 0xFFFFFFFF:
            break
        out[word >> 20 & 0x7FF] = index
    return out


def decode_streams(numbers):
    """{stream number: (path, index)} of the streams, decoded into refsrc/."""
    index = stream_index()
    listed = {s.index: s for s in formats.read_streams(g.DISC)}
    out = {}
    for number in sorted(numbers):
        stream = listed[index[number]]
        name = g.path("refsrc", "stz", "%04d.wav" % stream.index)
        if not os.path.exists(name):
            os.makedirs(os.path.dirname(name), exist_ok=True)
            audio_adpcm.write_wav(name + ".part", formats.stream_pcm(g.DISC, stream),
                                  stream.rate, stream.channels)
            os.replace(name + ".part", name)
        out[number] = (name, stream.index)
    return out


def islands(levels, threshold, gap):
    """[(first, last frame)] of the sound, joined across pauses under gap frames."""
    out = []
    for i, level in enumerate(levels):
        if level <= threshold:
            continue
        if out and i - out[-1][1] <= gap:
            out[-1][1] = i
        else:
            out.append([i, i])
    return out


def trim_cut(samples, rate):
    """The speech of a box's window: silence off both ends, a neighbour's sliver
    at an edge dropped, long pauses shortened."""
    levels = g.frame_levels(samples, rate)
    if not levels:
        return []
    threshold = max(g.percentile(levels, 0.95) - 35, -55)
    found = islands(levels, threshold, int(0.25 / g.FRAME))
    sliver, apart = int(0.3 / g.FRAME), int(0.3 / g.FRAME)
    if len(found) > 1 and found[0][0] <= 5 and found[0][1] - found[0][0] < sliver \
            and found[1][0] - found[0][1] > apart:
        found = found[1:]
    if len(found) > 1 and found[-1][1] >= len(levels) - 6 and found[-1][1] - found[-1][0] < sliver \
            and found[-1][0] - found[-2][1] > apart:
        found = found[:-1]
    step, margin = int(rate * g.FRAME), int(rate * 0.08)
    out = []
    for first, last in found:
        start, end = max(0, first * step - margin), min(len(samples), (last + 1) * step + margin)
        if out:
            out.extend([0.0] * int(rate * 0.25))  # pauses inside a line, evened
        out.extend(samples[start:end])
    fade = min(int(rate * 0.01), len(out) // 2)
    for i in range(fade):
        out[i] *= i / fade
        out[-1 - i] *= i / fade
    return out


def pitch(samples, rate):
    """Median fundamental of the voiced frames in Hz, or None: autocorrelation
    on the signal thinned to about 5.5 kHz."""
    step = max(1, round(rate / 5512))
    thin = [sum(samples[i:i + step]) / step for i in range(0, len(samples) - step + 1, step)]
    fs = rate / step
    size, low, high = int(fs * 0.04), int(fs / 420), int(fs / 60)
    loud = math.sqrt(sum(v * v for v in thin) / max(1, len(thin)))
    found = []
    for start in range(0, len(thin) - size - high, size):
        frame = thin[start:start + size + high]
        head = frame[:size]
        energy = sum(v * v for v in head)
        if energy < size * (loud * 0.5) ** 2:
            continue
        scores = []
        for lag in range(low, high):
            tail = frame[lag:lag + size]
            norm = math.sqrt(energy * sum(v * v for v in tail))
            scores.append(sum(a * b for a, b in zip(head, tail)) / norm if norm else 0.0)
        best = max(scores)
        if best > 0.6:  # the first lag nearly as good as the best: not an octave down
            found.append(fs / (low + next(i for i, v in enumerate(scores) if v > 0.9 * best)))
    return statistics.median(found) if found else None


def recorded_boxes():
    rows = g.read_jsonl(os.path.join(g.VOICE, "cast", "script.jsonl"))
    return [r for r in rows if r.get("voiced") and r["speaker"] not in NOT_A_VOICE]


def cut_all(rows, streams):
    cuts, loaded = [], {}
    for row in rows:
        voiced = row["voiced"]
        name, index = streams[voiced["stream"]]
        if name not in loaded:
            loaded = {name: g.load_wav(name)}
        samples, rate = loaded[name]
        end = voiced["end"] if voiced["end"] and voiced["end"] > voiced["start"] else len(samples) / rate
        part = trim_cut(samples[int(voiced["start"] * rate):int(end * rate)], rate)
        cut = {"id": row["id"], "speaker": row["speaker"], "stream": voiced["stream"], "idx": index,
               "window": [voiced["start"], round(end, 2)], "text": row["text"],
               "cues": row.get("cues"), "thought": row.get("thought"),
               "file": g.path("cuts", g.digest(row["id"])[:16] + ".wav")}
        if part:
            g.save_wav(cut["file"], part, rate)
            cut.update(g.measure(part, rate))
            cut["pitch"] = pitch(part, rate)
            cut["floor"] = g.percentile(g.frame_levels(part, rate), 0.05)
        cuts.append(cut)
    return cuts


def stream_floors(streams):
    """How quiet each stream is between words, against how loud its words are."""
    out = []
    for number, (name, _) in sorted(streams.items()):
        levels = g.frame_levels(*g.load_wav(name))
        out.append({"stream": number, "floor": round(g.percentile(levels, 0.05), 1),
                    "speech": round(g.percentile(levels, 0.95), 1)})
    return out


# Choosing

def agreement(text, heard):
    """The lower of the share of the text heard and the share of what was heard
    that is in the text: a neighbour's words count against a cut. Dialect is
    spelled as it sounds in the script and properly by the recogniser, so close
    spelling letter for letter counts too."""
    letters = lambda t: "".join(g.words(t))
    spelled = difflib.SequenceMatcher(None, letters(text), letters(heard), autojunk=False).ratio()
    return max(min(g.match_rate(text, heard), g.match_rate(heard, text)), spelled)


def reject(cut):
    """Why a cut cannot be in a reference, or None."""
    if "seconds" not in cut:
        return "silent"
    if cut["seconds"] < 1.0:
        return "under 1 s"
    if cut["dbfs"] < -38:
        return "very quiet"
    if cut["clipped"] > 0.005:
        return "clipped"
    spoken = g.spoken(cut["text"])
    if not spoken or not 5 <= len(spoken) / cut["seconds"] <= 26:
        return "length does not fit the text"
    if "match" in cut and cut["match"] < 0.75:
        return "heard words differ from the text"
    if cut["cues"]:
        return "has a sigh, laugh or other noise"
    if cut["thought"]:
        return "a thought, not spoken aloud"
    if cut.get("music", 0) > 0.3:
        return "music under the voice"
    return None


def usual(cuts):
    """A speaker's own medians: what their normal speaking voice measures."""
    pitches = [c["pitch"] for c in cuts if c.get("pitch")]
    return {"lines": len(cuts),
            "dbfs": statistics.median(c["dbfs"] for c in cuts),
            "pitch": statistics.median(pitches) if pitches else None,
            "pace": statistics.median(len(c["text"]) / c["seconds"] for c in cuts)}


def shouted(text):
    return (text.count("!") > 1 or re.search(r"\b[A-Z]{3,}\b", text) is not None
            or re.search(r"([A-Za-z])\1\1", text) is not None)


def atypical(cut, normal):
    """Why a clean line is not the speaker's ordinary voice, or None. With only a
    few lines there is no ordinary to compare with."""
    if normal["lines"] < MEDIAN_LINES:
        return None
    if abs(cut["dbfs"] - normal["dbfs"]) > 6:
        return "much louder or quieter than usual"
    if normal["pitch"] and cut.get("pitch") and not 0.8 <= cut["pitch"] / normal["pitch"] <= 1.25:
        return "pitched far from usual"
    if not 0.65 <= len(cut["text"]) / cut["seconds"] / normal["pace"] <= 1.5:
        return "much faster or slower than usual"
    if shouted(cut["text"]):
        return "shouted or drawn out"
    return None


def score(cut, normal):
    """Higher is a better line to clone from: clearly heard, sounding like the
    speaker, near their median energy, pitch and pace, and one long phrase."""
    out = 2.0 * cut.get("match", 0.8) + 3.0 * cut.get("similarity", 0.7)
    out -= abs(cut["dbfs"] - normal["dbfs"]) / 8
    if normal["pitch"] and cut.get("pitch"):
        out -= 2 * abs(math.log2(cut["pitch"] / normal["pitch"]))
    out -= abs(len(cut["text"]) / cut["seconds"] - normal["pace"]) / 12
    out -= 0.2 * (cut["text"].count("!") + cut["text"].count("...") + cut["text"].count("?"))
    out += min(cut["seconds"], 8) / 10  # fewer, longer lines over a patchwork
    return out


def choose(cuts, normal, target, most):
    """The lines of one reference, in script order. Atypical lines are taken only
    while the typical ones do not reach ENOUGH."""
    chosen, total = [], 0.0
    ranked = sorted(cuts, key=lambda c: (atypical(c, normal) is not None, -score(c, normal)))
    for cut in ranked:
        if total >= target or (total >= ENOUGH and atypical(cut, normal)):
            break
        length = cut["seconds"] + (JOIN if chosen else 0)
        if total + length > most:
            continue
        chosen.append(cut)
        total += length
    return sorted(chosen, key=lambda c: c["id"])


def assemble(chosen):
    samples, rate = [], None
    for cut in chosen:
        part, rate = g.load_wav(cut["file"])
        rms = math.sqrt(sum(v * v for v in part) / len(part))
        gain = min(10 ** (LEVEL / 20) / rms, 0.95 / max(abs(v) for v in part))
        if samples:
            samples.extend([0.0] * int(rate * JOIN))
        samples.extend(v * gain for v in part)
    return samples, rate


def build_reference(chosen, name):
    """Write the reference and describe it."""
    samples, rate = assemble(chosen)
    seconds = len(samples) / rate
    if not LEAST <= seconds <= MOST_EVER:
        return None
    g.save_wav(name + ".native.wav", samples, rate)
    subprocess.run(["ffmpeg", "-v", "error", "-nostdin", "-y", "-i", name + ".native.wav",
                    "-ar", str(CLIP_RATE), "-ac", "1", "-c:a", "pcm_s16le", "-f", "wav", name], check=True)
    os.remove(name + ".native.wav")
    normal = usual(chosen)
    return {"file": name, "seconds": round(seconds, 2), "rate": CLIP_RATE,
            "text": " ".join(g.spoken(c["text"]) for c in chosen),
            "median_pitch_hz": round(normal["pitch"]) if normal["pitch"] else None,
            "segments": [{k: c[k] for k in ("id", "stream", "idx", "window", "seconds", "match",
                                            "similarity", "music", "pitch", "dbfs", "floor", "heard") if k in c}
                         for c in chosen]}


def calibrate(speakers):
    """What speaker similarity means here: each recorded line against its own
    speaker's other lines, and against every other speaker."""
    own, other = [], []
    centres = {s: centroid([c["vector"] for c in cuts]) for s, cuts in speakers.items() if len(cuts) >= 3}
    for speaker, cuts in speakers.items():
        for cut in cuts:
            rest = [c["vector"] for c in cuts if c is not cut]
            if speaker in centres and rest:
                own.append(dot(cut["vector"], centroid(rest)))
            other += [dot(cut["vector"], v) for s, v in centres.items()
                      if s.split("/")[0] != speaker.split("/")[0]]
    if not own or not other:
        return None
    hits = []
    for speaker, cuts in speakers.items():
        for cut in cuts:
            if speaker not in centres:
                continue
            rest = [c["vector"] for c in cuts if c is not cut]
            near = dict(centres, **{speaker: centroid(rest)})
            best = max(near, key=lambda s: dot(cut["vector"], near[s]))
            hits.append(best.split("/")[0] == speaker.split("/")[0])
    return {"own_nearest_share": round(sum(hits) / len(hits), 3),
            "own_median": round(statistics.median(own), 3), "own_p10": round(g.percentile(own, 0.1), 3),
            "other_median": round(statistics.median(other), 3), "other_p90": round(g.percentile(other, 0.9), 3),
            "centroids": {s: [round(v, 5) for v in c] for s, c in centres.items()}}


def main():
    rows = recorded_boxes()
    print(len(rows), "recorded boxes", flush=True)
    streams = decode_streams({r["voiced"]["stream"] for r in rows})
    print(len(streams), "streams decoded", flush=True)
    cuts = cut_all(rows, streams)
    floors = stream_floors(streams)

    files = [c["file"] for c in cuts if "seconds" in c]
    found = probe(asr=files, embed=files, tags=files)
    if found:
        for cut in cuts:
            if "seconds" not in cut:
                continue
            cut["heard"] = found["asr"][cut["file"]]
            cut["match"] = round(agreement(cut["text"], cut["heard"]), 3)
            cut["vector"] = found["embed"][cut["file"]]
            cut["music"] = found["tags"][cut["file"]]["music"]

    speakers = collections.defaultdict(list)
    for cut in cuts:
        speakers[cut["speaker"]].append(cut)
    refs, clean = {}, {}
    for speaker, mine in sorted(speakers.items()):
        rejected = collections.Counter()
        good = []
        for cut in mine:
            why = reject(cut)
            if why:
                rejected[why] += 1
            else:
                good.append(cut)
        if found and len(good) >= 3:  # drop the cuts that sound like someone else
            for _ in range(2):
                for cut in good:
                    rest = [c["vector"] for c in good if c is not cut]
                    cut["similarity"] = round(dot(cut["vector"], centroid(rest)), 3)
                middle = statistics.median(c["similarity"] for c in good)
                odd = [c for c in good if c["similarity"] < middle - 0.2]
                rejected["unlike the speaker's other lines"] += len(odd)
                good = [c for c in good if c not in odd]
                if len(good) < 3:
                    break
        if found:
            clean[speaker] = good
        usable = sum(c["seconds"] for c in good)
        entry = {"recorded_lines": len(mine), "usable_lines": len(good), "usable_seconds": round(usable, 1),
                 "rejected": dict(+rejected)}
        main_ref = None
        if good:
            normal = usual(good)
            entry["usual"] = {k: round(v, 1) if v else v for k, v in normal.items()}
            entry["atypical"] = dict(collections.Counter(filter(None, (atypical(c, normal) for c in good))))
            variants, used = {}, []
            for kind, (target, most, least) in VARIANTS.items():
                chosen = choose(good, normal, target, most)
                if sum(c["seconds"] for c in chosen) + JOIN * max(0, len(chosen) - 1) < least:
                    continue
                suffix = "" if kind == "target" else "." + kind
                made = build_reference(chosen, g.path("refs", g.slug(speaker) + suffix + ".wav"))
                if not made:
                    continue
                if kind == "target":
                    main_ref, used = made, chosen
                else:
                    variants[kind] = made
            # the same length from other lines, to see how much the choice matters
            rest = [c for c in good if c not in used and not atypical(c, normal)]
            chosen = choose(rest, normal, *VARIANTS["target"][:2]) if rest else []
            if sum(c["seconds"] for c in chosen) >= 8:
                made = build_reference(chosen, g.path("refs", g.slug(speaker) + ".alternate.wav"))
                if made:
                    variants["alternate"] = made
        if main_ref:
            entry.update(main_ref, variants=variants)
        else:
            entry["fallback"] = "designed: %.1f s of clean recorded speech, %.0f s needed" % (usable, LEAST)
        refs[speaker] = entry

    music = sorted(c["music"] for c in cuts if "music" in c)
    evidence = {
        "streams": len(floors),
        "floor_dbfs_median": statistics.median(f["floor"] for f in floors),
        "floor_dbfs_worst": max(f["floor"] for f in floors),
        "speech_dbfs_median": statistics.median(f["speech"] for f in floors),
        "streams_with_floor_above_-50": [f["stream"] for f in floors if f["floor"] > -50],
        "music_p_median": music[len(music) // 2] if music else None,
        "music_p_95": g.percentile(music, 0.95) if music else None,
        "cuts_music_p_over_0.3": sum(m > 0.3 for m in music),
        "floors": floors,
    }
    g.write_json(g.path("refs.json"), {"window": {"least": LEAST, "most": MOST_EVER, "source": WINDOW_SOURCE,
                                                  "variants": VARIANTS},
                                       "speakers": refs, "noise": evidence,
                                       "similarity": calibrate(clean) if found else None,
                                       "verified": bool(found)})
    for speaker, entry in refs.items():
        print("%-24s %3d/%-3d lines %6.1f s usable  ref %s  %s" % (
            speaker, entry["usable_lines"], entry["recorded_lines"], entry["usable_seconds"],
            entry.get("seconds", "-"), entry["rejected"]))
    print(json.dumps({k: v for k, v in evidence.items() if k != "floors"}))


if __name__ == "__main__":
    main()
