"""Shared by the gen_*.py audio-generation steps: paths, WAV, text and measures.

Everything under <voice>/gen/ is game data or made from it; none of it belongs
in the repository. <voice> is GEN_VOICE_DIR, else ~/grandia2/voice.
"""

import array
import difflib
import hashlib
import json
import math
import os
import re
import sys
import wave

VOICE = os.environ.get("GEN_VOICE_DIR") or os.path.expanduser("~/grandia2/voice")
GEN = os.path.join(VOICE, "gen")
DISC = os.environ.get("GEN_DISC_DIR") or os.path.expanduser("~/grandia2/disc")
FRAME = 0.02  # seconds, the unit of every level measure


def path(*parts):
    return os.path.join(GEN, *parts)


def read_json(name):
    with open(name, encoding="utf-8") as fh:
        return json.load(fh)


def read_jsonl(name):
    with open(name, encoding="utf-8") as fh:
        return [json.loads(line) for line in fh if line.strip()]


def write_atomic(name, data):
    os.makedirs(os.path.dirname(name), exist_ok=True)
    with open(name + ".part", "wb") as fh:
        fh.write(data.encode() if isinstance(data, str) else data)
    os.replace(name + ".part", name)


def write_json(name, value):
    write_atomic(name, json.dumps(value, ensure_ascii=False, indent=1) + "\n")


def digest(*parts):
    return hashlib.sha256("\x00".join(parts).encode()).hexdigest()


def file_digest(name):
    with open(name, "rb") as fh:
        return hashlib.sha256(fh.read()).hexdigest()


def slug(name):
    return re.sub(r"[^a-z0-9]+", "-", name.lower()).strip("-") or "x"


# WAV

def parse_wav(data):
    """(first channel as floats, rate) of a 16-bit or float WAV in memory."""
    if data[:4] != b"RIFF" or data[8:12] != b"WAVE":
        raise ValueError("not a WAV file")
    pos, fmt = 12, None
    while pos + 8 <= len(data):
        name = data[pos:pos + 4]
        size = int.from_bytes(data[pos + 4:pos + 8], "little")
        body = data[pos + 8:pos + 8 + size]
        if name == b"data" and not size:
            body = data[pos + 8:]  # a streamed file may leave the length unset
        if name == b"fmt ":
            fmt = (int.from_bytes(body[0:2], "little"),
                   int.from_bytes(body[2:4], "little"),
                   int.from_bytes(body[4:8], "little"),
                   int.from_bytes(body[14:16], "little"))
        elif name == b"data" and fmt:
            code, channels, rate, bits = fmt
            kind = {(1, 16): "h", (3, 32): "f"}.get((code, bits))
            if not kind:
                raise ValueError("unsupported WAV encoding %d/%d" % (code, bits))
            values = array.array(kind)
            values.frombytes(body[:len(body) - len(body) % values.itemsize])
            if sys.byteorder == "big":
                values.byteswap()
            scale = 32768.0 if kind == "h" else 1.0
            return [v / scale for v in values[::channels]], rate
        pos += 8 + size + size % 2
    raise ValueError("WAV file has no audio")


def load_wav(name):
    with open(name, "rb") as fh:
        return parse_wav(fh.read())


def save_wav(name, samples, rate):
    pcm = array.array("h", (int(max(-1.0, min(1.0, v)) * 32767) for v in samples))
    if sys.byteorder == "big":
        pcm.byteswap()
    os.makedirs(os.path.dirname(name), exist_ok=True)
    with wave.open(name + ".part", "wb") as out:
        out.setnchannels(1)
        out.setsampwidth(2)
        out.setframerate(rate)
        out.writeframes(pcm.tobytes())
    os.replace(name + ".part", name)


# Levels

def db(power):
    return 10 * math.log10(power) if power > 0 else -120.0


def frame_levels(samples, rate):
    """dBFS of each FRAME."""
    step = max(1, int(rate * FRAME))
    return [db(sum(v * v for v in samples[i:i + step]) / step)
            for i in range(0, len(samples) - step + 1, step)]


def percentile(values, share):
    ordered = sorted(values)
    return ordered[int(share * (len(ordered) - 1))] if ordered else -120.0


def measure(samples, rate):
    peak = max((abs(v) for v in samples), default=0.0)
    levels = frame_levels(samples, rate)
    longest = run = 0
    for level in levels:
        run = run + 1 if level < -50 else 0
        longest = max(longest, run)
    return {
        "seconds": len(samples) / rate,
        "peak": peak,
        "dbfs": db(sum(v * v for v in samples) / len(samples)) if samples else -120.0,
        "gap": longest * FRAME,
        "clipped": sum(abs(v) >= 0.999 for v in samples) / max(1, len(samples)),
    }


def problems(found, chars):
    """What is wrong with a generated clip of so many characters, as measured."""
    out = []
    seconds = found["seconds"]
    if found["peak"] < 0.05:
        out.append("silent")
    elif found["dbfs"] < -40:
        out.append("very quiet")
    if found["gap"] > 2.5:
        out.append("long silence inside")
    if found["clipped"] > 0.001:
        out.append("clipped")
    # speech runs at 10 to 20 characters a second; short lines are mostly margin
    if chars >= 25 and seconds and chars / seconds > 28:
        out.append("too short for its text")
    if seconds > 3 + chars / 7:
        out.append("too long for its text")
    return out


# Text

# Abbreviations of the game's menus, as a narrator would read them.
ABBREVIATIONS = {
    "HP": "H P", "MP": "M P", "SP": "S P", "SC": "S C", "MC": "M C",
    "IP": "I P", "OK": "okay", "MAG": "magic", "SPD": "speed",
    "STR": "strength", "DEF": "defense", "VIT": "vitality", "AGL": "agility",
}
ONES = ("zero one two three four five six seven eight nine ten eleven twelve "
        "thirteen fourteen fifteen sixteen seventeen eighteen nineteen").split()
TENS = "_ _ twenty thirty forty fifty sixty seventy eighty ninety".split()
ORDINALS = {"one": "first", "two": "second", "three": "third", "five": "fifth",
            "eight": "eighth", "nine": "ninth", "twelve": "twelfth"}


def number_words(n):
    if n < 20:
        return ONES[n]
    if n < 100:
        return TENS[n // 10] + ("-" + ONES[n % 10] if n % 10 else "")
    for size, name in ((10**9, "billion"), (10**6, "million"), (1000, "thousand"),
                       (100, "hundred")):
        if n >= size:
            rest = n % size
            return "%s %s%s" % (number_words(n // size), name,
                                " " + number_words(rest) if rest else "")


def _number(match):
    value = int(match.group(1).replace(",", ""))
    if value >= 10**12:
        return match.group(0)
    words = number_words(value)
    if match.group(2):  # 1st, 2nd, 100th
        head, last = re.match(r"(.*?)([a-z]+)$", words).groups()
        if last in ORDINALS:
            last = ORDINALS[last]
        elif last.endswith("y"):
            last = last[:-1] + "ieth"
        else:
            last += "th"
        words = head + last
    return words


def _sentence_start(text, at):
    before = text[:at].rstrip(" \"'(")
    return not before or (before[-1] in ".!?:" and not before.endswith("..."))


def spoken(text, names=()):
    """The one place a script line is turned into what the speech model is told.

    The script's stylised spelling is for the eye: shouted capitals would be
    spelled out letter by letter, long runs of dots and letters make the model
    ramble, and digits and slashes are read unpredictably.
    """
    text = text.replace("\u2019", "'").replace("*", " ").replace("~", " ")
    text = re.sub(r'["\[\]()]', "", text)
    text = re.sub(r"\b(Speed|Strength|Magic|Defense|Vitality|Agility)\s+"
                  r"(SPD|STR|MAG|DEF|VIT|AGL)\b", r"\1", text)
    text = re.sub(r"\b([LR])([123])\b", lambda m: m[1] + " " + ONES[int(m[2])], text)
    text = re.sub(r"(?<=[A-Za-z])/(?=[A-Za-z])", " or ", text)
    text = re.sub(r"(\d[\d,]*) G\b\.?", r"\1 gold.", text)
    text = re.sub(r"(\d)-(?=[a-z])", r"\1 ", text)
    text = re.sub(r"\b(\d{1,3}(?:,\d{3})+|\d+)(st|nd|rd|th)?\b", _number, text)

    known = {n.upper(): n for n in names if n.isalpha()}

    def shout(match):
        word = match[0]
        if word in ABBREVIATIONS:
            return ABBREVIATIONS[word]
        plain = re.sub(r"([A-Z])\1{3,}", r"\1\1\1", word)
        if word in known:
            return known[word]
        lower = plain.lower()
        if _sentence_start(match.string, match.start()):
            return lower.capitalize()
        return lower

    text = re.sub(r"\b[A-Z][A-Z']*[A-Z]\b", shout, text)
    text = re.sub(r"([A-Za-z])\1{3,}", r"\1\1\1", text)

    text = re.sub(r"\.{2,}", "...", text)
    text = re.sub(r"(?:\.\.\.\s*){2,}", "... ", text)
    text = re.sub(r"\.\.\.(?=[A-Za-z])", "... ", text)
    text = re.sub(r"\s+\.\.\.", "...", text)
    text = re.sub(r"!{2,}\?|\?!{2,}|!\?+!+", "?!", text)
    text = re.sub(r"([!?])\1+", r"\1", text)
    # a word cut off trails away; a dash between words is a pause
    text = re.sub(r"(\w)\s*-+\s*$", r"\1...", text.rstrip())
    text = re.sub(r"\s*--+\s*", ", ", text)
    text = re.sub(r"\s+-\s+", ", ", text)
    text = re.sub(r"(\w)-\s+", r"\1, ", text)
    text = re.sub(r"^[\s.,;:!?-]+", "", text)
    text = " ".join(text.split())
    if not re.search(r"[A-Za-z0-9]", text):
        return ""
    text = text[0].upper() + text[1:]
    if text[-1] not in ".!?":
        text = text.rstrip(",;:- ") + "."
    return text


def words(text):
    """Words for comparing a transcript with a line: stutters and drawn-out
    letters are written differently by everyone."""
    text = text.lower().replace("\u2019", "'")
    text = re.sub(r"\b(\w{1,2})(?:(?:-|\.\.\. )\1)*(?:-|\.\.\. )(?=\1)", "", text)
    text = re.sub(r"\d[\d,]*", lambda m: number_words(int(m[0].replace(",", "") or 0))
                  if len(m[0]) < 12 else m[0], text)
    text = re.sub(r"([a-z])\1{2,}", r"\1", text)
    return re.findall(r"[a-z']+", text.replace("okay", "ok"))


def match_rate(said, heard):
    """The share of the words to be said that the transcript has, in order."""
    want, got = words(said), words(heard)
    if not want:
        return 1.0
    matcher = difflib.SequenceMatcher(None, want, got, autojunk=False)
    return sum(b.size for b in matcher.get_matching_blocks()) / len(want)
