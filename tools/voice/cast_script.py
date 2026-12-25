"""The `build` step: who says each text box of the manifest, and what is spoken.

Writes cast/script.jsonl (every manifest record: id, speaker, text, voiced, and
`skip` with a reason when it is not to be voiced) and cast/speakers.json.

Speaker of a box, first rule that applies:

 1. Choice menus, magic calls and enemy move labels are not voiced. Tutorial
    pages are the narrator's. A special move call belongs to its party member.
 2. A rule of cast/overrides.json (hand-made, story-dependent, never committed).
 3. A box wrapped in asterisks is a system message: not voiced.
 4. The name plate. Generic plates ("a shop's master") cover different people,
    so they are split per look: "Plate@<portrait character>", else
    "Plate@<model code>". A portrait listed in the
    overrides' "textures" is a different form with its own key.
 5. An NPC object: the overrides' "models" (a model that is a named character),
    else the NPC actor, "npc/<map>/<model code>/o<object>".

overrides.json:
    rules     [{"id": regex, "speaker": key | "skip": reason, "objects": bool}]
              matched against box ids in order; a rule applies to boxes with
              an NPC object only if "objects" is true. Name plates are never
              overridden.
    aliases   {plate: plate}            spelling variants of one name plate
    generic   [plate]                   plates to split per look
    models    {model code: speaker}
    textures  {portrait texture: speaker}
    same      {speaker: speaker}        keys that turned out to be one person
"""

import collections
import json
import re

from cast_common import NARRATOR, NPC, cast_path, load, load_jsonl, save

PARTY = {1: "Ryudo", 2: "Elena", 3: "Millenia", 4: "Roan", 5: "Tio",
         6: "Mareg", 7: "Roan"}
SKIPPED_KINDS = {
    "choice": "choice menu (the player's options, not speech)",
    "magic_call": "magic name (any party member may cast it)",
    "enemy_move": "enemy or move label (not speech)",
}
# Closed-eye and similar copies of a model are the same person's look.
SAME_LOOK = {
    "e4d20": "e4c20", "e4d30": "e4c30", "e4d60": "e4c60", "e4d70": "e4c70",
    "e4d80": "e4c80", "e5930": "e5830", "e5940": "e5840", "e5950": "e5850",
    "e6560": "e6460", "f5c3a": "f5c30", "f5c4a": "f5c40",
}
# A line this long said by two objects of different maps marks one person.
EVIDENCE_CHARS = 25

CUE = re.compile(r"\[([a-z][a-z ]*)\]")


def spoken(record):
    """(text to speak, nonverbal cues, is a thought) of a manifest record."""
    text = record["text"]
    # A compound split at the hyphen across two lines is joined again; a
    # stutter ("I-{br}I") keeps its break.
    for left, right in re.findall(r"([A-Za-z]+)-\{br\}([A-Za-z]+)",
                                  record["raw"]):
        if left[0].lower() != right[0].lower():
            text = text.replace("%s- %s" % (left, right),
                                "%s-%s" % (left, right), 1)
    cues = CUE.findall(text)
    text = CUE.sub(" ", text)
    thought = text.strip().startswith("(") and text.strip().endswith(")")
    text = re.sub(r'[\[\]()"]', "", text)
    return " ".join(text.split()), cues, thought


def model_code(models, map_name, obj):
    code = models["maps"][map_name][str(obj["model"])]
    return SAME_LOOK.get(code, code)


class Actors:
    """Union of NPC objects across maps into people.

    An actor is (map, object). Two are one person when they have the same model
    and either the same object id on maps of one area (the maps of an area are
    mostly the same places at different times), or they share a long line. No
    person is ever two objects of one map.
    """

    def __init__(self):
        self.parent, self.maps = {}, {}

    def add(self, actor):
        if actor not in self.parent:
            self.parent[actor] = actor
            self.maps[actor] = {actor[0]}

    def find(self, actor):
        while self.parent[actor] != actor:
            self.parent[actor] = self.parent[self.parent[actor]]
            actor = self.parent[actor]
        return actor

    def union(self, a, b):
        a, b = sorted((self.find(a), self.find(b)))
        if a != b and not self.maps[a] & self.maps[b]:
            self.parent[b] = a
            self.maps[a] |= self.maps.pop(b)


def cluster(boxes):
    """boxes: [(record, code, object id)] -> {(map, object, code): key}."""
    actors = Actors()
    by_slot = collections.defaultdict(list)
    by_line = collections.defaultdict(list)
    for record, code, obj in boxes:
        actor = (record["map"], obj, code)
        actors.add(actor)
        by_slot[record["map"][0], code, obj].append(actor)
        if len(record["text"]) >= EVIDENCE_CHARS:
            by_line[code, record["text"]].append(actor)
    for group in list(by_slot.values()) + list(by_line.values()):
        for other in group[1:]:
            actors.union(group[0], other)
    keys = {}
    for actor in actors.parent:
        name, obj, code = actors.find(actor)
        keys[actor] = "%s%s/%s/o%d" % (NPC, name, code, obj)
    return keys


def generic_looks(records, generic, aliases, models):
    """For generic plates: the model to use where a box has no NPC object."""
    by_map = collections.defaultdict(collections.Counter)
    by_area = collections.defaultdict(collections.Counter)
    for r in records:
        hint = r["speaker_hint"]
        plate = aliases.get(hint.get("name"), hint.get("name"))
        if plate not in generic:
            continue
        for obj in hint.get("objects", [])[:1]:
            code = model_code(models, r["map"], obj)
            by_map[plate, r["map"]][code] += 1
            by_area[plate, r["map"][0]][code] += 1
    return by_map, by_area


def resolve(records, overrides, models):
    """[(record, speaker or None, skip reason or None, ambiguous)]."""
    rules = [(re.compile(r["id"]), r) for r in overrides.get("rules", [])]
    aliases = overrides.get("aliases", {})
    generic = set(overrides.get("generic", []))
    named_models = overrides.get("models", {})
    textures = overrides.get("textures", {})
    same = overrides.get("same", {})
    by_map, by_area = generic_looks(records, generic, aliases, models)

    out, pending = [], []
    for r in records:
        hint = r["speaker_hint"]
        objects = hint.get("objects", [])
        codes = [model_code(models, r["map"], o) for o in objects]
        speaker = skip = None
        ambiguous = False
        plate = aliases.get(hint.get("name"), hint.get("name"))
        rule = next((rule for pattern, rule in rules
                     if not plate and pattern.search(r["id"])
                     and (rule.get("objects") or not objects)), None)
        if r["kind"] in SKIPPED_KINDS:
            skip = SKIPPED_KINDS[r["kind"]]
        elif r.get("reached") is False:
            skip = "no script event leads to it"
        elif r["has_variable"]:
            skip = "contains a value only known at run time"
        elif rule:
            speaker, skip = rule.get("speaker"), rule.get("skip")
        elif r["kind"] == "tutorial":
            speaker = NARRATOR
        elif r["kind"] == "move_call":
            speaker = PARTY[hint["party_id"]]
        elif r["text"].startswith("*") and r["text"].endswith("*"):
            skip = "system message"
        elif hint.get("texture") in textures:
            speaker = textures[hint["texture"]]
        elif plate in generic and hint.get("texture"):
            # F<character code><expression>: one code is one character.
            speaker = "%s@%s" % (plate, hint["texture"][:3])
        elif plate in generic:
            code = codes[0] if codes else None
            for counts in (by_map[plate, r["map"]],
                           by_area[plate, r["map"][0]]):
                if not code and counts:
                    code = counts.most_common(1)[0][0]
            speaker = "%s@%s" % (plate, code or r["map"])
        elif plate:
            speaker = plate
        elif objects:
            ambiguous = len(set(codes)) > 1
            first = min(range(len(objects)),
                        key=lambda i: objects[i]["object"])
            if codes[first] in named_models:
                speaker = named_models[codes[first]]
            else:
                pending.append((len(out), r, codes[first],
                                objects[first]["object"]))
        out.append([r, same.get(speaker, speaker), skip, ambiguous])

    keys = cluster([(r, code, obj) for _, r, code, obj in pending])
    for index, r, code, obj in pending:
        out[index][1] = keys[r["map"], obj, code]
    return out


def script_record(record, speaker, skip, ambiguous):
    text, cues, thought = spoken(record)
    if not skip and not re.search(r"[A-Za-z0-9]", text):
        skip = "no words" + (" (nonverbal sound only)" if cues else "")
    row = {"id": record["id"], "kind": record["kind"], "map": record["map"],
           "speaker": "skip" if skip else speaker, "text": text,
           "voiced": None}
    if skip:
        row["skip"] = skip
    if cues:
        row["cues"] = cues
    if thought:
        row["thought"] = True
    if ambiguous:
        row["ambiguous"] = True
    if record.get("voice_stream") is not None:
        row["voiced"] = dict(record["voice"], stream=record["voice_stream"])
    return row


def speaker_table(records, rows):
    table = {}
    for record, row in zip(records, rows):
        if "skip" in row:
            continue
        info = table.setdefault(row["speaker"], {
            "lines": 0, "characters": 0, "maps": set(), "events": set(),
            "textures": set(), "recorded": False, "recorded_lines": 0,
            "recorded_seconds": 0.0})
        hint = record["speaker_hint"]
        info["lines"] += 1
        info["characters"] += len(row["text"])
        if record["map"]:
            info["maps"].add(record["map"])
            info["events"] |= {"%s:%s" % (record["map"], e)
                               for e in hint["events"]}
        # The portrait is the speaker's only when the plate made the choice.
        if hint.get("texture") and hint.get("name"):
            info["textures"].add(hint["texture"])
        voice = row["voiced"]
        if voice:
            info["recorded"] = True
            info["recorded_lines"] += 1
            if voice["end"] is not None and voice["end"] > voice["start"]:
                info["recorded_seconds"] += voice["end"] - voice["start"]
    for info in table.values():
        for field in ("maps", "events", "textures"):
            info[field] = sorted(info[field])
        info["recorded_seconds"] = round(info["recorded_seconds"], 1)
    return table


def build(voice):
    records = load_jsonl("%s/script/manifest.jsonl" % voice)
    overrides = load(cast_path(voice, "overrides.json"))
    models = load(cast_path(voice, "models.json"))
    resolved = resolve(records, overrides, models)
    rows = [script_record(*item) for item in resolved]
    lost = [r["id"] for r in rows if "skip" not in r and not r["speaker"]]
    with open(cast_path(voice, "script.jsonl"), "w") as f:
        for row in rows:
            f.write(json.dumps(row) + "\n")
    save(cast_path(voice, "speakers.json"), speaker_table(records, rows))
    if lost:
        print("NO SPEAKER for %d boxes, add override rules: %s"
              % (len(lost), lost[:20]))
    return not lost
