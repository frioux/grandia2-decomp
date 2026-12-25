#!/usr/bin/env python3
"""Who says each line of Grandia II, and what each of them should sound like.

    cast_speakers.py <step> <voice dir>

The voice dir holds script/ (from script_extract.py); everything is written to
<voice dir>/cast/. All of it is game data and none of it belongs in the
repository. Run cast_models.py first, then, in order:

    build     script.jsonl (speaker and spoken text per box) and speakers.json;
              reads the hand-made cast/overrides.json (see cast_script.py)
    packets   packets/NNN.json and ANNOTATE.md, for casting the unnamed NPCs
    merge     cast.json from the hand-made named.json and annotations/NNN.json
    pools     share voices among the NPCs with few lines (into cast.json and
              pools.json); run again after every merge
    check     every box voiced or skipped, every speaker cast or in a packet
    stats     counts

A cast entry has gender, age, kind, voice (a casting note), confidence, basis,
and optionally distinct_from (keys that must sound different), recorded (the
game has recorded voice to clone; the note is then a fallback) and pool.
"""

import collections
import glob
import hashlib
import os
import sys

import cast_packets
import cast_script
from cast_common import (NPC, OWN_VOICE_LINES, POOL_SIZE, cast_path,
                         entry_errors, load, load_jsonl, save)


def merge(voice):
    speakers = load(cast_path(voice, "speakers.json"))
    members = cast_packets.packet_members(voice)
    cast = load(cast_path(voice, "named.json"))
    errors = ["named.json %s: %s" % (key, problem)
              for key, entry in cast.items()
              for problem in entry_errors(entry)]
    for path in sorted(glob.glob(cast_path(voice, "annotations", "*.json"))):
        name = os.path.basename(path)
        for key, entry in load(path).items():
            if members.get(key) != name:
                errors.append("%s: %s is not in that packet" % (name, key))
            errors += ["%s %s: %s" % (name, key, problem)
                       for problem in entry_errors(entry)]
            cast[key] = {k: v for k, v in entry.items() if k != "pool"}
    for key, entry in list(cast.items()):
        for other in entry.get("distinct_from", []):
            if other not in cast:
                # An NPC's counterpart may be in a packet not annotated yet.
                if other not in speakers:
                    errors.append("%s: distinct_from unknown %s" % (key, other))
                continue
            back = cast[other].setdefault("distinct_from", [])
            if key not in back:
                back.append(key)
    for error in errors:
        print(error)
    if errors:
        print("cast.json not written: %d errors" % len(errors))
        return False
    for key, entry in cast.items():
        entry["recorded"] = speakers.get(key, {}).get("recorded", False)
    save(cast_path(voice, "cast.json"), cast)
    waiting = sorted(set(members) - set(cast))
    print("cast.json: %d entries; %d NPCs not yet annotated (packets %s)"
          % (len(cast), len(waiting),
             ", ".join(sorted({members[k][:3] for k in waiting})) or "none"))
    return True


def stable_hash(text):
    return int(hashlib.sha256(text.encode()).hexdigest()[:8], 16)


def pools(voice):
    """Give each NPC with few lines one voice of its (gender, age) pool.

    Voices are assigned in key order, each NPC taking the voice least used by
    the pooled NPCs it shares events, then maps, with, so that two that sound
    alike do not meet unless a place has more of them than the pool has voices.
    """
    speakers = load(cast_path(voice, "speakers.json"))
    cast = load(cast_path(voice, "cast.json"))
    pooled = sorted(
        key for key in cast
        if key.startswith(NPC) and key in speakers
        and speakers[key]["lines"] < OWN_VOICE_LINES)
    by_place = collections.defaultdict(list)
    for key in pooled:
        for place in speakers[key]["events"] + speakers[key]["maps"]:
            by_place[place].append(key)
    chosen = {}
    for key in pooled:
        entry = cast[key]
        bucket = "%s/%s" % (entry["gender"], entry["age"])
        events, maps = collections.Counter(), collections.Counter()
        for field, clashes in (("events", events), ("maps", maps)):
            for place in speakers[key][field]:
                clashes.update(chosen.get(other) for other in by_place[place])
        start = stable_hash(key)
        options = ["%s#%d" % (bucket, (start + i) % POOL_SIZE + 1)
                   for i in range(POOL_SIZE)]
        chosen[key] = min(options, key=lambda o: (events[o], maps[o]))
    for key, entry in cast.items():
        entry.pop("pool", None)
        if key in chosen:
            entry["pool"] = chosen[key]

    sharing = collections.Counter()
    for place, keys in by_place.items():
        if ":" in place:
            used = collections.Counter(chosen[k] for k in set(keys))
            sharing[place] = sum(n - 1 for n in used.values())
    members = collections.defaultdict(list)
    for key, pool in chosen.items():
        members[pool].append(key)
    save(cast_path(voice, "cast.json"), cast)
    save(cast_path(voice, "pools.json"), members)
    print("%d NPCs share %d pool voices; %d events have two on one voice"
          % (len(chosen), len(members), sum(n > 0 for n in sharing.values())))
    return True


def check(voice):
    records = load_jsonl("%s/script/manifest.jsonl" % voice)
    rows = load_jsonl(cast_path(voice, "script.jsonl"))
    speakers = load(cast_path(voice, "speakers.json"))
    cast = load(cast_path(voice, "cast.json"), {})
    members = cast_packets.packet_members(voice)
    failures = []
    if [r["id"] for r in records] != [r["id"] for r in rows]:
        failures.append("script.jsonl does not cover the manifest, rebuild")
    for row in rows:
        if (row["speaker"] == "skip") != bool(row.get("skip")):
            failures.append("%s: skipped without a reason" % row["id"])
        elif row["speaker"] != "skip" and not (row["speaker"] and row["text"]):
            failures.append("%s: nothing to voice or no speaker" % row["id"])
        elif row["speaker"] != "skip" and row["speaker"] not in speakers:
            failures.append("%s: speakers.json is stale" % row["id"])
    waiting = collections.Counter()
    for key in speakers:
        if key in cast:
            continue
        if key in members:
            waiting[members[key]] += 1
        else:
            failures.append("%s: no cast entry and in no packet" % key)
    for key, entry in cast.items():
        failures += ["%s: %s" % (key, e) for e in entry_errors(entry)]
        if key not in speakers:
            failures.append("%s: cast but speaks no line" % key)
        for other in entry.get("distinct_from", []):
            if other in cast and key not in cast[other]["distinct_from"]:
                failures.append("%s: distinct_from %s is one-way" % (key, other))
            if (entry.get("pool") and other in cast
                    and cast[other].get("pool") == entry["pool"]):
                failures.append("%s and %s must differ but share a pool voice"
                                % (key, other))
        if (key.startswith(NPC) and key in speakers and not entry.get("pool")
                and speakers[key]["lines"] < OWN_VOICE_LINES):
            failures.append("%s: needs a pool voice, run pools" % key)
    for failure in failures[:30]:
        print("FAILED:", failure)
    if waiting:
        print("%d NPCs await annotation in %d packets"
              % (sum(waiting.values()), len(waiting)))
    print("check %s" % ("failed: %d problems" % len(failures) if failures
                        else "passed"))
    return not failures


def stats(voice):
    rows = load_jsonl(cast_path(voice, "script.jsonl"))
    speakers = load(cast_path(voice, "speakers.json"))
    spoken = [r for r in rows if r["speaker"] != "skip"]
    npcs = {k: v for k, v in speakers.items() if k.startswith(NPC)}
    pooled = [v for v in npcs.values() if v["lines"] < OWN_VOICE_LINES]
    print("boxes: %d, to voice: %d, characters of speech: %d"
          % (len(rows), len(spoken), sum(len(r["text"]) for r in spoken)))
    print("  with recorded voice: %d, ambiguous speaker: %d"
          % (sum(bool(r["voiced"]) for r in spoken),
             sum(r.get("ambiguous", False) for r in spoken)))
    print("speakers: %d, of them named or narrator: %d (%d extras)"
          % (len(speakers), len(speakers) - len(npcs),
             sum(k.startswith("extra/") for k in speakers)))
    print("NPCs: %d (%d lines); own voice: %d, pooled: %d (%d lines)"
          % (len(npcs), sum(v["lines"] for v in npcs.values()),
             len(npcs) - len(pooled), len(pooled),
             sum(v["lines"] for v in pooled)))
    print("skipped:")
    for reason, n in collections.Counter(
            r["skip"] for r in rows if "skip" in r).most_common():
        print("  %5d %s" % (n, reason))
    return True


STEPS = {"build": cast_script.build, "packets": cast_packets.packets,
         "merge": merge, "pools": pools, "check": check, "stats": stats}


def main(argv):
    if len(argv) != 3 or argv[1] not in STEPS:
        sys.exit(__doc__)
    if not STEPS[argv[1]](argv[2]):
        sys.exit(1)


if __name__ == "__main__":
    main(sys.argv)
