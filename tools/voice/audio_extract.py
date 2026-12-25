#!/usr/bin/env python3
"""Extract every voiced speech clip of Grandia II (PS2 USA, SLUS-20194).

    audio_extract.py <disc_dir> <out_dir>          write orig/**.wav + orig/index.jsonl
    audio_extract.py --list <disc_dir> [<out_dir>] print the index, write nothing

--all-audio also writes WAVs for clips classed as music or sound effects.
Stdlib only.
"""

import argparse
import array
import hashlib
import json
import math
import multiprocessing
import sys
from pathlib import Path

import audio_adpcm
import audio_formats_io as formats

LABELS = Path(__file__).with_name("audio_labels.json")
CHARACTERS = {
    "c01": "Ryudo", "c02": "Elena", "c03": "Millenia", "c03b": "Millenia",
    "c04": "Roan", "c05": "Tio", "c06": "Mareg", "c07": "Roan",
}
SPEECH_KINDS = ("voice", "unknown")
# Special-move banks in BTL/PARTY.AFS are numbered consecutively from 840, one
# per move, in the party order (and with the move counts) of BTL/BTL_CFG.TXT.
MOVE_BANKS = (
    ("Ryudo", 4), ("Elena", 4), ("Millenia", 6), ("Roan", 4), ("Tio", 4),
    ("Mareg", 4), ("Roan", 4),
)
# Mono streams longer than this hold an exchange rather than a single line.
SCENE_SECONDS = 15.0


def load_labels():
    if not LABELS.exists():
        return {}
    return json.loads(LABELS.read_text())


def classify(record, labels):
    """Set kind and kind_basis: the reviewed label wins over structure."""
    label = labels.get(record["id"])
    if label:
        record["kind"], record["kind_basis"] = label
        return
    entry = record["index_entry"]
    if entry["type"] == "stz":
        if record["channels"] == 2:
            record["kind"], record["kind_basis"] = "bgm", "structure: stereo stream"
        else:
            record["kind"], record["kind_basis"] = "voice", "structure: mono stream"
    elif entry["type"] == "mov":
        record["kind"], record["kind_basis"] = "unknown", "no label for movie track"
    else:
        record["kind"], record["kind_basis"] = "unknown", "no label for bank sample"


def stream_records(disc):
    for s in formats.read_streams(disc):
        record = {
            "id": f"stz/{s.index:04d}",
            "source_file": "GR2.STZ",
            "offset": s.offset,
            "size": formats.SECTOR + s.size,
            "index_entry": {
                "type": "stz", "idx": s.index, "number": s.number, "flag": s.flag,
                "ticks60": s.ticks, "looping": s.looping,
            },
            "rate": s.rate,
            "channels": s.channels,
            "seconds": round(s.samples / s.rate, 3),
        }
        yield record, ("stz", s)


def bank_source(sample):
    stem = Path(sample.source_file).stem.lower()
    top = sample.source_file.split("/")[0]
    if top == "DATA":
        return f"battle-{stem}"
    if top == "MAP":
        return f"map-{stem}"
    if sample.slot == 0:
        return "battle-sys"
    return f"battle-b{sample.bank:04d}"


def move_character(bank):
    first = 840
    for character, count in MOVE_BANKS:
        if first <= bank < first + count:
            return character
        first += count
    return None


def bank_records(disc):
    """One record per distinct sample; every bank slot that holds it is listed."""
    records, used = {}, set()
    for sample in formats.read_banks(disc):
        key = hashlib.sha1(sample.data + sample.pitch.to_bytes(2, "little")).digest()
        ref = {
            "file": sample.source_file, "afs_entry": sample.entry, "offset": sample.offset,
            "bank": sample.bank, "slot": sample.slot, "program": sample.program,
            "sound": sample.sound,
        }
        if key in records:
            records[key][0]["index_entry"]["refs"].append(ref)
            continue
        source = bank_source(sample)
        clip = f"{source}/{sample.sound:05d}"
        serial = 1
        while clip in used:
            serial += 1
            clip = f"{source}/{sample.sound:05d}-{serial}"
        used.add(clip)
        entry = {
            "type": "seb", "bank": sample.bank, "slot": sample.slot,
            "program": sample.program, "sound": sample.sound, "ticks60": sample.ticks,
            "refs": [ref],
        }
        character = CHARACTERS.get(source.removeprefix("battle-")) or move_character(sample.bank)
        if character:
            entry["character"] = character
        record = {
            "id": clip,
            "source_file": sample.source_file,
            "offset": sample.offset,
            "size": sample.size,
            "index_entry": entry,
            "rate": sample.rate,
            "channels": 1,
            "seconds": round(sample.size // 16 * 28 / sample.rate, 3),
        }
        records[key] = (record, ("seb", sample.data))
    yield from records.values()


def movie_records(disc):
    for path in sorted(Path(disc).glob("LOGO/*.MOV")):
        (channels, rate, size, samples, ticks), _ = formats.movie_audio(path)
        name = path.stem.lower()
        record = {
            "id": f"mov-{name}/{name}",
            "source_file": f"LOGO/{path.name}",
            "offset": formats.SECTOR,
            "size": size,
            "index_entry": {"type": "mov", "name": path.name, "ticks60": ticks},
            "rate": rate,
            "channels": channels,
            "seconds": round(samples / rate, 3),
        }
        yield record, ("mov", path)


def decode(disc, record, payload):
    kind, value = payload
    if kind == "stz":
        return formats.stream_pcm(disc, value)
    if kind == "seb":
        return audio_adpcm.decode(value)[0]
    (channels, _, _, samples, _), data = formats.movie_audio(value)
    pcm = audio_adpcm.decode_interleaved(data, channels, formats.INTERLEAVE)
    return pcm[: samples * channels]


def export(job):
    disc, out, record, payload = job
    pcm = decode(disc, record, payload)
    path = out / "orig" / f"{record['id']}.wav"
    path.parent.mkdir(parents=True, exist_ok=True)
    audio_adpcm.write_wav(path, pcm, record["rate"], record["channels"])
    values = array.array("h", pcm)
    peak = max(map(abs, values), default=0)
    rms = math.sqrt(sum(v * v for v in values) / len(values)) if values else 0.0
    clipped = sum(1 for v in values if v >= 32767 or v <= -32768)
    return record["id"], {
        "frames": len(values) // record["channels"],
        "peak": peak,
        "rms": round(rms, 1),
        "clipped": clipped,
    }


def self_check(records, stats):
    """Raise on anything that says the parse or the decode went wrong."""
    problems = []
    ids = [r["id"] for r in records]
    if len(ids) != len(set(ids)):
        problems.append("duplicate clip ids")
    for r in records:
        ticks, seconds = r["index_entry"]["ticks60"], r["seconds"]
        if not 0 < seconds < 900:
            problems.append(f"{r['id']}: implausible duration {seconds}")
        # The game's own 60 Hz length must agree with rate and sample count.
        if ticks and abs(ticks / 60 - seconds) > max(0.1, seconds * 0.02):
            if r["index_entry"]["type"] != "seb":
                problems.append(f"{r['id']}: {seconds}s but index says {ticks} ticks")
        s = stats.get(r["id"])
        if s is None:
            continue
        if not s["frames"] or abs(s["frames"] / r["rate"] - seconds) > 0.05:
            problems.append(f"{r['id']}: decoded {s['frames']} frames, expected {seconds}s")
        if r["kind"] == "voice" and not s["peak"]:
            problems.append(f"{r['id']}: silent voice clip")
    return problems


def summarize(records, out=sys.stderr):
    groups = {}
    for r in records:
        source = r["id"].split("/")[0]
        family = source.split("-")[0]
        if family == "battle":
            character = source.removeprefix("battle-")
            family = source if character in CHARACTERS or character == "sys" else "battle-magic/boss"
        group = groups.setdefault((family, r["kind"]), [0, 0.0])
        group[0] += 1
        group[1] += r["seconds"]
    print(f"{'source':20} {'kind':8} {'clips':>6} {'minutes':>8}", file=out)
    for (family, kind), (count, seconds) in sorted(groups.items()):
        print(f"{family:20} {kind:8} {count:6} {seconds / 60:8.2f}", file=out)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("disc", type=Path)
    parser.add_argument("out", type=Path, nargs="?")
    parser.add_argument("--list", action="store_true", help="print the index as JSON lines")
    parser.add_argument("--all-audio", action="store_true", help="also write music and effects")
    args = parser.parse_args()
    if not args.list and args.out is None:
        parser.error("out_dir is required unless --list is given")

    labels = load_labels()
    items = [*stream_records(args.disc), *bank_records(args.disc), *movie_records(args.disc)]
    records = []
    for record, _ in items:
        classify(record, labels)
        if record["kind"] == "voice" and record["index_entry"]["type"] == "stz":
            record["scene"] = record["seconds"] > SCENE_SECONDS  # likely several speakers
        records.append(record)

    stats = {}
    if args.list:
        for record in records:
            print(json.dumps(record))
    else:
        jobs = [
            (args.disc, args.out, record, payload)
            for record, payload in items
            if args.all_audio or record["kind"] in SPEECH_KINDS
        ]
        with multiprocessing.Pool() as pool:
            stats = dict(pool.imap_unordered(export, jobs, chunksize=4))
        for record in records:
            if record["id"] in stats:
                record["wav"] = f"orig/{record['id']}.wav"
                record.update({k: stats[record["id"]][k] for k in ("peak", "rms", "clipped")})
        with open(args.out / "orig" / "index.jsonl", "w") as handle:
            for record in records:
                handle.write(json.dumps(record) + "\n")

    summarize(records)
    problems = self_check(records, stats)
    for problem in problems:
        print("CHECK FAILED:", problem, file=sys.stderr)
    print(f"self-check: {len(records)} records, {len(stats)} WAVs, {len(problems)} problems", file=sys.stderr)
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
