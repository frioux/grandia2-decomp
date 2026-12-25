#!/usr/bin/env python3
"""The voice mod in the game's harder places (docs/voice-mod.md). Runs on the
build machine itself, after make check:

    tools/remote.sh --host make voice-scenes [SCENES="npc auto"]

Every box gets a clip of its own tone sequence, so the recording says which
clip played. The mod's log (voiceLog, MOD_VOICE_TEST) says what it did and
when. Everything written is made from game data and stays in
<voice>/pack/scenes and the boot test's directory.
"""

import json
import os
import shutil
import sys
from pathlib import Path

import numpy as np

import mod_voice_test as t
import pack_build

g = t.g
WORK = Path(g.VOICE) / "pack/scenes"
# three lengths in turn: a clip cut off at its predecessor's length would show
CLIP_SECONDS = (2.5, 6.0, 4.25)
BANNER_SECONDS = 12  # an area title's: long enough to leave the map under it
# (map, message) whose boxes get clips
MESSAGES = [("2000", 0x400B), ("2000", 0x4002), ("2000", 0x3000), ("2000", 0x4005), ("2030", 0x1001),
            ("2001", 0x1001), ("1000", 0xE000)]
# event scripts that the story's flags would not start now, by the offset of
# their first sound command in the map's message data
VOICED_2001 = 0x1BE
# a recorded line of the game: its sound number and stream number
GAME_SOUND, GAME_STREAM = 0x31E, 381
# the first tutorial battle's part of BTL/SYS.AFS:15
TUTORIAL = range(0xA0, 0x840)
HANDLES, HANDLE_BYTES = 0x3F6F80, 64 * 0x68
VOICE_HANDLE = (0x564F4943).to_bytes(4, "little")
LOG_ENTRIES = 256
failures = []


def check(ok, what):
    print(("  ok   " if ok else "  FAIL ") + what)
    if not ok:
        failures.append(what)


class World:
    def __init__(self):
        print("building")
        t.run("tools/docker.sh", "make", "-j16", "mod", "MOD=MOD_VOICE MOD_VOICE_TEST")
        self.images = {}
        self.symbol = t.symbols()
        self.battle = t.symbols("battle")
        self.make_pack()

    def make_pack(self):
        shutil.rmtree(WORK / "clips", ignore_errors=True)
        (WORK / "clips").mkdir(parents=True)
        t.run(sys.executable, "-B", "tools/voice/pack_build.py", "--out", WORK, "--clips", "/dev/null")
        manifest = g.read_jsonl(str(WORK / "script/manifest.jsonl"))
        self.boxes = {}  # id -> record
        for map_name, message in MESSAGES:
            for r in manifest:
                if r.get("map") == map_name and message in r.get("msg_ids", []) and r["kind"] == "dialogue":
                    self.boxes[r["id"]] = r
        self.tutorial = [r for r in manifest if r["kind"] == "tutorial" and r["offset"] in TUTORIAL]
        self.boxes.update((r["id"], r) for r in self.tutorial)
        self.wanted = [r for r in self.boxes.values() if r.get("voice_stream") is None]
        rows, self.refs, self.length = [], {}, {}
        for i, r in enumerate(self.wanted):
            path = WORK / f"clips/{i}.wav"
            self.length[r["id"]] = BANNER_SECONDS if r["map"] == "1000" else CLIP_SECONDS[i % len(CLIP_SECONDS)]
            t.tones(path, 1000 + i, self.length[r["id"]])
            self.refs[r["id"]] = t.reference(path)
            rows.append({"id": r["id"], "file": f"clips/{i}.wav"})
        g.write_atomic(str(WORK / "clips.jsonl"), "".join(json.dumps(x) + "\n" for x in rows))
        t.run(sys.executable, "-B", "tools/voice/pack_build.py", "--out", WORK, "--clips", WORK / "clips.jsonl")

    def image(self, map_name, pack=True):
        key = (map_name, pack)
        if key not in self.images:
            name = f"{map_name}-{'pack' if pack else 'nopack'}"
            files = WORK / ("files-" + name)
            shutil.rmtree(files, ignore_errors=True)
            t.run(sys.executable, "tools/debug_disc.py", files, "PROGRAM_NUM=0", f"start_map={map_name}")
            if pack:
                os.link(WORK / "VOICE.PAK", files / "VOICE.PAK")
            iso = t.ROOT / f"iso/scene-{name}.iso"
            t.run("make", "iso", "BUILDDIR=build/mod", f"FILES={files}", f"ISO_OUT={iso}")
            self.images[key] = iso
        return self.images[key]

    def at(self, name):
        return f"{self.symbol[name]:x}"

    def poke(self, name, value):
        return f"poke {self.at(name)} {t.address(value)}"

    def dump(self):
        """Steps that save the mod's state, log and the driver's handles."""
        return [f"peek {self.at('voiceStatus')} 56", f"peek {self.at('voiceLogCount')} 4",
                f"peek {self.at('voiceLog')} {LOG_ENTRIES * 16}", f"peek {HANDLES:x} {HANDLE_BYTES}"]

    def boot(self, name, map_name, steps, pack=True, timeout=300):
        """Runs the steps; returns a Run."""
        iso = self.image(map_name, pack)
        first = next(i for i, x in enumerate(steps) if x.startswith(("expect", "wait"))) + 1
        steps = steps[:first] + [f"peek {HANDLES:x} {HANDLE_BYTES}"] + steps[first:]
        command = ["tools/boot_test.sh", "--name", "scene-" + name, "--audio", "--timeout", str(timeout),
                   "--steps", "; ".join(steps), str(iso)]
        status = t.subprocess.run(command, cwd=t.ROOT).returncode
        check(status == 0, f"the {name} run reached every step")
        return Run(self, t.OUTPUT / ("scene-" + name), status == 0)


class Run:
    def __init__(self, world, out, complete):
        self.world, self.complete = world, complete
        audio = np.fromfile(out / "audio.raw", dtype="<f4")
        self.audio = audio[:len(audio) // 2 * 2].reshape(-1, 2).mean(axis=1).astype(np.float64)
        peeks = []
        if (out / "peek.txt").exists():
            peeks = [bytes.fromhex(x.split()[1]) for x in (out / "peek.txt").read_text().split("\n") if x]
        self.events, self.status, self.handles, self.ours = [], None, None, None
        if len(peeks) >= 5:
            baseline = peeks[0]
            status, count, log, handles = peeks[-4:]
            self.status = np.frombuffer(status, "<u4")
            count = int.from_bytes(count, "little")
            entries = np.frombuffer(log, "<u4").reshape(-1, 4)
            for i in range(max(0, count - LOG_ENTRIES), count):
                blank, kind, value, window = (int(x) for x in entries[i % LOG_ENTRIES])
                self.events.append(dict(blank=blank, kind=chr(kind & 0xFF), message=kind >> 16, value=value,
                                        flags=window & 0xFFFF, state=window >> 16 & 0xFF, map=window >> 24))
            if count > LOG_ENTRIES:
                print(f"  (the log dropped {count - LOG_ENTRIES} entries)")
            used = lambda h: sum(1 for o in range(0, HANDLE_BYTES, 0x68) if h[o + 4] != 0)
            self.handles = used(baseline), used(handles)
            self.ours = sum(1 for o in range(0, HANDLE_BYTES, 0x68)
                            if handles[o:o + 4] == VOICE_HANDLE and handles[o + 4] != 0)

    def log(self):
        """The mod's log, one event a word: kind, blanks since the first,
        value, window flags."""
        first = self.events[0]["blank"] if self.events else 0
        return " ".join(f"{e['kind']}+{e['blank'] - first}:{e['value']:x}/{e['flags']:x}" for e in self.events)

    def of(self, kind):
        return [e for e in self.events if e["kind"] == kind]

    def box(self, map_name, offset):
        for r in self.world.boxes.values():
            place = pack_build.place(r)
            if place and place[0] == int(map_name, 16) and place[1][0] <= offset <= place[1][1]:
                return r
        return None

    def starts(self, map_name):
        """[(start event, box, stop event or None)] in order."""
        out = []
        for i, e in enumerate(self.events):
            if e["kind"] == "S":
                stop = next((x for x in self.events[i + 1:] if x["kind"] in "PS"), None)
                out.append((e, self.box(map_name, e["value"]), stop if stop and stop["kind"] == "P" else None))
        return out

    def check_heard(self, map_name, started, least=0.45):
        """Each started clip must be in the recording, at its time."""
        found = []
        for e, box, _ in started:
            if box is None or box["id"] not in self.world.refs:
                check(False, f"the clip started at offset {e['value']} is a box of the pack")
                continue
            ref = self.world.refs[box["id"]]
            head = ref[int(np.argmax(np.abs(ref) > 0.05)):][:int(1.0 * t.RATE)]
            score, at = t.find(self.audio, head)
            found.append((score, at / t.RATE - e["blank"] / t.FRAMES, box["id"]))
        if not found:
            return
        lag = float(np.median([x[1] for x in found]))
        bad = [x[2] for x in found if x[0] < least or abs(x[1] - lag) > 0.4]
        check(not bad, f"{len(found) - len(bad)} of {len(found)} started clips are heard at their times "
              f"(correlation {min(x[0] for x in found):.2f} to {max(x[0] for x in found):.2f})")
        for x in found:
            if x[2] in bad:
                print(f"    {x[2]}: correlation {x[0]:.2f}, {x[1] - lag:+.2f} s")

    def check_whole(self, started):
        """A clip that was not stopped early must be heard to its end."""
        cut = []
        for a, box, b in started:
            ref = self.world.refs[box["id"]]
            length = len(ref) / t.RATE
            if b is None or seconds(a, b) < length:
                continue
            tail = ref[-int(0.6 * t.RATE):]
            head = ref[int(np.argmax(np.abs(ref) > 0.05)):][:int(1.0 * t.RATE)]
            at = t.find(self.audio, head)[1]
            part = self.audio[max(0, at + len(ref) - len(tail) - t.RATE // 2):at + len(ref) + t.RATE // 2]
            if len(part) < len(tail) or t.find(part, tail)[0] < 0.3:
                cut.append(f"{box['id']} ({length} s)")
        check(not cut, "clips that ran out were heard to their ends" + (f"; not {', '.join(cut)}" if cut else ""))

    def settled(self, handles=True):
        """Nothing is left playing, and no sound handle is left behind."""
        s = self.status
        check(s[t.ERROR] == 0, "sdPrepare never failed")
        check(s[t.PLAYING] == 0 and s[t.STARTS] == s[t.STOPS],
              f"nothing is left playing ({s[t.STARTS]} starts, {s[t.STOPS]} stops)")
        if handles:
            check(self.ours == 0 and self.handles[1] <= self.handles[0] + 1,
              f"no handle is left behind ({self.handles[0]} in use before, {self.handles[1]} after, "
                  f"{self.ours} of them the mod's)")


def seconds(a, b):
    return (b["blank"] - a["blank"]) / t.FRAMES


FIELD = ["expect field 60", "audio 1", "press cross", "audio 1.5"]


def scene_npc(world):
    """Talk to a person of the start town by walking there."""
    # holds are timed by the game's sound, so the walk is the same each run
    walk = ["hold up 1.5", "hold up 1.0", "hold left 1.0", "press cross"]
    steps = FIELD + walk + ["awaitmem 236cc0 0b40 10", "audio 1.5", "pressuntil cross 236cc0 ffff 1.6 90",
                            "audio 2"] + world.dump()
    run = world.boot("npc", "2000", steps)
    if not run.complete:
        return
    started = [x for x in run.starts("2000") if x[1] and x[1]["msg_ids"][0] == 0x400B]
    faces = {x[1]["speaker_hint"].get("face") for x in started}
    check(len(started) >= 3 and len(faces) >= 2, f"{len(started)} pages voiced, {len(faces)} speakers")
    print("    log:", run.log())
    first = next(i for i, e in enumerate(run.events) if e["kind"] == "S")
    check(run.status[12] == 1 and [e["kind"] for e in run.events[:first]] == ["M", "I"],
          f"the index was read once, as the map loaded ({run.status[11]} blanks), and no page waited for it")
    ids = [x[1]["id"] for x in started]
    check(len(set(ids)) == len(ids), "no clip was started twice")
    run.check_heard("2000", started)
    check(all(x[2] for x in started)
          and all(seconds(x[0], x[2]) < world.length[x[1]["id"]] for x in started[:-1]),
          "each clip stopped when its page was left")
    run.settled()


def scene_auto(world):
    """A message whose pages go on without a button."""
    steps = FIELD + [world.poke("voiceAuto", 1), "audio 0.3", world.poke("voiceRequest", 0x4002),
                     "audio 1", "awaitmem 236cc0 ffff 120", "audio 3"] + world.dump()
    run = world.boot("auto", "2000", steps)
    if not run.complete:
        return
    print("    log:", run.log())
    started = [x for x in run.starts("2000") if x[1] and x[1]["msg_ids"][0] == 0x4002]
    check(len(started) >= 3, f"{len(started)} pages voiced without a press")
    run.check_heard("2000", started)
    run.check_whole(started)
    held = [(seconds(a, b), world.length[x["id"]]) for a, x, b in started if b]
    print("    held / clip length:", ", ".join(f"{h:.2f}/{n}" for h, n in held))
    check(len(held) == len(started) and all(n - 0.2 <= h < n + 1.5 for h, n in held),
          f"every page waited for its own clip; {run.status[10]} holds")
    run.settled()


def scene_skip_auto(world):
    """A press leaves a held page at once."""
    steps = FIELD + [world.poke("voiceAuto", 1), "audio 0.3", world.poke("voiceRequest", 0x4002),
                     "audio 1", "pressuntil cross 236cc0 ffff 1.2 60", "audio 2"] + world.dump()
    run = world.boot("skip-auto", "2000", steps)
    if not run.complete:
        return
    started = [x for x in run.starts("2000") if x[1] and x[1]["msg_ids"][0] == 0x4002]
    short = [x for a, x, b in started if b and seconds(a, b) < world.length[x["id"]] - 0.5]
    check(len(started) >= 3 and len(short) >= 2,
          f"{len(short)} of {len(started)} held pages were left early by a press")
    run.settled()


def scene_voiced(world):
    """A scene with the game's recorded voice."""
    streams = [386, 387]  # what of it plays when started like this  # the scene's, by stream number
    index = {r["index_entry"]["number"]: r["id"] for r in g.read_jsonl(str(Path(g.VOICE) / "orig/index.jsonl"))
             if r["index_entry"]["type"] == "stz"}
    recorded = {s: t.reference(Path(g.VOICE) / f"orig/{index[s]}.wav") for s in streams}
    heard, runs = {}, {}
    for pack in (True, False):
        steps = ["wait 14", "audio 1", world.poke("voiceScript", VOICED_2001), "audio 45",
                 "audio 3"] + world.dump()
        name = "voiced" if pack else "voiced-control"
        run = world.boot(name, "2001", steps, pack=pack, timeout=400)
        if not run.complete:
            return
        scores = {}
        for s, ref in recorded.items():
            head = ref[int(np.argmax(np.abs(ref) > 0.05)):]
            parts = [head[i:i + t.RATE] for i in range(0, max(1, len(head) - t.RATE), t.RATE)]
            parts = [p for p in parts if np.linalg.norm(p) > 0.02 * np.sqrt(len(p))]
            found = [t.find(run.audio, p)[0] for p in parts]
            scores[s] = sum(x > 0.45 for x in found) / max(1, len(found))
        heard[pack], runs[pack] = scores, run
        if not pack:
            continue
        print("    log:", run.log())
        started = run.starts("2001")
        voiced = [x for x in started if x[1] and x[1].get("voice_stream") is not None]
        unknown = [x for x in started if x[1] is None]
        check(not voiced and not unknown, f"no clip started on a box with a recorded line "
              f"({run.status[t.STARTS]} starts)")
        run.settled(handles=False)
    check(runs[True].ours == 0 and runs[True].handles[1] <= runs[False].handles[1],
          f"no more handles in use than without the pack ({runs[True].handles[1]} and "
          f"{runs[False].handles[1]})")
    for s in streams:
        check(heard[False][s] > 0.5 and heard[True][s] >= heard[False][s] - 0.1,
              f"recorded stream {s}: {heard[True][s]:.0%} of it heard with the pack, "
              f"{heard[False][s]:.0%} without")


def scene_yield(world):
    """The game's own voice on the channel: the mod keeps out of its way, and
    takes up again after it."""
    index = {r["index_entry"]["number"]: r["id"] for r in g.read_jsonl(str(Path(g.VOICE) / "orig/index.jsonl"))
             if r["index_entry"]["type"] == "stz"}
    ref = t.reference(Path(g.VOICE) / f"orig/{index[GAME_STREAM]}.wav")
    length = len(ref) / t.RATE
    steps = FIELD + [  # first the game speaks, then a message opens
        world.poke("voiceGame", GAME_SOUND), "audio 1", world.poke("voiceRequest", 0x4002), "audio 2",
        f"peek {world.at('voiceStatus')} 56", f"audio {length:.0f}", "press cross", "audio 2",
        # then the game speaks over a clip of ours
        world.poke("voiceGame", GAME_SOUND), f"audio {length + 1:.0f}",
        "pressuntil cross 236cc0 ffff 1.5 60", "audio 2"] + world.dump()
    heard = {}
    for pack in (True, False):
        run = world.boot("yield" if pack else "yield-control", "2000", steps, pack=pack)
        if not run.complete:
            return
        head = ref[int(np.argmax(np.abs(ref) > 0.05)):]
        parts = [head[i:i + t.RATE] for i in range(0, len(head) - t.RATE, t.RATE)]
        parts = [p for p in parts if np.linalg.norm(p) > 0.02 * np.sqrt(len(p))]
        audio, counts = run.audio.copy(), []
        first = t.find(audio, parts[0])[1]
        audio[first:first + t.RATE] = 0
        second = t.find(audio, parts[0])[1]
        for begin in sorted((first, second)):  # the line is played twice
            counts.append(sum(t.find(run.audio[max(0, begin + i * t.RATE - t.RATE // 2):
                                               begin + (i + 1) * t.RATE + t.RATE // 2], p)[0] > 0.3
                              for i, p in enumerate(parts)))
        heard[pack] = counts
        if pack:
            print("    log:", run.log())
            busy, started = run.of("B"), run.starts("2000")
            check(len(busy) >= 1, "no clip was started while the game's voice had the channel")
            check(len(started) >= 1, f"clips again afterwards ({len(started)})")
            run.settled()
    for turn, a, b in zip(("first", "second"), heard[True], heard[False]):
        check(a >= b, f"the game's line the {turn} time: {a} of its seconds heard with the pack, {b} without")


def scene_choice(world):
    """Pages around a choice menu."""
    steps = FIELD + [world.poke("voiceRequest", 0x3000), "audio 1.5",
                     "pressuntil cross 236cc0 ffff 1.5 120", "audio 2"] + world.dump()
    run = world.boot("choice", "2000", steps)
    if not run.complete:
        return
    started = [x for x in run.starts("2000") if x[1] and x[1]["msg_ids"][0] == 0x3000]
    check(len(started) >= 2, f"{len(started)} pages voiced around the choice")
    run.check_heard("2000", started)
    check(all(x[2] for x in started), "every clip was stopped")
    run.settled()


def scene_skip(world):
    """Press through a long message as fast as it goes."""
    steps = FIELD + [world.poke("voiceRequest", 0x4005), "audio 0.5",
                     "pressuntil cross 236cc0 ffff 0.25 90", "audio 3"] + world.dump()
    run = world.boot("skip", "2000", steps)
    if not run.complete:
        return
    check(run.status[t.STARTS] >= 4, f"{run.status[t.STARTS]} clips started while skipping")
    run.settled()


def scene_menu(world):
    """The menu buttons while a clip plays, and the menu itself after it."""
    # start opens the menu, which a message that waits for a press holds off
    steps = FIELD + [world.poke("voiceRequest", 0x4002), "audio 1", "press start", "audio 1.5", "shot during",
                     "pressuntil cross 236cc0 ffff 1.2 60", "audio 1", "press start", "audio 3", "shot menu",
                     "press circle", "audio 1", "press circle", "audio 2", world.poke("voiceRequest", 0x4002),
                     "audio 1.5", "pressuntil cross 236cc0 ffff 1.2 60", "audio 2"] + world.dump()
    run = world.boot("menu", "2000", steps)
    if not run.complete:
        return
    started = [x for x in run.starts("2000") if x[1] and x[1]["msg_ids"][0] == 0x4002]
    check(len(started) >= 4, f"{len(started)} pages voiced, before and after the menu")
    run.check_heard("2000", started)
    run.settled()


def scene_leave(world):
    """Leave a map while a clip plays: out of the town to the world map, whose
    area title is opened (it closes by itself, and waits for its clip), and
    straight back under it."""
    steps = FIELD + ["hold down 6", "awaitmem 239828 0010 30", "audio 2",
                     world.poke("voiceRequest", 0xE000), "audio 2",
                     "hold up 3", "audio 1", "press cross",
                     "awaitmem 239828 0020 30", "audio 3", world.poke("voiceRequest", 0x4002),
                     "audio 1.5", "pressuntil cross 236cc0 ffff 1.5 60", "audio 2"] + world.dump()
    run = world.boot("leave", "2000", steps)
    if not run.complete:
        return
    print("    log:", run.log())
    title = [x for x in run.starts("1000") if x[1] and x[1]["map"] == "1000"]
    check(len(title) == 1, "the area title's clip started on the world map")
    check(all(x[2] and seconds(x[0], x[2]) > 2 for x in title), "the title stayed up for its clip")
    left = [x for x in title if x[2] and seconds(x[0], x[2]) < BANNER_SECONDS - 1]
    check(len(left) == len(title), "it had stopped by the time the town loaded")
    later = [x for x in run.starts("2000") if x[1] and x[1]["msg_ids"][0] == 0x4002]
    check(len(later) >= 2, f"{len(later)} pages voiced back in the town (its index loaded again)")
    run.check_heard("2000", later)
    run.settled()


def scene_battle(world):
    """From a message with a clip into a tutorial battle. A test build gives
    the battle started this way the first tutorial's number."""
    steps = ["wait 14", "audio 1", world.poke("voiceRequest", 0x4002), "audio 1.5",
                     # the field loads the battle program over itself, as for any
                     # encounter
                     world.poke("voiceBattle", 1), "awaitmem 165674 65000000 60", "audio 25",
                     "shot first"]
    for i in range(14):
        steps += ["press cross", "audio 7"]
    steps += [f"peek {world.battle['voiceStatus']:x} 56", f"peek {world.battle['voiceLogCount']:x} 4",
              f"peek {world.battle['voiceLog']:x} {LOG_ENTRIES * 16}", f"peek {HANDLES:x} {HANDLE_BYTES}"]
    run = world.boot("battle", "2410", steps, timeout=600)
    if not run.complete:
        return
    print("    log:", " ".join(f"{e['kind']}:{e['value']:x}/{e['message']:x}/{e['flags']:x}" for e in run.events))
    started = run.starts(f"{pack_build.BATTLE_MAP:x}")
    pages = run.of("L")
    check(len(started) >= 4, f"{len(started)} of {len(pages)} tutorial pages drawn got a clip")
    check(all(x[1] for x in started) and len({x[1]["id"] for x in started if x[1]}) == len(started),
          "each was its own box's, once")
    run.check_heard(f"{pack_build.BATTLE_MAP:x}", [x for x in started if x[1]])
    check(all(x[2] for x in started[:-1]), "each clip stopped when its page was left")
    s = run.status
    check(s[t.ERROR] == 0, "sdPrepare never failed")
    print(f"    index load: {s[11]} blanks, {s[12]} loads; {s[t.STARTS]} starts, {s[t.STOPS]} stops; "
          f"handles {run.handles}, ours {run.ours}")


SCENES = {"npc": scene_npc, "auto": scene_auto, "skip-auto": scene_skip_auto, "voiced": scene_voiced,
          "yield": scene_yield,
          "choice": scene_choice, "skip": scene_skip, "menu": scene_menu, "leave": scene_leave,
          "battle": scene_battle}


def main():
    names = sys.argv[1:] or list(SCENES)
    world = World()
    for name in names:
        print(f"== {name}")
        SCENES[name](world)
    if failures:
        sys.exit(f"{len(failures)} checks failed")
    print("voice scenes passed")


if __name__ == "__main__":
    main()
