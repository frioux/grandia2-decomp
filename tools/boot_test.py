#!/usr/bin/env python3
"""Boot a disc image in the PCSX2 libretro core, unattended and off screen,
play a script of button presses, and check what is on the screen.

    tools/boot_test.sh [options] IMAGE.iso

RetroArch runs inside `gamescope --backend headless`, so no window appears on
the desktop, and button presses are injected only into gamescope's private X
server. It has its own configuration, saves and blank memory cards under
--dir. The run always ends: each wait has a limit and the whole process group
is killed after --timeout seconds.

Steps, separated by ';' (keys: start select cross circle square triangle up
down left right l1 r1):

    title [SECONDS]          wait for the title screen (the reference image)
    press KEY [N [GAP]]      press a button N times, GAP seconds apart
    hold KEY SECONDS         hold a button down for SECONDS of game audio
    wait SECONDS
    shot NAME                save NAME.png
    expect NAME [SECONDS]    wait until the screen looks like reference NAME
    differs NAME             fail if the screen still looks like shot NAME
    until KEY NAME [SECONDS] press KEY every 1.5 s until reference NAME shows
    peek ADDRESS BYTES       print emulated memory (hex), also to peek.txt
    poke ADDRESS HEX         write emulated memory
    awaitmem ADDRESS HEX [SECONDS]
                             wait until the memory at ADDRESS reads HEX
    watch SECONDS ADDRESS:BYTES...
                             poll the memory, printing (and appending to
                             watch.txt) a line each time any of it changes
    pressuntil KEY ADDRESS HEX GAP [SECONDS]
                             press KEY, then wait for GAP seconds of audio,
                             until the memory at ADDRESS reads HEX (--audio)
    mark NAME                record NAME and how much audio there is so far
    audio SECONDS            wait until that much more has been played (game
                             time, which runs ahead of the clock here)
                             (both need --audio)

With --audio, everything the game plays is written to DIR/out/NAME/audio.raw
(32-bit float stereo, 48000 Hz), through a private ALSA configuration: no sound
server is involved and nothing is heard.

References are screenshots of the original disc, DIR/refs/NAME.png: take them
with `shot` steps and copy the good ones there. The title screen shows for
only about 3 s before the intro movie, so take a series of shots from 10 s on
and pick one.
"""

import argparse
import ctypes
import fcntl
import os
import re
import shutil
import signal
import struct
import subprocess
import sys
import time
import zlib
from pathlib import Path

KEYS = {  # button: (RetroArch bind name, key name there, X keysym)
    "start": ("start", "enter", 0xFF0D), "select": ("select", "backspace", 0xFF08),
    "cross": ("b", "z", ord("z")), "circle": ("a", "x", ord("x")),
    "square": ("y", "a", ord("a")), "triangle": ("x", "s", ord("s")),
    "up": ("up", "up", 0xFF52), "down": ("down", "down", 0xFF54),
    "left": ("left", "left", 0xFF51), "right": ("right", "right", 0xFF53),
    "l1": ("l", "q", ord("q")), "r1": ("r", "w", ord("w")),
}
SHOT_KEY = 0xFFC5  # F8
AUDIO_RATE = 48000
GRID = 32, 24
# mean difference of grid cells (0-255) under which two screens are the same
SAME = 12.0
FAULTS = re.compile(r"TLB Miss|Address Error|Bus Error|Reserved Instruction|"
                    r"BIOS.*exception|Segmentation", re.I)


# --- images -----------------------------------------------------------------

def read_png(path):
    """(width, height, rows of RGB bytes) of an 8-bit RGB or RGBA PNG."""
    data = Path(path).read_bytes()
    pos, idat = 8, b""
    while pos < len(data):
        n, kind = struct.unpack_from(">I4s", data, pos)
        body = data[pos + 8:pos + 8 + n]
        if kind == b"IHDR":
            width, height, depth, colour = struct.unpack_from(">IIBB", body)
            if depth != 8 or colour not in (2, 6):
                raise ValueError(f"{path}: unsupported PNG")
            bpp = 3 if colour == 2 else 4
        elif kind == b"IDAT":
            idat += body
        pos += 12 + n
    raw = zlib.decompress(idat)
    stride = width * bpp
    rows, prior = [], bytearray(stride)
    for y in range(height):
        kind = raw[y * (stride + 1)]
        row = bytearray(raw[y * (stride + 1) + 1:(y + 1) * (stride + 1)])
        if kind == 1:
            for i in range(bpp, stride):
                row[i] = (row[i] + row[i - bpp]) & 0xFF
        elif kind == 2:
            row = bytearray((a + b) & 0xFF for a, b in zip(row, prior))
        elif kind == 3:
            for i in range(stride):
                left = row[i - bpp] if i >= bpp else 0
                row[i] = (row[i] + ((left + prior[i]) >> 1)) & 0xFF
        elif kind == 4:
            for i in range(stride):
                a = row[i - bpp] if i >= bpp else 0
                b = prior[i]
                c = prior[i - bpp] if i >= bpp else 0
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                row[i] = (row[i] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 0xFF
        rows.append(row)
        prior = row
    return width, height, [r if bpp == 3 else bytes(v for i, v in enumerate(r) if i % 4 != 3) for r in rows]


def signature(path):
    """The image as a small grid of average colours."""
    width, height, rows = read_png(path)
    out = []
    for gy in range(GRID[1]):
        ys = range(gy * height // GRID[1], (gy + 1) * height // GRID[1], 2)
        for gx in range(GRID[0]):
            x0, x1 = gx * width // GRID[0], (gx + 1) * width // GRID[0]
            for c in range(3):
                values = [v for y in ys for v in rows[y][x0 * 3 + c:x1 * 3:6]]
                out.append(sum(values) / len(values))
    return out


def distance(a, b):
    return sum(abs(x - y) for x, y in zip(a, b)) / len(a)


# --- inside gamescope -------------------------------------------------------

class Keyboard:
    def __init__(self):
        self.x = ctypes.CDLL("libX11.so.6")
        self.t = ctypes.CDLL("libXtst.so.6")
        self.x.XOpenDisplay.restype = ctypes.c_void_p
        self.display = ctypes.c_void_p(self.x.XOpenDisplay(None))
        if not self.display:
            raise RuntimeError("no X display inside gamescope")
        self.x.XKeysymToKeycode.argtypes = [ctypes.c_void_p, ctypes.c_ulong]

    def code(self, keysym):
        return self.x.XKeysymToKeycode(self.display, keysym)

    def key(self, code, down):
        self.t.XTestFakeKeyEvent(self.display, code, down, ctypes.c_ulong(0))
        self.x.XFlush(self.display)

    def tap(self, keysym, held=0.15):
        for down in (1, 0):
            self.key(self.code(keysym), down)
            time.sleep(held if down else 0.05)


class Failed(Exception):
    pass


class Session:
    def __init__(self, args, out):
        self.args = args
        self.out = out
        self.refs = args.dir / "refs"
        self.keys = Keyboard()
        self.emulator = subprocess.Popen(
            ["env", f"LD_LIBRARY_PATH={args.dir / 'lib'}", str(args.retroarch / "retroarch"),
             "--verbose", "--config", str(out / "retroarch.cfg"),
             "-L", str(args.retroarch / "cores/pcsx2_libretro.so"), str(args.image)],
            stdout=open(out / "retroarch.log", "w"), stderr=subprocess.STDOUT,
            env=dict(os.environ, **({"ALSA_CONFIG_PATH": str(out / "asound.conf")} if args.audio else {})))
        self.start = time.monotonic()
        self.taken = 0

    def say(self, text):
        print(f"[{time.monotonic() - self.start:6.1f}s] {text}", flush=True)

    def mappings(self, address, count):
        """Where the emulated memory [address, address + count) is in the
        emulator's address space, as (address there, bytes) pieces. PCSX2
        keeps EE RAM at the start of a shared memory object, which it maps in
        pieces; the emulator is our child, so /proc lets us read it."""
        maps = []
        for line in open(f"/proc/{self.emulator.pid}/maps"):
            fields = line.split()
            if len(fields) > 5 and fields[5].startswith("/dev/shm/pcsx2") and fields[1][0] == "r":
                first, last = (int(x, 16) for x in fields[0].split("-"))
                maps.append((int(fields[2], 16), int(fields[2], 16) + last - first, first))
        while count:
            for start, end, at in maps:
                if start <= address < end:
                    n = min(count, end - address)
                    yield at + address - start, n
                    address, count = address + n, count - n
                    break
            else:
                raise Failed(f"emulated memory {address:x} is not mapped (yet)")

    def read_memory(self, address, count):
        with open(f"/proc/{self.emulator.pid}/mem", "rb", buffering=0) as mem:
            out = b""
            for at, n in self.mappings(address, count):
                mem.seek(at)
                out += mem.read(n)
        return out

    def write_memory(self, address, data):
        # through the shared memory object: the recompiler write-protects the
        # emulator's own mapping of pages it has compiled code from
        fds = f"/proc/{self.emulator.pid}/fd"
        for fd in os.listdir(fds):
            try:
                if os.readlink(f"{fds}/{fd}").startswith("/dev/shm/pcsx2"):
                    with open(f"{fds}/{fd}", "r+b", buffering=0) as mem:
                        mem.seek(address)
                        mem.write(data)
                    return
            except FileNotFoundError:
                pass
        with open(f"/proc/{self.emulator.pid}/mem", "r+b", buffering=0) as mem:
            for at, n in self.mappings(address, len(data)):
                mem.seek(at)
                mem.write(data[:n])
                data = data[n:]

    def capture(self):
        """A screenshot of the running game."""
        if self.emulator.poll() is not None:
            raise Failed(f"RetroArch exited with status {self.emulator.returncode}")
        raw = self.out / "raw"
        for stale in raw.glob("*.png"):
            stale.unlink()
        limit = time.monotonic() + 8
        tapped = 0.0
        while time.monotonic() < limit:
            # a press is lost if the frame it falls in takes too long
            if time.monotonic() - tapped > 1.0:
                self.keys.tap(SHOT_KEY, 0.1)
                tapped = time.monotonic()
            for path in raw.glob("*.png"):
                # wait for the writer to finish
                if path.read_bytes().endswith(b"IEND\xaeB`\x82"):
                    # the name has one-second resolution: move it out of the
                    # way, or the next screenshot would look like this one
                    self.taken += 1
                    return path.rename(self.out / "raw" / "taken" / f"{self.taken:04}.png")
            time.sleep(0.05)
        return None

    def screen(self):
        limit = time.monotonic() + 60
        while time.monotonic() < limit:
            path = self.capture()
            if path:
                return path
            time.sleep(1)
        raise Failed("no screenshot: the emulator is not producing frames")

    def expect(self, name, seconds, press=None):
        ref = self.refs / f"{name}.png"
        if not ref.is_file():
            raise Failed(f"no reference {ref}: take a shot on the original disc and copy it there")
        want = signature(ref)
        limit = time.monotonic() + seconds
        best = 255.0
        while True:
            if press:
                self.keys.tap(KEYS[press][2])
                time.sleep(1.2)
            else:
                time.sleep(0.3)
            path = self.screen()
            d = distance(signature(path), want)
            with open(self.out / "samples.txt", "a") as log:
                log.write(f"{time.monotonic() - self.start:.1f} {name} {d:.1f}\n")
            best = min(best, d)
            if d < SAME:
                break
            if time.monotonic() >= limit:
                shutil.copy(path, self.out / f"missed-{name}.png")
                raise Failed(f"'{name}' did not appear in {seconds:g} s (closest {best:.1f}); "
                             f"last screen in {self.out / f'missed-{name}.png'}")
            path.unlink()
        shutil.copy(path, self.out / f"{name}.png")
        self.say(f"reached '{name}' (difference {d:.1f})")

    def run(self, step):
        word, *rest = step.split()
        if word == "title":
            self.expect("title", float(rest[0]) if rest else 120)
        elif word == "expect":
            self.expect(rest[0], float(rest[1]) if len(rest) > 1 else 60)
        elif word == "until":
            self.expect(rest[1], float(rest[2]) if len(rest) > 2 else 90, press=rest[0])
        elif word == "press":
            for i in range(int(rest[1]) if len(rest) > 1 else 1):
                if i:
                    time.sleep(float(rest[2]) if len(rest) > 2 else 1.0)
                self.keys.tap(KEYS[rest[0]][2])
            self.say(f"pressed {' '.join(rest)}")
        elif word == "hold":
            code = self.keys.code(KEYS[rest[0]][2])
            self.keys.key(code, 1)
            try:
                self.run(f"audio {rest[1]}")
            finally:
                self.keys.key(code, 0)
        elif word == "peek":
            data = self.read_memory(int(rest[0], 16), int(rest[1], 0))
            self.say(f"peek {rest[0]}: {data.hex()}")
            with open(self.out / "peek.txt", "a") as log:
                log.write(f"{rest[0]} {data.hex()}\n")
        elif word == "poke":
            data = bytes.fromhex(rest[1])
            self.write_memory(int(rest[0], 16), data)
            self.say(f"poke {rest[0]} {rest[1]}")
        elif word == "awaitmem":
            want = bytes.fromhex(rest[1])
            limit = time.monotonic() + (float(rest[2]) if len(rest) > 2 else 60)
            while True:
                try:
                    data = self.read_memory(int(rest[0], 16), len(want))
                except Failed:
                    data = None  # not loaded yet
                if data == want:
                    break
                if time.monotonic() > limit:
                    raise Failed(f"memory at {rest[0]} did not become {rest[1]} "
                                 f"(it is {data.hex() if data is not None else 'unreadable'})")
                time.sleep(0.05)
            self.say(f"memory at {rest[0]} is {rest[1]}")
        elif word == "watch":
            spans = [(int(a, 16), int(n, 0)) for a, n in (x.split(":") for x in rest[1:])]
            limit, last = time.monotonic() + float(rest[0]), None
            while time.monotonic() < limit:
                try:
                    now = " ".join(self.read_memory(a, n).hex() for a, n in spans)
                except Failed:
                    now = "unmapped"
                if now != last:
                    self.say(f"watch {now}")
                    with open(self.out / "watch.txt", "a") as log:
                        log.write(f"{time.monotonic() - self.start:.2f} {now}\n")
                    last = now
                time.sleep(0.1)
        elif word == "pressuntil":
            want = bytes.fromhex(rest[2])
            limit = time.monotonic() + (float(rest[4]) if len(rest) > 4 else 120)
            count = 0
            while self.read_memory(int(rest[1], 16), len(want)) != want:
                if time.monotonic() > limit:
                    raise Failed(f"memory at {rest[1]} did not become {rest[2]} after {count} presses")
                self.keys.tap(KEYS[rest[0]][2])
                count += 1
                self.run(f"audio {rest[3]}")
            self.say(f"pressed {rest[0]} {count} times until {rest[1]} was {rest[2]}")
        elif word == "audio":
            raw = self.out / "audio.raw"
            want = raw.stat().st_size + int(float(rest[0]) * AUDIO_RATE) * 8
            limit = time.monotonic() + 30 + float(rest[0]) * 3
            while raw.stat().st_size < want:
                if time.monotonic() > limit or self.emulator.poll() is not None:
                    raise Failed("the emulator stopped producing sound")
                time.sleep(0.02)
        elif word == "mark":
            size = (self.out / "audio.raw").stat().st_size
            with open(self.out / "marks.txt", "a") as log:
                log.write(f"{rest[0]} {size // 8}\n")
            self.say(f"mark {rest[0]} at audio sample {size // 8}")
        elif word == "wait":
            time.sleep(float(rest[0]))
        elif word == "shot":
            path = self.screen()
            shutil.copy(path, self.out / f"{rest[0]}.png")
            self.say(f"shot {rest[0]}: mean brightness {sum(signature(path)) / (GRID[0] * GRID[1] * 3):.1f}")
        elif word == "differs":
            d = distance(signature(self.screen()), signature(self.out / f"{rest[0]}.png"))
            if d < SAME:
                raise Failed(f"the screen is still '{rest[0]}' (difference {d:.1f})")
            self.say(f"screen differs from '{rest[0]}' ({d:.1f})")
        else:
            raise Failed(f"unknown step: {step}")

    def close(self):
        if self.emulator.poll() is None:
            self.emulator.terminate()
            try:
                self.emulator.wait(15)
            except subprocess.TimeoutExpired:
                self.emulator.kill()
                self.emulator.wait()


def inner(args, out):
    session = Session(args, out)
    status = "PASS"
    try:
        for step in args.steps.split(";"):
            if step.strip():
                session.run(step.strip())
    except Failed as e:
        status = f"FAIL: {e}"
    finally:
        session.close()
    faults = [line for line in (out / "retroarch.log").read_text(errors="replace").splitlines()
              if FAULTS.search(line)]
    if faults:
        session.say(f"{len(faults)} fault lines in retroarch.log, first: {faults[0][:200]}")
        if status == "PASS":
            status = "FAIL: the emulator reported faults"
    (out / "result.tmp").write_text(status + "\n")
    (out / "result.tmp").rename(out / "result")
    # gamescope tends to segfault if it shuts down by itself, which lands in the
    # machine's crash reports: wait to be killed instead
    time.sleep(30)


# --- outside ----------------------------------------------------------------

def prepare(args, out):
    """Libraries, BIOS, configuration: everything the run needs, apart from
    the user's own RetroArch setup."""
    lib = args.dir / "lib"
    lib.mkdir(parents=True, exist_ok=True)
    steam = Path.home() / ".local/share/Steam/steamapps/common"
    runtime = steam / "SteamLinuxRuntime/steam-runtime/usr/lib/x86_64-linux-gnu"
    wanted = {"libCg.so": [runtime], "libCgGL.so": [runtime],
              "libmist.so": [args.retroarch, steam / "RetroArch"]}
    for name, places in wanted.items():
        link = lib / name
        if not link.exists():
            found = next((p / name for p in places if (p / name).is_file()), None)
            if found:
                link.symlink_to(found)
    system = args.dir / "system"
    bios = system / "pcsx2/bios"
    bios.mkdir(parents=True, exist_ok=True)
    for source in (args.retroarch / "system/pcsx2/bios").glob("scph39001.*"):
        if not (bios / source.name).exists():
            shutil.copy(source, bios / source.name)
    shutil.rmtree(system / "pcsx2/memcards", ignore_errors=True)
    shutil.rmtree(out, ignore_errors=True)
    (out / "raw/taken").mkdir(parents=True)
    config = {
        "system_directory": system, "savefile_directory": out / "saves",
        "savestate_directory": out / "states", "screenshot_directory": out / "raw",
        "core_options_path": out / "core.opt", "rgui_config_directory": out / "config",
        "playlist_directory": out / "playlists", "config_save_on_exit": "false",
        "video_driver": "gl", "video_vsync": "false", "video_fullscreen": "true",
        "video_gpu_screenshot": "false", "video_font_enable": "false",
        "audio_driver": "null", "input_driver": "x", "input_joypad_driver": "null",
        "input_screenshot": "f8", "pause_nonactive": "false", "menu_driver": "rgui",
        "history_list_enable": "false",
    }
    if args.audio:
        config.update({"audio_driver": "alsa", "audio_out_rate": str(AUDIO_RATE), "audio_rate_control": "false",
                       "audio_latency": "64", "audio_sync": "true", "audio_volume": "0.0"})
        (out / "asound.conf").write_text(
            "pcm.!default {\n  type file\n  slave.pcm { type null }\n"
            f'  file "{out / "audio.raw"}"\n  format "raw"\n}}\n')
    for bind, name, _ in KEYS.values():
        config[f"input_player1_{bind}"] = name
    (out / "retroarch.cfg").write_text("".join(f'{k} = "{v}"\n' for k, v in config.items()))
    (out / "core.opt").write_text('pcsx2_bios = "scph39001.bin"\npcsx2_fastboot = "enabled"\n')


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("image", type=Path)
    p.add_argument("--steps", default="title")
    p.add_argument("--name", default="boot", help="output goes to DIR/out/NAME")
    p.add_argument("--dir", type=Path, default=Path.home() / "grandia2/work/isotest")
    p.add_argument("--retroarch", type=Path, default=Path.home() / "retroarch")
    p.add_argument("--timeout", type=float, default=300, help="seconds for the whole run")
    p.add_argument("--audio", action="store_true", help="record what is played (see above)")
    p.add_argument("--inner", action="store_true", help=argparse.SUPPRESS)
    args = p.parse_args()
    args.image = args.image.resolve()
    args.dir = args.dir.resolve()
    out = args.dir / "out" / args.name
    if args.inner:
        return inner(args, out)

    if not args.image.is_file():
        sys.exit(f"{args.image}: no such file")
    args.dir.mkdir(parents=True, exist_ok=True)
    lock = open(args.dir / "lock", "w")
    fcntl.flock(lock, fcntl.LOCK_EX)  # one emulator at a time
    prepare(args, out)
    began = time.monotonic()
    command = ["gamescope", "--backend", "headless", "-w", "640", "-h", "480", "-W", "640", "-H", "480", "--",
               sys.executable, str(Path(__file__).resolve()), "--inner", *sys.argv[1:]]
    with open(out / "gamescope.log", "w") as log:
        process = subprocess.Popen(command, stdout=subprocess.PIPE, stderr=log,
                                   text=True, errors="replace", start_new_session=True)

        def stop(*_):
            try:
                os.killpg(process.pid, signal.SIGKILL)
            except ProcessLookupError:
                pass

        signal.signal(signal.SIGTERM, lambda *_: (stop(), sys.exit(1)))
        signal.signal(signal.SIGHUP, lambda *_: (stop(), sys.exit(1)))
        try:
            while process.poll() is None and not (out / "result").is_file():
                if time.monotonic() - began > args.timeout:
                    (out / "result").write_text(f"FAIL: killed after {args.timeout:g} s\n")
                    break
                time.sleep(0.2)
        finally:
            stop()
        stdout = process.communicate()[0]
    print("".join(line + "\n" for line in stdout.splitlines() if re.match(r"\[ *[\d.]+s\]", line)), end="")
    result = (out / "result").read_text().strip() if (out / "result").is_file() else \
        "FAIL: the test did not finish (see gamescope.log)"
    print(f"{result}  ({time.monotonic() - began:.0f} s, output in {out})")
    sys.exit(0 if result == "PASS" else 1)


if __name__ == "__main__":
    main()
