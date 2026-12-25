#!/usr/bin/env python3
"""Build VOICE.PAK, the voice mod's clips and index (docs/voice-mod.md).

    pack_build.py [options]

The clips come from one of:
    --clips gen        what the generation job (gen_run.py) has made so far:
                       <voice>/gen/audio-post/ where it has been made, else
                       audio/ (the default)
    --clips FILE       JSON lines {"id": script id, "file": WAV}; relative
                       paths are relative to FILE. A line may give "map" and
                       "span" itself, for a box the manifest does not have
    --clips DIR        WAV files named after the script id, "/" as "_"
    --standin N        a stand-in set: recorded lines of the game
                       (<voice>/orig/stz) on N boxes, to try the mod before
                       anything is generated

Boxes that have recorded voice, choices and battle text other than the
tutorials' get no clip. The tutorial pages go under a map number of their own,
keyed by where each one's wait command is in BTL/SYS.AFS:15. The
result is <out>/VOICE.PAK and <out>/report.json; encoded clips are cached in
<out>/cache, so running again only does what is new. <voice> is GEN_VOICE_DIR,
else ~/grandia2/voice.
"""

import argparse
import collections
import concurrent.futures
import hashlib
import json
import os
import struct
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import gen_common as g  # noqa: E402

SECTOR = 2048
HEADER_SECTORS = 2
MAX_MAPS = 255
MAX_ENTRIES = 1536          # of one map: the mod's buffer (voice.c)
MAGIC = 0x31505647          # "GVP1"
BATTLE_MAP = 0xFFFE         # as in src/mod/battle/voice.c


def encoder(out):
    """Compile pack_vag if its source is newer than the binary."""
    source, binary = HERE / "pack_vag.c", Path(out) / "pack_vag"
    if not binary.exists() or binary.stat().st_mtime < source.stat().st_mtime:
        subprocess.run(["gcc", "-O2", "-Wall", "-o", str(binary), str(source), "-lm"], check=True)
    return binary


def manifest(out, disc):
    """The script with where each box is (script_extract.py), made once."""
    name = Path(out) / "script/manifest.jsonl"
    source = HERE / "script_extract.py"
    if not name.exists() or name.stat().st_mtime < source.stat().st_mtime:
        print("extracting the script from the disc", flush=True)
        subprocess.run([sys.executable, "-B", str(source), disc, str(name.parent)],
                       check=True, stdout=subprocess.DEVNULL)
    return g.read_jsonl(str(name))


def from_generation():
    """{script id: WAV} of what the generation job has made."""
    import gen_generate as gen
    if os.path.exists(g.path("voices.json")):
        files = {c["id"]: c["file"] for c in gen.plan()}
    else:
        files = {r["id"]: r["file"] for r in gen.read_manifest()}
    out = {}
    for ident, name in files.items():
        for candidate in (gen.post_path(name), name):
            if os.path.exists(g.path(candidate)):
                out[ident] = g.path(candidate)
                break
    return out


def from_file(name):
    out, extra = {}, []
    base = os.path.dirname(os.path.abspath(name))
    for line in g.read_jsonl(name):
        out[line["id"]] = os.path.join(base, line["file"])
        if "span" in line:
            extra.append(line)
    return out, extra


def from_directory(name, records):
    out = {}
    for r in records:
        path = os.path.join(name, r["id"].replace("/", "_") + ".wav")
        if os.path.exists(path):
            out[r["id"]] = path
    return out


def place(record):
    """(map number, span) of a box that gets a generated clip, else None."""
    if record.get("kind") == "tutorial":
        # the mod sees the script pointer at or just after the wait command
        # that follows the text; "{br}" stands for a 2-byte line break
        end = record["offset"] + len(record["raw"]) - 2 * record["raw"].count("{br}")
        return BATTLE_MAP, (end - 1, end + 2)
    if record.get("kind") == "dialogue" and "span" in record and record.get("voice_stream") is None:
        return int(record["map"], 16), tuple(record["span"])
    return None


def standin(records, count):
    """Recorded lines, given to the first boxes of the first maps."""
    recorded = sorted(Path(g.VOICE, "orig/stz").glob("*.wav"))
    if not recorded:
        sys.exit("no recorded lines under orig/stz")
    boxes = sorted((r for r in records if place(r) and r["map"] is not None),
                   key=lambda r: (r["map"] != "2000", r["map"], r["span"]))
    return {r["id"]: str(recorded[i % len(recorded)]) for i, r in enumerate(boxes[:count])}


def encode(sources, out, jobs, normalize):
    """{source: (stream file, sectors, seconds, snr)}, using the cache."""
    binary = encoder(out)
    cache = Path(out) / "cache"
    cache.mkdir(parents=True, exist_ok=True)
    version = hashlib.sha256((HERE / "pack_vag.c").read_bytes() + bytes([normalize])).hexdigest()

    def one(source):
        stat = os.stat(source)
        key = g.digest(version, source, str(stat.st_size), str(stat.st_mtime_ns))[:24]
        stream, note = cache / (key + ".vag"), cache / (key + ".json")
        if not (stream.exists() and note.exists()):
            part = cache / (key + ".part")
            command = [str(binary)] + (["-n"] if normalize else []) + [source, str(part)]
            done = subprocess.run(command, capture_output=True, text=True)
            if done.returncode:
                return source, None, done.stderr.strip()
            _, sectors, seconds, snr = done.stdout.rsplit(None, 3)
            g.write_json(str(note), [int(sectors), float(seconds), float(snr)])
            part.replace(stream)
        return source, (stream, *g.read_json(str(note))), None

    results, failed = {}, []
    with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
        for number, (source, result, error) in enumerate(pool.map(one, sources), 1):
            if result:
                results[source] = result
            else:
                failed.append(error)
            if number % 500 == 0 or number == len(sources):
                print(f"encoded {number}/{len(sources)}", flush=True)
    return results, failed


def pack(out, boxes, streams):
    """Write VOICE.PAK: boxes are (map number, span, source)."""
    maps = collections.defaultdict(list)
    for number, span, source in boxes:
        maps[number].append((span, source))
    if len(maps) > MAX_MAPS:
        sys.exit(f"{len(maps)} maps: the header holds {MAX_MAPS}")

    sector = HEADER_SECTORS
    header = []
    for number in sorted(maps):
        entries = sorted(maps[number])
        if len(entries) > MAX_ENTRIES:
            sys.exit(f"map {number:x}: {len(entries)} entries, the mod's buffer holds {MAX_ENTRIES}")
        for (a, _), (b, _) in zip(entries, entries[1:]):
            if b[0] <= a[1]:
                sys.exit(f"map {number:x}: boxes overlap at {b[0]:#x}")
        header.append((number, len(entries), sector))
        maps[number] = entries
        sector += (len(entries) * 8 + SECTOR - 1) // SECTOR

    at, order = {}, []          # source -> first sector
    for number in sorted(maps):
        for _, source in maps[number]:
            if source not in at:
                at[source] = sector
                order.append(source)
                sector += streams[source][1]
    if sector >= 1 << 20:
        sys.exit("the pack is over 2 GiB")

    part = Path(out) / "VOICE.PAK.part"
    with open(part, "wb") as f:
        data = struct.pack("<4I", MAGIC, len(header), len(order), len(boxes))
        data += b"".join(struct.pack("<HHI", *h) for h in header)
        f.write(data.ljust(HEADER_SECTORS * SECTOR, b"\0"))
        for number, count, first in header:
            data = b""
            for (lo, hi), source in maps[number]:
                sectors = streams[source][1]
                if not (0 <= lo <= hi < lo + (1 << 12) and hi < 1 << 20 and sectors < 1 << 12):
                    sys.exit(f"map {number:x}: entry out of range at {lo:#x} ({sectors} sectors)")
                data += struct.pack("<II", lo | (hi - lo) << 20, at[source] | sectors << 20)
            f.write(data.ljust((count * 8 + SECTOR - 1) // SECTOR * SECTOR, b"\0"))
        for source in order:
            f.write(streams[source][0].read_bytes())
    part.replace(Path(out) / "VOICE.PAK")
    return {"maps": len(header), "clips": len(order), "boxes": len(boxes), "sectors": sector,
            "largest_map_entries": max((h[1] for h in header), default=0)}


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--clips", default="gen")
    p.add_argument("--standin", type=int, metavar="N")
    p.add_argument("--out", default=os.path.join(g.VOICE, "pack"))
    p.add_argument("--disc", default=g.DISC, help="the extracted disc")
    p.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) // 2))
    p.add_argument("--keep-level", action="store_true",
                   help="do not bring clips to the loudness of the game's recorded lines")
    args = p.parse_args()

    os.makedirs(args.out, exist_ok=True)
    records = manifest(args.out, args.disc)
    by_id = {r["id"]: r for r in records}
    extra = []
    if args.standin:
        clips = standin(records, args.standin)
    elif args.clips == "gen":
        clips = from_generation()
    elif os.path.isdir(args.clips):
        clips = from_directory(args.clips, records)
    else:
        clips, extra = from_file(args.clips)

    boxes = [(*place(r), clips[r["id"]]) for r in records if r["id"] in clips and place(r)]
    boxes += [(int(x["map"], 16), tuple(x["span"]), clips[x["id"]]) for x in extra if x["id"] not in by_id]
    skipped = len(clips) - len(boxes)
    total = sum(place(r) is not None for r in records)
    print(f"clips for {len(boxes)} of {total} boxes"
          + (f"; {skipped} clips are for text the mod does not voice" if skipped else ""), flush=True)

    sources = sorted({source for _, _, source in boxes})
    streams, failed = encode(sources, args.out, args.jobs, not args.keep_level)
    for error in failed[:10]:
        print("failed:", error)
    boxes = [b for b in boxes if b[2] in streams]
    report = pack(args.out, boxes, streams)
    snr = sorted(s[3] for s in streams.values())
    report.update({"boxes_in_script": total, "failed": len(failed),
                   "hours": round(sum(s[2] for s in streams.values()) / 3600, 2),
                   "snr_db": {"median": snr[len(snr) // 2], "mean": round(sum(snr) / len(snr), 2),
                              "lowest": snr[0]} if snr else None,
                   "bytes": (Path(args.out) / "VOICE.PAK").stat().st_size})
    g.write_json(os.path.join(args.out, "report.json"), report)
    print(json.dumps(report))


if __name__ == "__main__":
    main()
