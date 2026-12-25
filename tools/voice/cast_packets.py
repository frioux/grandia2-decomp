"""The `packets` step: what an annotator needs to cast the unnamed NPCs.

Writes cast/packets/NNN.json and cast/ANNOTATE.md. NPCs are ordered by map, so
a packet holds neighbouring places, and packets have about equal amounts of
text. A packet lists for each NPC all its lines, what is said around them and
what its model looks like (cast/model_looks.json, a hand-made glance at the
textures, when present).
"""

import collections
import glob
import os

from cast_common import (AGES, CONFIDENCE, GENDERS, NPC, OWN_VOICE_LINES,
                         cast_path, load, load_jsonl, save)

PACKETS = 35
CONTEXT_EVENTS, CONTEXT_REACH = 5, 3

INSTRUCTIONS = """# Casting the unnamed NPCs

Each `packets/NNN.json` lists NPCs (`speakers`). For every one of them, write a
cast entry to `annotations/NNN.json` (same number): one JSON object,
`{{speaker key: entry}}`, with a key for every speaker of the packet.

An entry:

| field | value |
|---|---|
| gender | {genders} |
| age | {ages} |
| kind | `human-presumed`, or what else they are: `beast-man`, `animal`, `machine/AI`, `monster`, ... |
| voice | one or two sentences for a voice designer: timbre, pace, attitude, accent if any |
| confidence | {confidence} |
| basis | what the decision rests on, briefly |
| distinct_from | optional: keys that must not sound like this one |

Evidence, strongest first:

1. What the NPC says about themselves, and what others call them in `context`
   (family words, titles, "Sister", "young man").
2. The model: `model.look` is a quick reading of the model's face texture and
   can be wrong; open `model.png` (under this directory) to check. The same
   model code is the same look everywhere. Beast people have pointed ears.
3. Manner of speech and where the map is.

Notes:

- The voice note should fit the person, not the line. Do not put names, places
  or plot in it: it is used to synthesise a voice.
- Where nothing decides gender, use `nonbinary-or-unclear` and say `low`.
- NPCs with fewer than {own} lines will share a pool voice chosen by gender
  and age alone, so get those two right. From {own} lines up the NPC gets a
  voice designed from your note: make it specific.
- A sign or shop counter that is really a system voice is `n/a` / `ageless/unclear`
  with kind `narrator`.

Then run `cast_speakers.py merge <voice dir>`, which validates the files.
"""


def context(records, speakers, index, key):
    """Up to CONTEXT_EVENTS stretches of other speakers' lines around an NPC."""
    found, seen = [], set()
    for i in index:
        record = records[i]
        event = (record["map"], tuple(record["speaker_hint"]["events"]))
        if event in seen:
            continue
        seen.add(event)
        around = []
        for j in range(max(0, i - CONTEXT_REACH),
                       min(len(records), i + CONTEXT_REACH + 1)):
            other = records[j]
            if other["map"] == record["map"] and speakers[j] != key:
                around.append("%s: %s" % (speakers[j], other["text"]))
        if around:
            found.append({"map": record["map"], "near": record["id"],
                          "lines": around})
        if len(found) == CONTEXT_EVENTS:
            break
    return found


def packets(voice):
    records = load_jsonl("%s/script/manifest.jsonl" % voice)
    rows = load_jsonl(cast_path(voice, "script.jsonl"))
    models = load(cast_path(voice, "models.json"))["models"]
    looks = load(cast_path(voice, "model_looks.json"), {})
    speakers = [row["speaker"] for row in rows]
    labels = [r["speaker_hint"].get("name") or s if s == "skip" else s
              for r, s in zip(records, speakers)]
    mine = collections.defaultdict(list)
    for i, key in enumerate(speakers):
        if key.startswith(NPC):
            mine[key].append(i)

    people = []
    for key in sorted(mine):
        code = key.split("/")[2]
        lines = {}
        for i in mine[key]:
            line = lines.setdefault(rows[i]["text"], {
                "id": rows[i]["id"], "text": rows[i]["text"], "times": 0})
            line["times"] += 1
        people.append({
            "key": key,
            "maps": sorted({records[i]["map"] for i in mine[key]}),
            "line_count": len(mine[key]),
            "model": {"code": code, "png": models[code]["png"],
                      "look": looks.get(code)},
            "lines": list(lines.values()),
            "context": context(records, labels, mine[key], key),
        })

    def size(person):
        return (sum(len(x["text"]) + 30 for x in person["lines"])
                + sum(len(x) for c in person["context"] for x in c["lines"]))

    total, done, groups = sum(map(size, people)), 0, {}
    for person in people:
        number = int((done + size(person) / 2) * PACKETS // total)
        groups.setdefault(number, []).append(person)
        done += size(person)
    folder = cast_path(voice, "packets")
    for old in glob.glob(os.path.join(folder, "*.json")):
        os.remove(old)
    for number, group in enumerate(groups[k] for k in sorted(groups)):
        save(os.path.join(folder, "%03d.json" % number),
             {"packet": number, "speakers": group})
    os.makedirs(cast_path(voice, "annotations"), exist_ok=True)
    with open(cast_path(voice, "ANNOTATE.md"), "w") as f:
        f.write(INSTRUCTIONS.format(
            genders=", ".join(GENDERS), ages=", ".join(AGES),
            confidence=", ".join(CONFIDENCE), own=OWN_VOICE_LINES))
    print("%d NPCs in %d packets" % (len(people), len(groups)))
    return True


def packet_members(voice):
    """speaker key -> packet file name."""
    return {person["key"]: os.path.basename(path)
            for path in sorted(glob.glob(cast_path(voice, "packets", "*.json")))
            for person in load(path)["speakers"]}
