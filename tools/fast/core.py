"""The fast compile-and-score engine behind check.py, permute.py, levers.py and
sweep.py.

Everything done per candidate is in g2score.c: cc1 and ee-as run directly (no
gcc driver, objcopy, readelf, shell or container), the object is read in
process, relocations are applied and the words scored against the disc. This
module finds the originals, feeds the engine and shows differences.
`check.py --all <binary>` proves it against the tree.

It runs on any x86 Linux with gcc and 32-bit glibc; remote.py takes care of
getting there from elsewhere.
"""

import difflib
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import threading
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import compile as compile_py  # noqa: E402
from binaries import BY_NAME, with_shared_functions  # noqa: E402
from match import symbol_table  # noqa: E402

CC1 = ROOT / "tools/compilers/ee-gcc2.9-991111-01/lib/gcc-lib/ee/2.9-ee-991111-01/cc1"
# the earlier build, for a file that says `#pragma cc 991111`
CC1_OLD = ROOT / "tools/compilers/ee-gcc2.9-991111/lib/gcc-lib/ee/2.9-ee-991111/cc1"


def cc1_of(text):
    return CC1_OLD if compile_py.OLD_CC.search(text) else CC1
AS = ROOT / "tools/compilers/ee-gcc2.96/bin/ee-as"
# the 1999 assembler, for the files that say `#pragma oldas`
OLD_AS = ROOT / "tools/compilers/ee-gcc2.9-991111-01/ee/bin/as"
SOURCE = ROOT / "tools/fast/g2score.c"
FIXUPS = ROOT / "tools/fast/g2fix.h"
ENGINE = ROOT / "build/fast/g2score"

FAILED = 1_000_000      # does not compile, or does not define the function


def default_jobs():
    """Half the cores: other work shares the build machine."""
    return int(os.environ.get("FAST_JOBS", 0)) or max(1, (os.cpu_count() or 2) // 2)


def can_compile():
    return sys.platform == "linux" and os.access(CC1, os.X_OK) and os.access(AS, os.X_OK)


def build_engine():
    if ENGINE.exists() and ENGINE.stat().st_mtime >= max(SOURCE.stat().st_mtime, FIXUPS.stat().st_mtime):
        return
    if not shutil.which("gcc"):
        sys.exit("the fast tools need gcc (run them on the build machine, outside the container)")
    ENGINE.parent.mkdir(parents=True, exist_ok=True)
    part = f"{ENGINE}.{os.getpid()}"
    subprocess.run(["gcc", "-O2", "-Wall", "-pthread", "-o", part, str(SOURCE)], check=True)
    os.replace(part, ENGINE)


def tmp_root():
    """Scratch space, on tmpfs where there is one."""
    return "/dev/shm" if os.path.isdir("/dev/shm") else None


def gp_limit(text):
    marker = re.search(r"^/\* G: (\d+) \*/$", text, re.M)
    return int(marker.group(1)) if marker else 0


def trim(words):
    """Without the alignment nops after the last instruction."""
    end = len(words)
    while end and not words[end - 1]:
        end -= 1
    return end


# --- what to compare with ----------------------------------------------------

class Binary:
    """The disc's code and the names and sizes known for one of the seven files."""

    def __init__(self, name):
        self.name = name
        self.info = BY_NAME[name]
        self.path = ROOT / "disc" / ("main.rom" if name == "main" else self.info.path)
        self.image = self.path.read_bytes()
        self.names = symbol_table(name)
        self.cache = ROOT / f"build/fast/targets-{name}.json"
        stamp = ROOT / "build/.split"
        self.targets = json.loads(self.cache.read_text()) if self.cache.exists() else {}
        if not self.targets or (stamp.exists() and stamp.stat().st_mtime > self.cache.stat().st_mtime):
            self.scan()

    def address_of(self, name):
        if m := re.fullmatch(r"(?:func|D)_([0-9A-F]{8})", name):
            return int(m.group(1), 16)
        return self.names.get(name)

    def scan(self):
        """Function sizes from the split's assembly and the built C objects."""
        found = {}
        # where each C file of the config starts, by its name
        config = ROOT / f"config/{self.name}.yaml"
        starts = {name: BY_NAME[self.name].vram + int(offset, 16) for offset, name in
                  re.findall(r"\[0x([0-9A-F]+), c, (\w+)\]", config.read_text() if config.exists() else "")}
        for obj in (ROOT / "build/src" / self.name).rglob("*.o"):
            try:
                for name, size, offset in object_functions(obj.read_bytes()):
                    # a function renamed in its C file has no symbol entry: the
                    # config says where the file starts
                    address = self.address_of(name)
                    if address is None and obj.stem in starts:
                        address = starts[obj.stem] + offset
                    if address is not None:
                        found[name] = (address, size)
            except (struct.error, ValueError, IndexError):
                continue            # half-written by a running make
        for path in (ROOT / "asm" / self.name).glob("*.s"):
            current = None
            for line in path.read_text().splitlines():
                if line.startswith("glabel "):
                    current, address, count = line.split()[1], None, 0
                elif current and line.startswith("endlabel "):
                    if address is not None:
                        found[current] = (address, 4 * count)
                    current = None
                elif current and line.lstrip().startswith("/*"):
                    if address is None:
                        address = int(line.split()[2], 16)
                    count += 1
        self.targets.update(found)
        self.cache.parent.mkdir(parents=True, exist_ok=True)
        tmp = self.cache.with_suffix(f".{os.getpid()}")
        tmp.write_text(json.dumps(self.targets))
        os.replace(tmp, self.cache)

    def target(self, name):
        """(address, the disc's words) of a function."""
        if name not in self.targets:
            self.scan()
        if name not in self.targets:
            sys.exit(f"{name}: unknown function in {self.name} (is the tree split and built here?)")
        address, size = self.targets[name]
        start = address - self.info.vram
        return address, list(struct.unpack_from(f"<{size // 4}I", self.image, start))


def object_functions(data):
    """(name, size, offset in .text) of the functions in an ELF32 object."""
    shoff, = struct.unpack_from("<I", data, 32)
    shentsize, shnum = struct.unpack_from("<HH", data, 46)
    headers = [struct.unpack_from("<10I", data, shoff + i * shentsize) for i in range(shnum)]
    for h in headers:
        if h[1] != 2:       # SHT_SYMTAB
            continue
        strtab = headers[h[6]][4]
        for o in range(h[4], h[4] + h[5], 16):
            name, value, size, info, _, shndx = struct.unpack_from("<IIIBBH", data, o)
            if info & 0xF == 2 and shndx and size:
                yield data[strtab + name:data.index(b"\0", strtab + name)].decode(), size, value


# --- the engine ----------------------------------------------------------------

class Result:
    def __init__(self, name, score, ours=(), theirs=(), address=0, notes=()):
        self.name, self.score, self.address = name, score, address
        self.ours, self.theirs, self.notes = list(ours), list(theirs), list(notes)


class Engine:
    """One g2score process with `workers` compile threads."""

    def __init__(self, binary, workers=None, tmp=None, keep=None):
        """`keep`: a directory to leave each job's object in, as <job id>.o."""
        build_engine()
        self.binary = binary
        self.workers = workers or default_jobs()
        self.work = tempfile.mkdtemp(prefix="g2fast-", dir=tmp or tmp_root())
        self.process = subprocess.Popen(
            [str(ENGINE), "-j", str(self.workers), "-I", str(ROOT / "include"), "-w", self.work,
             "-c", str(CC1), "-C", str(CC1_OLD), "-a", str(AS), "-A", str(OLD_AS), "-i", str(binary.path), "-v", f"{binary.info.vram:x}",
             *(["-k", str(keep)] if keep else [])], stdin=subprocess.PIPE, stdout=subprocess.PIPE)
        self.lock = threading.Lock()
        self.sent = set()
        self.pending = {}       # id -> names still to come
        self.count = 0
        symbols = dict(binary.names)
        symbols.update((n, a) for n, (a, _) in binary.targets.items())
        if binary.name == "modules":        # each module has its own libgcc
            import modules
            found = modules.index()
            for name, group in found["functions"].items():
                for symbol, address in found["libgcc"].get(str(group["module"]), {}).items():
                    symbols[f"{modules.name_of(name)}/{symbol}"] = address
        self._write("".join(f"S {n} {a:x}\n" for n, a in symbols.items()).encode())

    def _write(self, data):
        self.process.stdin.write(data)

    def close(self):
        if self.process.poll() is None:
            try:
                self.process.stdin.close()
            except BrokenPipeError:
                pass
            self.process.kill()
            self.process.wait()
        shutil.rmtree(self.work, ignore_errors=True)

    def __enter__(self):
        return self

    def __exit__(self, *_):
        self.close()

    def submit(self, text, names, g=None):
        """Queue a source; returns the job's id. Blocks while the engine is full."""
        with self.lock:
            out = []
            for name in names:
                if name not in self.sent:
                    address, words = self.binary.target(name)
                    out.append(f"T {name} {address:x} {len(words)} {' '.join(f'{w:x}' for w in words)}\n")
                    self.sent.add(name)
            job = self.count
            self.count += 1
            self.pending[job] = len(names)
            g = gp_limit(text) if g is None else g
            if used := set(re.findall(r"\bSTR_([0-9A-F]{8})\b", text)):
                # as g2cc does: the strings are read from the disc
                try:
                    text = compile_py.strings(used, self.binary.name) + text
                except SystemExit:
                    pass            # not a string: the compiler will say so
            data = text.encode()
            nosched = int(bool(compile_py.NOSCHED.search(text))) \
                + 2 * (compile_py.optimisation(text, self.binary.name) == "-O0") \
                + 4 * bool(compile_py.VOLATILE_SLOTS.search(text)) \
                + 8 * bool(compile_py.OLDAS.search(text)) \
                + 16 * bool(compile_py.OLD_CC.search(text)) \
                + 32 * bool(compile_py.NOBUILTIN.search(text))
            out.append(f"J {job} {g} {nosched} {len(data)} {' '.join(names)}\n")
            self._write("".join(out).encode() + data)
            self.process.stdin.flush()
        return job

    def read(self):
        """The next (job id, Result), in completion order."""
        line = self.process.stdout.readline().decode()
        if not line:
            sys.exit(f"g2score stopped (status {self.process.wait()})")
        head, notes, words = line.rstrip("\n").split("\t")
        _, job, name, score = head.split()
        job = int(job)
        self.pending[job] -= 1
        if not self.pending[job]:
            del self.pending[job]
        address, theirs = self.binary.target(name)
        return job, Result(name, int(score), [int(w, 16) for w in words.split()], theirs, address,
                           [n for n in notes.split("; ") if n])

    def evaluate(self, text, names, g=None):
        """{name: Result} for one source; only when nothing else is pending."""
        self.submit(text, names, g)
        results = [self.read()[1] for _ in names]
        return {r.name: r for r in results}

    def stream(self, jobs):
        """Feed (key, text, names, g) jobs as fast as they are taken; yield
        (key, Result) as they finish. `jobs` may be an endless generator."""
        keys = {}
        finished = threading.Event()
        state = {"submitted": 0, "read": 0, "error": None}
        more = threading.Semaphore(0)

        def feed():
            try:
                for key, text, names, g in jobs:
                    if finished.is_set():
                        break
                    for name in names:
                        self.binary.target(name)    # fail before a result is expected
                    keys[self.count] = key
                    state["submitted"] += len(names)
                    for _ in names:
                        more.release()
                    self.submit(text, names, g)
            except (BrokenPipeError, ValueError):
                pass                    # the engine was closed under us
            except BaseException as e:  # noqa: B036 - hand it to the reader
                state["error"] = e
            finally:
                state["done"] = True
                more.release()

        thread = threading.Thread(target=feed, daemon=True)
        thread.start()
        try:
            while True:
                more.acquire()
                if state["read"] == state["submitted"] and state.get("done"):
                    break
                job, result = self.read()
                state["read"] += 1
                yield keys[job], result
        finally:
            finished.set()
        if state["error"]:
            raise state["error"]


def batch(binary, jobs, workers=None):
    """Results ({name: Result}) for (text, names, g) jobs, in the order given."""
    jobs = list(jobs)
    found = [{} for _ in jobs]
    with Engine(binary, workers) as engine:
        for i, result in engine.stream((i, *job) for i, job in enumerate(jobs)):
            found[i][result.name] = result
    return found


# --- finding the source of a function ----------------------------------------

def definitions(text):
    """Names of the functions a C file defines."""
    text = re.sub(r"/\*.*?\*/", "", with_shared_functions(text), flags=re.S)
    # a static inline is not a function on the disc
    found = re.findall(r"^(?!extern|static inline|static __inline__|inline)[A-Za-z_][\w \t\*]*?\b(\w+)\([^;{)]*(?:\([^()]*\)[^;{)]*)*\)\s*\{", text, re.M)
    return [n for n in found if n not in ("if", "for", "while", "switch")]


def source_of(binary_name, func):
    """The work-in-progress file for a function, else the file that defines it."""
    parked = ROOT / f"parked/{binary_name}/{func}.c"
    if parked.exists():
        return parked
    for path in sorted((ROOT / f"src/{binary_name}").glob("*.c")):
        if func in definitions(path.read_text()):
            return path
    sys.exit(f"{func}: no parked/{binary_name}/{func}.c and no definition in src/{binary_name}/")


def differing_lines(result, lines):
    """The source lines behind the instructions that differ or are missing."""
    ours, theirs = result.ours[:trim(result.ours)], result.theirs[:trim(result.theirs)]
    matcher = difflib.SequenceMatcher(a=ours, b=theirs, autojunk=False)
    found = set()
    for tag, i1, i2, _, _ in matcher.get_opcodes():
        if tag != "equal":
            # something the disc has and we don't belongs beside its neighbours
            found.update(lines[i] for i in range(i1, max(i2, i1 + 1)) if i < len(lines) and lines[i])
    return found


# --- showing a difference ----------------------------------------------------

def disassemble(blobs, address):
    """objdump each list of words; the tool is in the build container."""
    out_dir = ROOT / "build/fast"
    out_dir.mkdir(parents=True, exist_ok=True)
    paths = []
    for i, words in enumerate(blobs):
        path = out_dir / f"diff-{os.getpid()}-{i}.bin"
        path.write_bytes(struct.pack(f"<{len(words)}I", *words))
        paths.append(path.relative_to(ROOT))
    script = "".join(f"echo ===; mips-linux-gnu-objdump -D -z -b binary -EL -m mips:5900 -M no-aliases "
                     f"--adjust-vma={address:#x} {p}; " for p in paths)
    command = ["sh", "-c", script]
    if not shutil.which("mips-linux-gnu-objdump"):
        command = ["tools/docker.sh", *command]
    try:
        out = subprocess.run(command, cwd=ROOT, check=True, capture_output=True, text=True, timeout=120).stdout
    finally:
        for path in paths:
            (ROOT / path).unlink(missing_ok=True)
    return [[m.group(1).replace("\t", " ") for m in
             re.finditer(r"^\s*[0-9a-f]+:\s+[0-9a-f]{8}\s+(.*)$", part, re.M)]
            for part in out.split("===")[1:]]


def show_diff(result, lines=()):
    """`lines`: the source line of each of our words (lines.py)."""
    ours = result.ours[:trim(result.ours)]
    theirs = result.theirs[:trim(result.theirs)]
    try:
        a, b = disassemble([ours, theirs], result.address)
    except (subprocess.SubprocessError, OSError):
        a, b = [], []
    if len(a) != len(ours) or len(b) != len(theirs):
        a, b = [f"{w:08x}" for w in ours], [f"{w:08x}" for w in theirs]
    number = lambda j: f"{lines[j]:5} " if j < len(lines) and lines[j] else " " * 6 if lines else ""
    print(f"  {'disc':44}{' line ' if lines else ' '}compiled")
    # align on everything but the operands
    key = [[w & (0xFC00003F if w >> 26 == 0 else 0xFC000000) for w in side] for side in (ours, theirs)]
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(a=key[0], b=key[1], autojunk=False).get_opcodes():
        for n in range(max(i2 - i1, j2 - j1)):
            i, j = i1 + n, j1 + n
            left = b[j] if j < j2 else ""
            right = a[i] if i < i2 else ""
            same = tag == "equal" and ours[i] == theirs[j]
            print(f"{' ' if same else '|'} {left:44} {number(i) if i < i2 else number(1 << 30)}{right}")
