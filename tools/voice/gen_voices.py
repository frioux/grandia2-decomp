#!/usr/bin/env python3
"""Give every speaker who has a line to make a voice: gen/voices.json.

    gen_voices.py

  cloned    refs.json has a reference cut from the game's own recordings
  designed  a voice of the speaker's own, designed from the cast note
  pool      a voice shared by minor npcs of one gender and age

A designed or pool voice is a description and a seed; gen_run.py has the model
speak REF_TEXT with it once, and every line is cloned from that clip, as for a
recorded voice. gen/ref-choice.json, written by the trial, says which length of
reference is cloned from, whether its Sidon restoration is used instead, and
the shortest reference worth cloning.
"""

import collections
import os

import gen_common as g

REF_TEXT = ("Good evening, and welcome back. Tonight we are going to take our time "
            "with a single story, and follow it carefully from beginning to end.")
AGE_WORDS = {"child": "", "teen": "teenage", "young-adult": "young adult", "adult": "adult",
             "middle-aged": "middle-aged", "elderly": "elderly", "ageless/unclear": ""}
POOL_STYLES = ("Medium pitch, plain and even.", "Higher pitched and quick.",
               "Lower pitched and unhurried.", "Slightly husky and relaxed.",
               "Bright, crisp and cheerful.", "Soft, breathy and hesitant.")
NARRATOR = "narrator"


def describe(entry, variant=None):
    """The text a voice is designed from. variant numbers the voices of a pool, from 1."""
    gender, age, kind = entry["gender"], entry["age"], entry["kind"]
    young = age in ("child", "teen")
    if gender in ("nonbinary-or-unclear", "n/a") and variant is not None:
        gender = ("female", "male")[variant % 2]
    if gender == "male":
        noun = "boy" if young else "man"
    elif gender == "female":
        noun = "girl" if young else "woman"
    elif gender == "n/a":
        noun = "synthetic machine voice" if kind in ("machine/AI", "automaton") else "voice"
    else:
        noun = "child" if age == "child" else "speaker"
    words = [w for w in (AGE_WORDS[age], noun) if w]
    out = "%s %s." % ("An" if words[0][0] in "aeiou" else "A", " ".join(words))
    if kind not in ("human-presumed", "machine/AI", "narrator"):
        out += " The character is a %s." % kind
    note = entry.get("voice", "").replace("Recorded clips exist and take precedence.", "").strip()
    if note and variant is None:
        out += " " + note
    if variant is not None:
        out += " " + POOL_STYLES[(variant - 1) % len(POOL_STYLES)]
    return out


def seed_of(name):
    return int(g.digest(name)[:7], 16) + 1


def designed(name, kind, description):
    seed = seed_of(name)
    stamp = g.digest(description, str(seed), REF_TEXT)[:10]
    return {"type": kind, "description": description, "seed": seed, "ref_text": REF_TEXT,
            "ref": g.path("voices", "%s-%s.wav" % (g.slug(name), stamp))}


def assign(cast, pools, speakers, refs, choice=None):
    """(voices, {speaker: voice name}) for the speakers who have lines."""
    voices, out, choice = {}, {}, choice or {}
    pool_kinds = {pool: collections.Counter(cast[m]["kind"] for m in members).most_common(1)[0][0]
                  for pool, members in pools.items()}
    sizes = collections.defaultdict(list)  # gender/age -> its pool names
    for pool in sorted(pools):
        sizes[pool.split("#")[0]].append(pool)
    for speaker in sorted(speakers):
        entry = cast[speaker]
        ref = refs.get(speaker, {})
        if "file" in ref and ref["seconds"] >= choice.get("least_seconds", 0):
            name = "cloned:" + speaker
            picked = ref.get("variants", {}).get(choice.get("length"), ref)
            file = picked["file"]
            if choice.get("cleanup") == "sidon":
                file = g.path("refs-sidon", os.path.basename(file))
            voices[name] = {"type": "cloned", "ref": file, "ref_text": picked["text"],
                            "seconds": picked["seconds"]}
        elif entry.get("pool") and entry["kind"] == "narrator" and NARRATOR in cast:
            name = "own:" + NARRATOR  # an instruction-giving npc reads like the narrator
            voices[name] = designed(NARRATOR, "designed", describe(cast[NARRATOR]))
        elif entry.get("pool"):
            pool = entry["pool"]
            barred = {out[o] for o in entry.get("distinct_from", ()) if o in out}
            barred |= {out[s] for s in out if speaker in cast[s].get("distinct_from", ())}
            if "pool:" + pool in barred:
                pool = next((p for p in sizes[pool.split("#")[0]] if "pool:" + p not in barred), pool)
            name = "pool:" + pool
            number = int(pool.split("#")[1])
            member = dict(entry, kind=pool_kinds[pool])
            voices.setdefault(name, designed(name, "pool", describe(member, number)))
        else:
            name = "own:" + speaker
            voices[name] = designed(speaker, "designed", describe(entry))
        out[speaker] = name
    for speaker in out:
        for other in cast[speaker].get("distinct_from", ()):
            if out.get(other) == out[speaker]:
                raise ValueError("%s and %s must differ but share a voice" % (speaker, other))
    return voices, out


def lines_to_make():
    rows = g.read_jsonl(os.path.join(g.VOICE, "cast", "script.jsonl"))
    return [r for r in rows if not r.get("skip") and not r.get("voiced")]


def build():
    cast = g.read_json(os.path.join(g.VOICE, "cast", "cast.json"))
    pools = g.read_json(os.path.join(g.VOICE, "cast", "pools.json"))
    refs = g.read_json(g.path("refs.json"))["speakers"]
    choice_file = g.path("ref-choice.json")
    choice = g.read_json(choice_file) if os.path.exists(choice_file) else None
    voices, speakers = assign(cast, pools, {r["speaker"] for r in lines_to_make()}, refs, choice)
    value = {"voices": voices, "speakers": speakers}
    g.write_json(g.path("voices.json"), value)
    return value


def main():
    value = build()
    kinds = collections.Counter(v["type"] for v in value["voices"].values())
    lines = collections.Counter(value["voices"][value["speakers"][r["speaker"]]]["type"]
                                for r in lines_to_make())
    users = collections.Counter(value["voices"][v]["type"] for v in value["speakers"].values())
    for kind in ("cloned", "designed", "pool"):
        print("%-8s %3d voices, %3d speakers, %5d lines" % (kind, kinds[kind], users[kind], lines[kind]))


if __name__ == "__main__":
    main()
