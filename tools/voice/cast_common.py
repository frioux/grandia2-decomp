"""Shared by the cast_*.py steps: the data directory and the cast vocabulary.

Every step takes the voice directory (holding script/ from script_extract.py)
and writes only under <voice>/cast/.
"""

import json
import os

GENDERS = ("male", "female", "nonbinary-or-unclear", "n/a")
AGES = ("child", "teen", "young-adult", "adult", "middle-aged", "elderly",
        "ageless/unclear")
CONFIDENCE = ("high", "medium", "low")
REQUIRED = ("gender", "age", "kind", "voice", "confidence", "basis")
OPTIONAL = ("distinct_from", "recorded", "pool")

NARRATOR = "narrator"
NPC = "npc/"

# NPCs with at least this many lines get a voice of their own; the rest share
# the voices of a (gender, age) pool.
OWN_VOICE_LINES = 20
POOL_SIZE = 6


def cast_path(voice, *parts):
    return os.path.join(voice, "cast", *parts)


def load(path, default=None):
    if default is not None and not os.path.exists(path):
        return default
    with open(path) as f:
        return json.load(f)


def load_jsonl(path):
    with open(path) as f:
        return [json.loads(line) for line in f]


def save(path, value):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w") as f:
        json.dump(value, f, indent=1, sort_keys=True)
        f.write("\n")


def entry_errors(entry):
    """What is wrong with one cast entry, as a list of strings."""
    errors = ["missing %s" % k for k in REQUIRED if not entry.get(k)]
    errors += ["unknown field %s" % k for k in entry
               if k not in REQUIRED + OPTIONAL]
    for field, allowed in (("gender", GENDERS), ("age", AGES),
                           ("confidence", CONFIDENCE)):
        if entry.get(field) and entry[field] not in allowed:
            errors.append("%s %r is not one of %s"
                          % (field, entry[field], ", ".join(allowed)))
    return errors
