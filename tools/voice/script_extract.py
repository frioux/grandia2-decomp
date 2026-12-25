#!/usr/bin/env python3
"""Extract every voice-actable text box of Grandia II (PS2, SLUS_201.94).

    script_extract.py <disc_dir> <out_dir>   regenerate everything, self-check
    script_extract.py stats <out_dir>        counts per map and speaker hint

Writes <out_dir>/manifest.jsonl (one record per text box page, file order),
<out_dir>/characters.json (face id -> name/portrait, per chapter) and
<out_dir>/faces/*.png. Formats are described in SCRIPT_FORMAT.md.

Record fields: id, kind, map, entry, offset, text, raw, speaker_hint, choices,
has_variable, voice_stream (STZ stream number), span and msg_ids (map boxes:
where the game starts laying the page out, first and last possible offset from
the map's message data, and the ids of the messages that reach it) and, for
voiced pages, voice
{sound_id, start, end} in seconds. "reached": false marks boxes that no script
event leads to. kind is dialogue, choice, tutorial, battle_line, move_call,
magic_call or enemy_move.
"""

import collections
import glob
import json
import os
import re
import struct
import sys
import zlib

VOICE_CHANNEL = 1
TICKS_PER_SECOND = 60
MAIN_NAME_EVENT, ALT_NAME_EVENT = 0x1100, 0x1101


# ---------------------------------------------------------------- containers

def read(path):
    with open(path, "rb") as f:
        return f.read()


def u16(b, i):
    return b[i] | b[i + 1] << 8


def afs(data):
    assert data[:4] == b"AFS\0", "not an AFS archive"
    count = struct.unpack_from("<I", data, 4)[0]
    pairs = (struct.unpack_from("<II", data, 8 + 8 * i) for i in range(count))
    return [data[o:o + s] for o, s in pairs]


def unl62c(data):
    """Decompress one L62C block."""
    assert data[:4] == b"L62C", "not L62C"
    size = struct.unpack_from(">I", data, 12)[0]
    out = bytearray()
    i, flags, bits = 16, 0, 0
    while len(out) < size:
        if not bits:
            flags, bits = data[i], 8
            i += 1
        c = data[i]
        i += 1
        if flags & 1:
            distance = (c >> 2) + 1
            for _ in range((c & 3) + 2):
                out.append(out[-distance])
        else:
            out.append(c)
        flags >>= 1
        bits -= 1
    return bytes(out)


# ---------------------------------------------------------------- script VM

def text_code_len(s, i):
    """Length of the control code at s[i] inside message text."""
    c = s[i]
    if c in (3, 4, 5, 8, 9, 0xA, 0xB, 0x14, 0x15, 0x18):
        return {3: 4, 4: 2, 5: 3, 8: 4, 9: 5, 0xA: 7, 0xB: 3, 0x14: 6,
                0x15: 5, 0x18: 3}[c]
    if c == 0x0D:
        return 10 if s[i + 1] == 0 else 2
    if c == 0x13:
        return 2 if s[i + 1] == 3 else 6
    if c == 0x16:
        return 3 if s[i + 1] in (0x11, 0x12) else 2
    if c == 0x17:
        return 4 if s[i + 1] in (0x20, 0x40, 0x80) else 2
    if c in (0x1C, 0x1E):
        return 2
    if c == 0x1D:
        return 3 if s[i + 1] == 0xFF else 4
    return 1


def parse_block(s, i):
    """Parse the message at the VM opcode 0x17 at s[i].

    Returns (end, window, tokens, terminated). A token is (offset, kind,
    value): "c" a character, "g" a two-byte glyph, "x" a control code.
    """
    window = s[i + 1]
    if window == 0:
        return i + 2, window, [], True
    j = i + (4 if window in (0x20, 0x40, 0x80) else 2)
    tokens = []
    while j < len(s):
        b = s[j]
        if b >= 0x20:
            if j + 1 < len(s) and s[j + 1] >= 0xF0:
                tokens.append((j, "g", b | s[j + 1] << 8))
                j += 2
            else:
                tokens.append((j, "c", b))
                j += 1
            continue
        if b == 0x17 and s[j + 1] == 0:
            return j + 2, window, tokens, True
        if b < 3:
            return j + 1, window, tokens, True
        n = text_code_len(s, j)
        tokens.append((j, "x", s[j:j + n]))
        j += n
    return j, window, tokens, False


def vm_step(s, i):
    """(length, flow, target) of the non-text VM instruction at s[i]."""
    op = s[i]
    fixed = {4: 2, 5: 3, 6: 4, 8: 4, 9: 5, 0xA: 7, 0xB: 3, 0xC: 2, 0x10: 8,
             0x11: 4, 0x12: 2, 0x13: 6, 0x14: 6, 0x15: 5, 0x18: 3}
    if op <= 2:
        return 1, "end", None
    if op in fixed:
        return fixed[op], None, None
    if op == 3:
        kind = s[i + 1] >> 4
        target = u16(s, i + 2) | (s[i + 1] & 0xF) << 16
        flow = {0: "end", 1: "branch", 2: "jump", 3: "branch"}.get(kind)
        return (4 if kind <= 5 else 1), flow, (target if kind else None)
    if op == 7:
        sub = s[i + 1]
        return (6 if sub < 6 else 2), ("end" if sub < 2 else None), None
    if op == 0xD:
        return 2 + {0: 8, 2: 1, 3: 1}.get(s[i + 1], 0), None, None
    if op == 0xE:
        return (5 if s[i + 1] == 6 else 4), None, None
    if op == 0xF:
        return 2 + {3: 1, 7: 2}.get(s[i + 1] >> 5, 0), None, None
    if op == 0x16:
        extra = {0: 2, 1: 2, 16: 8, 17: 1, 18: 1, 19: 1, 20: 4, 21: 6, 32: 4,
                 33: 4, 34: 4}
        return 2 + extra.get(s[i + 1], 0), None, None
    if op == 0x1D:
        return (3 if s[i + 1] == 0xFF else 4), None, None
    return 1, ("bad" if op != 1 else None), None


class Voice(collections.namedtuple("Voice", "loaded playing tick fresh")):
    """State of the voice stream channel along one script path."""

    def command(self, code):
        """Apply a 6-byte sound command (14 channel sub id16 arg)."""
        if code[1] != VOICE_CHANNEL:
            return self
        sub, sound = code[2], u16(code, 3)
        if sub == 0:
            return Voice(sound, sound, 0, True)
        if sub == 1:
            return self._replace(loaded=sound)
        if sub == 2:
            return Voice(self.loaded, sound or self.loaded, 0, True)
        if sub == 3:
            return self._replace(playing=None, fresh=False)
        return self


SILENT = Voice(None, None, 0, False)


def is_stream_wait(code):
    return code[0] == 0x1D and code[1] == VOICE_CHANNEL


class Script:
    """The script section of one map."""

    def __init__(self, data):
        self.data = data
        base = struct.unpack_from("<I", data, 0)[0]
        self.base = base
        self.events = []
        o = 4
        while True:
            event, index = struct.unpack_from("<HH", data, o)
            o += 4
            if event == 0xFFFF and index == 0xFFFF:
                break
            self.events.append((event, base + index * 8))
        self.blocks = {}   # offset -> [end, window, tokens, events, voice]
        self.covered = bytearray(len(data))
        self.bad = collections.Counter()
        for event, start in self.events:
            self._walk(event, start)

    def _walk(self, event, start):
        s, done, stack = self.data, set(), [(start, SILENT)]
        while stack:
            i, voice = stack.pop()
            while 0 <= i < len(s) and i not in done:
                done.add(i)
                if s[i] == 0x17:
                    end, window, tokens, _ = parse_block(s, i)
                    block = self.blocks.setdefault(
                        i, [end, window, tokens, set(), voice])
                    block[3].add(event)
                    if block[4].playing is None:
                        block[4] = voice
                    self._cover(i, end)
                    voice = self._after_block(voice, tokens)
                    i = end
                    continue
                try:
                    length, flow, target = vm_step(s, i)
                except IndexError:
                    break
                if flow == "bad":
                    self.bad[s[i]] += 1
                    break
                self._cover(i, i + length)
                if s[i] == 0x14:
                    voice = voice.command(s[i:i + length])
                elif is_stream_wait(s[i:i + 2]):
                    voice = voice._replace(tick=u16(s, i + 2))
                if flow == "end":
                    break
                if flow == "jump":
                    i = self.base + target
                    continue
                if flow == "branch":
                    stack.append((self.base + target, voice))
                i += length

    def _cover(self, start, end):
        end = min(end, len(self.covered))
        self.covered[start:end] = b"\1" * (end - start)

    @staticmethod
    def _after_block(voice, tokens):
        for _, kind, value in tokens:
            if kind != "x":
                continue
            if value[0] == 0x14:
                voice = voice.command(value)
            elif is_stream_wait(value):
                voice = voice._replace(tick=u16(value, 2))
        return voice._replace(fresh=False)

    def unreached(self):
        """Messages in bytes no event path visits (dead or computed code)."""
        s, found = self.data, {}
        first = min((start for _, start in self.events), default=len(s))
        i = first
        while i < len(s) - 4:
            if (not self.covered[i] and s[i] == 0x17
                    and s[i + 1] in (1, 2, 0x20, 0x40)):
                end, window, tokens, ok = parse_block(s, i)
                letters = sum(k == "c" and chr(v).isalpha()
                              for _, k, v in tokens)
                odd = any(k == "g" or (k == "c" and v > 0x7E)
                          for _, k, v in tokens)
                if ok and letters >= 4 and not odd \
                        and not any(self.covered[i:end]):
                    found[i] = [end, window, tokens, set(), SILENT]
                    i = end
                    continue
            i += 1
        return found


# ---------------------------------------------------------------- text

def symbol(code):
    """Readable form of one control code, for the raw field."""
    c = code[0]
    if c == 0x1F:
        return "{br}"
    if c == 0x1A:
        return "{page}"
    if c == 0x1B:
        return "{page_auto}"
    if c == 0x18:
        slot = 1 if code[1] else 0
        return "{face:%d,%s}" % (slot, "clear" if code[2] == 0xFF else code[2])
    if c == 0x1D:
        if code[1] == 0xFF:
            return "{delay:%d}" % code[2]
        return "{wait_stream:%d,%d}" % (code[1], u16(code, 2))
    if c == 0x14:
        verb = {0: "play", 1: "load", 2: "start", 3: "stop"}.get(code[2], "?")
        return "{sound:%d,%s,%d}" % (code[1], verb, u16(code, 3))
    if c == 0x17:
        return "{box:%s}" % code[1:].hex()
    if c == 0x13 and code[1] == 3:
        return "{number}"
    return "{%s}" % code.hex()


class Page:
    def __init__(self, window, begin):
        self.window = window
        self.begin = begin         # where the game may start laying it out
        self.offset = None
        self.lines = [""]
        self.raw = ""
        self.variable = False
        self.face = None
        self.start_tick = self.end_tick = None
        self.sound = None

    def add(self, offset, text):
        if self.offset is None:
            self.offset = offset
        self.lines[-1] += text

    def visible(self):
        return any(line.strip() for line in self.lines)


def split_pages(window, tokens, voice, start):
    """Split a message into the boxes the player sees. `start` is the offset of
    the box command."""
    faces, order = {}, []          # slot -> face id; slots by recency
    has_wait = any(k == "x" and is_stream_wait(v) for _, k, v in tokens)
    linked = has_wait or voice.fresh
    pages, page = [], Page(window, start)

    def begin_text():
        if not page.visible():
            page.face = faces[order[-1]] if order else None
            if linked and voice.playing is not None:
                page.sound, page.start_tick = voice.playing, voice.tick

    def flush(next_window, begin):
        nonlocal page
        if page.visible():
            pages.append(page)
        page = Page(next_window, begin)

    for offset, kind, value in tokens:
        if kind == "c":
            if value != 0x20:
                begin_text()
            page.add(offset, chr(value))
            page.raw += chr(value)
            continue
        if kind == "g":
            page.raw += "{glyph:%04x}" % value
            continue
        c = value[0]
        if c in (0x1A, 0x1B):
            page.raw += symbol(value)
            flush(page.window, offset + len(value))
            continue
        if c == 0x17:
            # the game starts the next box after this command, or, for an
            # event box, at the command itself
            flush(value[1], offset)
        page.raw += symbol(value)
        if c == 0x1F:
            page.lines.append("")
        elif c == 0x18:
            slot = 1 if value[1] else 0
            if slot in order:
                order.remove(slot)
            if value[2] != 0xFF:
                faces[slot] = value[2]
                order.append(slot)
        elif c == 0x13 and value[1] == 3:
            begin_text()
            page.add(offset, "<number>")
            page.variable = True
        elif c == 0x14:
            voice = voice.command(value)
            if value[1] == VOICE_CHANNEL and value[2] in (0, 2):
                linked = True
                if page.visible() and page.sound is None:
                    page.sound, page.start_tick = voice.playing, 0
        elif is_stream_wait(value):
            tick = u16(value, 2)
            voice = voice._replace(tick=tick)
            if page.sound is not None:
                page.end_tick = tick
    flush(window, 0)
    return pages


def clean(text):
    return " ".join(text.split())


# ---------------------------------------------------------------- maps

def load_maps(disc):
    """Yield (map name, data, header words) of every map archive."""
    for path in sorted(glob.glob(os.path.join(disc, "MAP", "*.AFS"))):
        name = os.path.basename(path)[:-4]
        entries = afs(read(path))
        if entries[0][:4] != b"L62C":
            yield name, None, None
            continue
        data = unl62c(entries[0])
        yield name, data, struct.unpack_from("<64I", data, 0)


def map_npcs(data, words):
    """event id -> [{object, model}] from the map's NPC placement table."""
    count, offset = words[18], words[19]
    npcs = collections.defaultdict(list)
    for i in range(count):
        obj, _, model, event = struct.unpack_from("<4H", data,
                                                  offset + 120 * i)
        if event:
            npcs[event].append({"object": obj, "model": model})
    return npcs


def name_list(script, event):
    """The face-name table stored as a message in the given event."""
    for offset in sorted(script.blocks):
        _, _, tokens, events, _ = script.blocks[offset]
        if event in events and tokens:
            names = [""]
            for _, kind, value in tokens:
                if kind == "c":
                    names[-1] += chr(value)
                elif kind == "x" and value[0] == 0x1F:
                    names.append("")
            if len(names) > 1:
                return tuple(n.strip() for n in names)
    return ()


# ---------------------------------------------------------------- portraits

def face_packs(disc):
    """F_FACE_G.AFS: list of [(texture name, PVRT chunk)] per chapter."""
    packs = []
    for pvm in afs(read(os.path.join(disc, "WINDOW", "F_FACE_G.AFS"))):
        assert pvm[:4] == b"PVMH"
        header, count = struct.unpack_from("<I2xH", pvm, 4)
        names = [pvm[14 + 38 * i:42 + 38 * i].split(b"\0")[0].decode("ascii")
                 for i in range(count)]
        o, pack = 8 + header, []
        for name in names:
            o = pvm.index(b"PVRT", o)
            size = struct.unpack_from("<I", pvm, o + 4)[0]
            pack.append((name, pvm[o:o + 8 + size]))
            o += 8 + size
        packs.append(pack)
    return packs


def match_pack(names, packs, expected):
    """Choose the portrait pack for a name table.

    Face id indexes both, so two ids share a name exactly when their textures
    share a character code (F<code><expression>). Pick the pack that breaks
    this least; ties go to the chapter-order position.
    """
    def score(i):
        codes = [name[1:3] for name, _ in packs[i]]
        n = min(len(codes), len(names))
        wrong = sum((names[a] == names[b]) != (codes[a] == codes[b])
                    for a in range(n) for b in range(a + 1, n))
        return wrong / max(1, n * (n - 1) / 2), abs(len(codes) - n), \
            abs(i - expected)

    # The last pack is the small party-only set, never a chapter's.
    return min(range(len(packs) - 1), key=score)


def twiddle(x, y):
    out = 0
    for bit in range(8):
        out |= (y >> bit & 1) << (2 * bit) | (x >> bit & 1) << (2 * bit + 1)
    return out


def argb4444(p):
    return bytes(((p >> 8 & 15) * 17, (p >> 4 & 15) * 17, (p & 15) * 17,
                  (p >> 12) * 17))


def argb1555(p):
    r, g, b = p >> 10 & 31, p >> 5 & 31, p & 31
    return bytes((r << 3 | r >> 2, g << 3 | g >> 2, b << 3 | b >> 2,
                  255 if p & 0x8000 else 0))


def rgb565(p):
    r, g, b = p >> 11, p >> 5 & 63, p & 31
    return bytes((r << 3 | r >> 2, g << 2 | g >> 4, b << 3 | b >> 2, 255))


def decode_pvr(chunk):
    """(width, height, RGBA rows) of a VQ-compressed, twiddled PVR."""
    pixel, layout, width, height = struct.unpack_from("<BB2xHH", chunk, 8)
    convert = {0: argb1555, 1: rgb565, 2: argb4444}[pixel]
    assert layout == 3 and width == height, "unsupported PVR layout %d" % layout
    book = [convert(p) for p in struct.unpack_from("<1024H", chunk, 16)]
    indices = chunk[16 + 2048:]
    rows = [bytearray(width * 4) for _ in range(height)]
    for y in range(height // 2):
        for x in range(width // 2):
            code = indices[twiddle(x, y)] * 4
            for n, (dx, dy) in enumerate(((0, 0), (0, 1), (1, 0), (1, 1))):
                px = 4 * (2 * x + dx)
                rows[2 * y + dy][px:px + 4] = book[code + n]
    return width, height, rows


def write_png(path, width, height, rows):
    def chunk(tag, body):
        return (struct.pack(">I", len(body)) + tag + body
                + struct.pack(">I", zlib.crc32(tag + body)))

    raw = b"".join(b"\0" + bytes(row) for row in rows)
    with open(path, "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n"
                + chunk(b"IHDR",
                        struct.pack(">IIBBBBB", width, height, 8, 6, 0, 0, 0))
                + chunk(b"IDAT", zlib.compress(raw, 9))
                + chunk(b"IEND", b""))


def export_faces(packs, out):
    """Write each distinct portrait once; returns ids[pack][face]."""
    folder = os.path.join(out, "faces")
    os.makedirs(folder, exist_ok=True)
    for old in glob.glob(os.path.join(folder, "*.png")):
        os.remove(old)
    seen, ids = {}, []
    for number, pack in enumerate(packs):
        row = []
        for name, chunk in pack:
            key = (name, chunk)
            if key not in seen:
                taken = any(k[0] == name for k in seen)
                seen[key] = "%s_pack%d" % (name, number) if taken else name
                write_png(os.path.join(folder, seen[key] + ".png"),
                          *decode_pvr(chunk))
            row.append(seen[key])
        ids.append(row)
    return ids


# ---------------------------------------------------------------- voice index

def voice_index(disc):
    """sound id -> STZ stream number, for streamed voice entries of GR2.IDX."""
    data = read(os.path.join(disc, "GR2.IDX"))
    streams = {}
    for sound in range(len(data) // 8):
        kind, category = data[8 * sound], data[8 * sound + 1]
        if kind == 0x84 and category == 0x0F:
            streams[sound] = u16(data, 8 * sound + 4)
    return streams


# ---------------------------------------------------------------- battle

def record(ident, kind, entry, offset, text, raw, speaker):
    return {"id": ident, "kind": kind, "map": None, "entry": entry,
            "offset": offset, "text": text, "raw": raw,
            "speaker_hint": speaker, "choices": None, "has_variable": False,
            "voice_stream": None}


def tutorial_records(sys_afs):
    """Battle tutorial messages (u16 command stream with inline text)."""
    data = sys_afs[15]
    message = re.compile(
        rb"((?:[ -~]{2,}|[ -~]?\x1f\x00)(?:[ -~]|\x1f\x00)*)"
        rb"(?=[\x1a\x1b\x02]\x00)")
    for m in message.finditer(data):
        parts = m.group(1).split(b"\x1f\x00")
        text = clean(" ".join(p.decode("ascii") for p in parts))
        if " " not in text or not re.search("[a-z]{2}", text):
            continue
        yield record("btl/sys15/0x%04x/p0" % m.start(), "tutorial",
                     "BTL/SYS.AFS:15", m.start(), text,
                     "{br}".join(p.decode("ascii") for p in parts), {})


def battle_line_records(disc):
    """Fixed-width retreat / taunt lines compiled into BATTLE.BIN."""
    data = read(os.path.join(disc, "BIN", "BATTLE.BIN"))
    start = data.find(b"                 C'mon")
    assert start >= 0, "battle lines not found in BATTLE.BIN"
    region = data[start:data.index(b"\0", start)]
    for m in re.finditer(rb"[!-~](?:[!-~]| (?! ))*", region):
        text = m.group().decode("ascii")
        at = start + m.start()
        yield record("btl/battle.bin/0x%05x/p0" % at, "battle_line",
                     "BIN/BATTLE.BIN", at, text, text, {})


def move_records(disc, sys_afs):
    """Move names announced in battle: party specials, magic, enemy moves."""
    table = sys_afs[7]
    skills = read(os.path.join(disc, "WINDOW", "XLS_DATA.AFS"))
    skills = afs(skills)[3]
    owners = {}
    for party in range(1, 8):          # party ids as in BIN/FIELD.INI
        for slot in range(6):
            move = u16(skills, 24 * party + 4 * slot) & 0xFF
            if move:
                owners.setdefault(move, party)
    spells = set()
    for index in range((len(table) - 0x6E) // 108 + 1):
        at = 0x6E + 108 * index
        name = table[at:at + 18].strip(b" \0")
        if not name:
            continue
        name = name.decode("ascii")
        spells.add(name)
        move = index + 1
        if move in owners:
            kind, hint = "move_call", {"party_id": owners[move]}
        else:
            kind, hint = "magic_call", {}
        hint["move_id"] = move
        yield record("btl/sys7/0x%04x/p0" % at, kind, "BTL/SYS.AFS:7", at,
                     name, name, hint)

    field = re.compile(rb"[ -~]{18}(?=[\x00-\x1f])")
    seen = set()
    for archive in ("BOSS", "ENEMY"):
        entries = afs(read(os.path.join(disc, "BTL", archive + ".AFS")))
        for number, data in enumerate(entries):
            names = [(m.start(), m.group().strip().decode("ascii"))
                     for m in field.finditer(data)
                     if m.group()[:1] == b" " and re.fullmatch(
                         rb" +[A-Z][A-Za-z'!\-\.\?& ]*[A-Za-z'!\.\?]",
                         m.group())]
            if not names:
                continue
            enemy = names[0][1]
            for at, name in names[1:]:
                if name in spells or name in ("Attack", "Critical") \
                        or (enemy, name) in seen:
                    continue
                seen.add((enemy, name))
                yield record(
                    "btl/%s%d/0x%04x/p0" % (archive.lower(), number, at),
                    "enemy_move", "BTL/%s.AFS:%d" % (archive, number), at,
                    name, name, {"enemy": enemy})


# ---------------------------------------------------------------- extraction

def extract(disc, out):
    os.makedirs(out, exist_ok=True)
    skipped = collections.Counter()
    maps, not_maps = [], []
    for name, data, words in load_maps(disc):
        if data is None:
            not_maps.append(name)
            continue
        size, offset = words[30], words[31]
        script = Script(data[offset:offset + size])
        maps.append((name, offset, script, map_npcs(data, words)))

    packs = face_packs(disc)
    texture_ids = export_faces(packs, out)
    tables = {}                        # name table -> [maps]
    map_names = {}
    for name, _, script, _ in maps:
        main = name_list(script, MAIN_NAME_EVENT)
        alt = name_list(script, ALT_NAME_EVENT)
        map_names[name] = (main or alt, alt)
        if main or alt:
            tables.setdefault(main or alt, []).append(name)
    pack_of = {table: match_pack(table, packs, i)
               for i, table in enumerate(tables)}
    streams = voice_index(disc)

    records = []
    for name, base, script, npcs in maps:
        names, alt = map_names[name]
        pack = pack_of.get(names)
        textures = texture_ids[pack] if pack is not None else []
        blocks = dict(script.blocks)
        dead = script.unreached()
        blocks.update(dead)
        skipped["unknown opcodes"] += sum(script.bad.values())
        for start in sorted(blocks):
            _, window, tokens, events, voice = blocks[start]
            if window == 0:
                continue
            if events & {MAIN_NAME_EVENT, ALT_NAME_EVENT}:
                skipped["face name tables"] += 1
                continue
            if window == 0x80:
                skipped["area title banners"] += 1
                continue
            glyphs = sum(k == "g" for _, k, _ in tokens)
            if glyphs > sum(k == "c" for _, k, _ in tokens):
                skipped["leftover Japanese (second font) messages"] += 1
                continue
            objects = [o for e in sorted(events) for o in npcs.get(e, [])]
            number = 0
            for page in split_pages(window, tokens, voice, start):
                if page.window == 0x80:
                    skipped["area title banners"] += 1
                    continue
                text = clean(" ".join(page.lines))
                if not text:
                    continue
                hint = {"events": ["0x%04x" % e for e in sorted(events)]}
                if objects:
                    hint["objects"] = objects
                face = page.face
                if face is not None:
                    hint["face"] = face
                    if face < len(names) and names[face]:
                        hint["name"] = names[face]
                        if face < len(alt) and alt[face] != names[face]:
                            hint["name_alt"] = alt[face]
                    if face < len(textures):
                        hint["texture"] = textures[face]
                        hint["face_png"] = "faces/%s.png" % textures[face]
                choice = page.window == 0x40
                entry = {
                    "id": "map%s/e0/0x%x/p%d" % (name, base + start, number),
                    "kind": "choice" if choice else "dialogue",
                    "map": name, "entry": 0, "offset": base + page.offset,
                    "text": text, "raw": page.raw, "speaker_hint": hint,
                    "choices": [clean(x) for x in page.lines if x.strip()]
                    if choice else None,
                    "has_variable": page.variable, "voice_stream": None,
                    # offsets from the map's message data (script section
                    # past its event table), as the running game has them
                    "span": [page.begin - script.base,
                             page.offset - script.base],
                    "msg_ids": sorted(events),
                }
                if page.sound in streams:
                    entry["voice_stream"] = streams[page.sound]
                    entry["voice"] = {
                        "sound_id": page.sound,
                        "start": round(page.start_tick / TICKS_PER_SECOND, 2),
                        "end": None if page.end_tick is None else round(
                            page.end_tick / TICKS_PER_SECOND, 2),
                    }
                if start in dead:
                    entry["reached"] = False
                records.append(entry)
                number += 1

    sys_afs = afs(read(os.path.join(disc, "BTL", "SYS.AFS")))
    records += tutorial_records(sys_afs)
    records += battle_line_records(disc)
    records += move_records(disc, sys_afs)

    with open(os.path.join(out, "manifest.jsonl"), "w") as f:
        for r in records:
            f.write(json.dumps(r) + "\n")
    characters = {"chapters": [
        {"maps": used, "pack": pack_of[table],
         "faces": [{"face": i, "name": name,
                    "texture": texture_ids[pack_of[table]][i]
                    if i < len(texture_ids[pack_of[table]]) else None}
                   for i, name in enumerate(table)]}
        for table, used in tables.items()]}
    with open(os.path.join(out, "characters.json"), "w") as f:
        json.dump(characters, f, indent=1)

    return self_check(disc, records, maps, not_maps, skipped)


def self_check(disc, records, maps, not_maps, skipped):
    total = len(glob.glob(os.path.join(disc, "MAP", "*.AFS")))
    failures = []
    if len(maps) + len(not_maps) != total or len(not_maps) > 1:
        failures.append("unparsed map archives: %s" % not_maps)
    dirty = [r["id"] for r in records
             if any(not " " <= c <= "~" for c in r["text"])]
    if dirty:
        failures.append("%d records with undecoded bytes, e.g. %s"
                        % (len(dirty), dirty[:5]))
    if len({r["id"] for r in records}) != len(records):
        failures.append("duplicate record ids")
    if skipped["unknown opcodes"]:
        failures.append("unknown script opcodes")
    print("map archives: %d parsed, %d not maps (%s)"
          % (len(maps), len(not_maps), ", ".join(not_maps)))
    for what, n in sorted(skipped.items()):
        print("skipped %s: %d" % (what, n))
    print("skipped entirely: menu/system/save text, item and skill "
          "descriptions, staff credits")
    summary(records)
    for f in failures:
        print("SELF-CHECK FAILED:", f)
    if not failures:
        print("self-check passed")
    return not failures


def summary(records):
    kinds = collections.Counter(r["kind"] for r in records)
    print("records: %d %s" % (len(records), dict(kinds)))
    print("characters of text: %d" % sum(len(r["text"]) for r in records))
    boxes = [r for r in records if r["map"]]
    hints = [r["speaker_hint"] for r in boxes]
    print("map boxes: %d; unique text: %d"
          % (len(boxes), len({r["text"] for r in boxes})))
    print("  with a portrait image: %d" % sum("texture" in h for h in hints))
    print("  with a face id: %d; with a name plate: %d"
          % (sum("face" in h for h in hints), sum("name" in h for h in hints)))
    print("  no face but an NPC object: %d"
          % sum("face" not in h and "objects" in h for h in hints))
    print("  linked to a voice stream: %d (%d streams)"
          % (sum(r["voice_stream"] is not None for r in boxes),
             len({r["voice_stream"] for r in boxes} - {None})))
    print("  unreached by any event: %d"
          % sum(r.get("reached") is False for r in boxes))


def stats(out):
    with open(os.path.join(out, "manifest.jsonl")) as f:
        records = [json.loads(line) for line in f]
    summary(records)
    per_map = collections.defaultdict(collections.Counter)
    speakers = collections.Counter()
    for r in records:
        hint = r["speaker_hint"]
        row = per_map[r["map"] or r["entry"].split(":")[0]]
        row["boxes"] += 1
        row["faces"] += "face" in hint
        row["voiced"] += r["voice_stream"] is not None
        if r["map"]:
            speakers[hint.get("name")
                     or ("face %d, unnamed" % hint["face"] if "face" in hint
                         else "NPC object, no face" if "objects" in hint
                         else "no hint but event")] += 1
    print("\nmap boxes faces voiced")
    for name, row in per_map.items():
        print(name, row["boxes"], row["faces"], row["voiced"])
    print("\nspeaker hint: boxes")
    for name, n in speakers.most_common():
        print("%s: %d" % (name, n))


def main(argv):
    if len(argv) == 3 and argv[1] == "stats":
        stats(argv[2])
    elif len(argv) == 3:
        if not extract(argv[1], argv[2]):
            sys.exit(1)
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main(sys.argv)
