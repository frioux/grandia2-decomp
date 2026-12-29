#!/usr/bin/env python3
"""Merge a lane that was written under older names into this checkout.

    merge_lane.py REV       on a clean tree
    merge_lane.py --lost    after resolving: functions either side had and the tree lacks

A plain `git merge` of such a lane conflicts wherever a name was applied here.
This one applies the recorded renames (and slot names) to the base and to the
lane before the three-way merge of each file. Splat configs are merged as sets
of segments, symbol files by address: where both sides named one thing, the
name here stays and the lane's files are respelled; names only the lane has are
recorded with tools/rename.py. The merge is left uncommitted. Files that still
conflict are marked unmerged; resolve them, `git add` them, check and commit.
"""

import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import rename  # noqa: E402

SYMBOLS = re.compile(r"config/symbol_addrs(?:\.(\w+))?\.txt$")
ASSIGN = re.compile(r"(\w+)\s*=\s*0x([0-9A-Fa-f]+)\s*;\s*(?://\s*(.*))?")
DEFINITION = re.compile(r"^(?!(?:extern|typedef|return|else|if|for|while|switch|do)\b)"
                        r"[A-Za-z_][\w \t*]*?\b(\w+)\s*\([^;{}]*\)\s*\{", re.M)


def git(*args, data=None, check=True):
    done = subprocess.run(["git", *args], cwd=ROOT, input=data, capture_output=True)
    if check and done.returncode:
        sys.exit(f"merge_lane.py: git {' '.join(args)}: {done.stderr.decode()}")
    return done


def text(data):
    return data.decode("utf-8", "surrogateescape")


def blobs(rev, paths):
    """{path: contents} of those of `paths` that `rev` has."""
    paths = list(paths)
    out = git("cat-file", "--batch", data="".join(f"{rev}:{p}\n" for p in paths).encode()).stdout
    found, at = {}, 0
    for path in paths:
        end = out.index(b"\n", at)
        header = out[at:end].split()
        at = end + 1
        if header[-1] != b"missing":
            size = int(header[2])
            found[path] = out[at:at + size]
            at += size + 1
    return found


def listing(rev, *dirs):
    return text(git("ls-tree", "-r", "--name-only", rev, *dirs).stdout).split()


def changes(base, rev):
    """[(status, old path, new path, mode)] between two revisions, renames found."""
    out = text(git("diff", "--raw", "-M", "-z", "--no-abbrev", base, rev).stdout).split("\0")
    found, i = [], 0
    while i < len(out) and out[i]:
        mode, status = out[i].split()[1], out[i].split()[4][0]
        paths = 2 if status in "RC" else 1
        found.append((status, out[i + 1], out[i + paths], mode))
        i += 1 + paths
    return found


def scope_of(path):
    """The rename scope whose names a source file uses, besides `all`."""
    parts = path.split("/")
    if parts[0] in ("src", "parked"):
        name = parts[2] if parts[1] == "mod" else parts[1]
        return "battle" if name == "modules" else name
    if parts[0] == "include":
        if parts[-1].startswith("btl_"):
            return "battle"
        return next((s for s in rename.OVERLAYS if parts[-1].startswith(s)), None)
    return None


# --- functions ---------------------------------------------------------------

def functions(files, read):
    """{(program, address or name): file} of the functions defined in src/."""
    symbols = {}
    for path in files:
        if m := SYMBOLS.match(path):
            symbols[m[1] or "main"] = {a[1]: int(a[2], 16) for a in ASSIGN.finditer(read(path))}
    found = {}
    for path in files:
        if not (path.startswith("src/") and path.endswith(".c")) or path.startswith(("src/modules/", "src/mod/")):
            continue
        program = path.split("/")[1]
        for m in DEFINITION.finditer(re.sub(r"/\*.*?\*/|//[^\n]*", "", read(path), flags=re.S)):
            name = m[1]
            address = symbols.get(program, {}).get(name) or symbols.get("main", {}).get(name)
            if re.fullmatch(r"func_[0-9A-F]{8}", name):
                address = int(name[5:], 16)
            found[program, address or name] = path
    return found


def names_at(files, read, key):
    """The names a function of functions() goes by in a revision's symbol files
    or the tree's."""
    if isinstance(key, str):
        return {key}
    found = {f"func_{key:08X}"}
    for path in files:
        if SYMBOLS.match(path):
            here = ROOT / path
            for data in (read(path), here.read_text() if here.exists() else ""):
                found.update(a[1] for a in ASSIGN.finditer(data) if int(a[2], 16) == key)
    return found


def lost(revs):
    here = [str(p.relative_to(ROOT)) for d in ("src", "config") for p in (ROOT / d).rglob("*") if p.is_file()]
    now = functions(here, lambda p: (ROOT / p).read_text(errors="surrogateescape"))
    # a function may have moved to another file or program directory: into a
    # module file, or into src/lib, where macros give libgcc's names
    elsewhere = set()
    for p in (ROOT / "src").rglob("*.[ch]"):
        source = re.sub(r"/\*.*?\*/|//[^\n]*", "", p.read_text(errors="surrogateescape"), flags=re.S)
        lib = p.parent.name == "lib"
        elsewhere.update(re.findall(r"[A-Za-z_]\w*", source) if lib else
                         [m[1] for m in DEFINITION.finditer(source)])
    gone = {}
    for rev in revs:
        files = listing(rev, "src", "config")
        contents = blobs(rev, [f for f in files if f.endswith((".c", ".txt"))])
        read = lambda p: text(contents.get(p, b""))
        for key, path in functions(files, read).items():
            if key not in now and not names_at(files, read, key[1]) & elsewhere:
                gone[key] = path
    for (program, key), path in sorted(gone.items(), key=str):
        print(f"lost: {program} {f'0x{key:08X}' if isinstance(key, int) else key} ({path})")
    print(f"merge_lane.py: {len(gone)} functions lost")


# --- symbol files and configs ------------------------------------------------

def entries(data):
    """{address: (name, evidence, line)} of a symbol file."""
    found = {}
    for line in text(data).split("\n"):
        if m := ASSIGN.match(line):
            found.setdefault(int(m[2], 16), (m[1], (m[3] or "").strip(), line))
    return found


def merge_symbols(scope, base, ours, theirs, recorded, lane_code):
    """The merged file, the lane's words to respell, and the renames to record.

    Additions and removals are merged by address. A lane name that cannot be
    taken (the name is used here for something else, or was retired) is
    respelled to what this side calls the address."""
    b, o, t = entries(base), entries(ours), entries(theirs)
    used = {name: address for address, (name, _, _) in o.items()}
    gone = {a for a in b if a not in t and a in o and o[a][0] == b[a][0]}
    lines = [x for x in text(ours).rstrip("\n").split("\n")
             if not ((m := ASSIGN.match(x)) and int(m[2], 16) in gone)]
    respell, records = {}, []
    for address, (name, evidence, line) in t.items():
        if address in b and b[address][0] == name:
            continue
        data = "type:" in line or not re.search(rf"\b{name}\s*\(", lane_code)
        plain = f"{'D' if data else 'func'}_{address:08X}"
        mine = o.get(address, (None,))[0]
        if mine == name:
            continue
        unusable = used.get(name, address) != address or (scope, name) in recorded or ("all", name) in recorded
        lane_wins = mine and address in b and mine == b[address][0]      # only the lane renamed it
        if mine and not lane_wins:
            respell[name] = mine
        elif unusable:
            respell[name] = mine or plain
            print(f"merge_lane.py: {scope} {name} is taken or retired: kept as {respell[name]}")
        else:
            if not mine:
                lines.append(line)
            why = re.sub(r"type:\S+\s*", "", evidence) or "named by the lane"
            records.append(f"{scope} {mine or plain} {name} {why}")
    return ("\n".join(lines) + "\n").encode("utf-8", "surrogateescape"), respell, records


def segments(path, base, ours, theirs, work):
    """A splat config three ways, conflicting hunks merged as sets of segments."""
    for name, data in (("o", ours), ("b", base), ("t", theirs)):
        (work / name).write_bytes(data)
    out = text(git("merge-file", "-p", "--diff3", str(work / "o"), str(work / "b"), str(work / "t"), check=False).stdout)
    entry = re.compile(r"\[\s*0x([0-9A-Fa-f]+)(?:,\s*([.\w]+))?")

    def hunk(m):
        mine, old, lane = (x.splitlines(True) for x in m.groups())
        keep = [x for x in old if x in mine and x in lane]
        keep += [x for x in mine if x not in old] + [x for x in lane if x not in old]
        if not all(entry.search(x) for x in keep):
            return m[0]
        by = {}
        for x in keep:
            at, kind = entry.search(x).groups()
            rank = 0 if kind in ("c", ".rodata") else 1
            if (at := int(at, 16)) not in by or rank < by[at][0]:
                by[at] = (rank, x)
        return "".join(by[at][1] for at in sorted(by))

    out = re.sub(r"^<<<<<<<[^\n]*\n(.*?)^\|\|\|\|\|\|\|[^\n]*\n(.*?)^=======\n(.*?)^>>>>>>>[^\n]*\n",
                 hunk, out, flags=re.M | re.S)
    return out.encode("utf-8", "surrogateescape"), bool(re.search(r"^<<<<<<<", out, re.M))


# --- sources -----------------------------------------------------------------

def normalise(tree, contents, scopes, respell, ours):
    """Write a revision's C files and headers under `tree` with the names and
    slot names of this checkout, and return their new contents."""
    for path, data in contents.items():
        file = tree / path
        file.parent.mkdir(parents=True, exist_ok=True)
        source = text(data)
        words = {**respell.get("all", {}), **respell.get(scope_of(path), {})}
        if path.startswith(("src/modules/", "parked/modules/")):
            words.update(respell.get("modules", {}))
        if words:
            source = re.sub(rf"\b({'|'.join(words)})(Slot)?\b", lambda m: words[m[1]] + (m[2] or ""), source)
        # names this side keeps as addresses in a file stay so there
        extra = [k for k in rename.KEEP.findall(text(ours.get(path, b""))) if k not in rename.KEEP.findall(source)]
        file.write_text("".join(f"/* keep: {k} */\n" for k in extra) + source, errors="surrogateescape")
    rename.ROOT = tree
    for scope, renames in scopes.items():
        rename.replace([p for p in rename.sources(scope) if p.exists()], renames)
    rename.ROOT = ROOT
    for path in contents:
        keeps = rename.KEEP.findall(text(ours.get(path, b"")))
        if keeps:
            file = tree / path
            source = file.read_text(errors="surrogateescape")
            for k in keeps:
                if k not in rename.KEEP.findall(text(contents[path])):
                    source = source.replace(f"/* keep: {k} */\n", "", 1)
            file.write_text(source, errors="surrogateescape")
    if contents:
        subprocess.run([sys.executable, str(ROOT / "tools/slots.py"), *(str(tree / p) for p in contents)],
                       check=True, capture_output=True)
    return {path: (tree / path).read_bytes() for path in contents}


def recorded_renames():
    """{scope: {old: (last name, evidence)}} and the set of retired (scope, name)."""
    scopes = {}
    for line in rename.LOG.read_text().splitlines():
        if line and not line.startswith("#"):
            scope, old, name, evidence = rename.parse(line)
            scopes.setdefault(scope, {})[old] = (name, evidence)
    retired = {(s, old) for s, renames in scopes.items() for old in renames}
    for renames in scopes.values():
        for old, (name, evidence) in renames.items():
            seen = {old}
            while name in renames and name not in seen:
                seen.add(name)
                name, evidence = renames[name]
            renames[old] = (name, evidence)
    return scopes, retired


# --- the merge ---------------------------------------------------------------

def merge(rev, work):
    if git("status", "--porcelain").stdout:
        sys.exit("merge_lane.py: the tree is not clean")
    head = text(git("rev-parse", "HEAD").stdout).strip()
    rev = text(git("rev-parse", "--verify", f"{rev}^{{commit}}").stdout).strip()
    base = text(git("merge-base", head, rev).stdout).strip()
    if base == rev:
        sys.exit("merge_lane.py: already merged")
    theirs = []
    for status, old, new, mode in changes(base, rev):
        # a rename is one only within a directory: a parked file and the header
        # it was turned into are a removal and an addition
        if status == "R" and Path(old).parent != Path(new).parent:
            theirs += [("D", old, old, mode), ("A", new, new, mode)]
        else:
            theirs.append((status, old, new, mode))
    moved = {old: new for status, old, new, _ in changes(base, head) if status == "R"}
    paths = {p for _, old, new, _ in theirs for p in (old, new, moved.get(old, old))}
    raw = {tag: blobs(r, paths) for tag, r in (("base", base), ("ours", head), ("theirs", rev))}
    scopes, retired = recorded_renames()

    # symbol files first: they say how to respell the lane's sources
    lane_code = "\n".join(text(v) for p, v in raw["theirs"].items() if p.endswith((".c", ".h")))
    merged, respell, records = {}, {}, []
    for status, old, new, _ in theirs:
        if (m := SYMBOLS.match(new)) and new in raw["theirs"]:
            scope = m[1] or "all"
            data, words, added = merge_symbols(scope, raw["base"].get(new, b""), raw["ours"].get(new, b""),
                                               raw["theirs"][new], retired, lane_code)
            merged[new] = data
            respell.setdefault(scope, {}).update(words)
            records += added if scope in rename.SCOPES else []
    if rename.LOG.relative_to(ROOT).as_posix() in raw["theirs"]:
        path = "config/renames.txt"
        before = set(text(raw["base"].get(path, b"")).splitlines())
        mine = set(text(raw["ours"].get(path, b"")).splitlines())
        records += [x for x in text(raw["theirs"][path]).splitlines() if x not in before and x not in mine]

    # base and lane C files and headers, under today's names (with every header
    # of each revision, so slots.py sees what its files meant)
    sources = {}
    for tag, r, words in (("base", base, {}), ("theirs", rev, respell)):
        headers = [p for p in listing(r, "include") if p.endswith(".h")]
        contents = blobs(r, headers)
        contents.update({p: v for p, v in raw[tag].items() if p.endswith((".c", ".h"))})
        sources[tag] = normalise(work / tag, contents, scopes, words, raw["ours"])
    base_of = {**raw["base"], **sources["base"]}
    theirs_of = {**raw["theirs"], **sources["theirs"]}

    git("merge", "-q", "-s", "ours", "--no-commit", "--no-ff", rev)
    conflicts = []

    def three_way(path, mine, old, lane):
        for name, data in (("o", mine), ("b", old), ("t", lane)):
            (work / name).write_bytes(data)
        done = git("merge-file", "-p", "--diff3", "-L", "ours", "-L", "base", "-L", "theirs",
                   str(work / "o"), str(work / "b"), str(work / "t"), check=False)
        if done.returncode:
            conflicts.append((path, old, mine, lane))
        return done.stdout

    def write(path, data, mode):
        file = ROOT / path
        file.parent.mkdir(parents=True, exist_ok=True)
        file.write_bytes(data)
        if mode == "100755":
            file.chmod(0o755)

    ours = raw["ours"]
    for status, old, new, mode in theirs:
        mine_at = moved.get(old, old)
        mine = ours.get(mine_at)
        if status == "D":
            if mine is None:
                continue
            if mine == base_of.get(old) or mine == raw["base"].get(old):
                (ROOT / mine_at).unlink()
            else:
                print(f"merge_lane.py: {mine_at} was changed here and removed by the lane: kept")
            continue
        lane = theirs_of[new]
        dest = new if mine_at == old else mine_at
        if dest.startswith("parked/"):          # a parked file is named after its function
            file = Path(dest)
            words = {**respell.get("all", {}), **respell.get(scope_of(dest), {})}
            dest = file.with_name(words.get(file.stem, file.stem) + file.suffix).as_posix()
        if SYMBOLS.match(new):
            write(new, merged[new], mode)
            continue
        if new == "config/renames.txt":
            continue
        if status == "A" or dest != mine_at and dest in ours:       # both sides have one there
            mine = ours.get(dest, ours.get(new))
            data = lane if mine is None or mine == lane else three_way(dest, mine, b"", lane)
        elif mine is None:
            print(f"merge_lane.py: {mine_at} was removed here and changed by the lane: left out")
            continue
        elif new.startswith("config/") and new.endswith(".yaml"):
            data, bad = segments(new, base_of[old], mine, lane, work)
            if bad:
                conflicts.append((dest, base_of[old], mine, lane))
        else:
            data = mine if mine == lane else three_way(dest, mine, base_of[old], lane)
        write(dest, data, mode)
        if status == "R" and dest != mine_at:
            (ROOT / mine_at).unlink(missing_ok=True)

    if records:
        (work / "records").write_text("".join(f"{x}\n" for x in records), errors="surrogateescape")
        sys.stdout.flush()
        subprocess.run([sys.executable, "tools/rename.py", "-f", str(work / "records")], cwd=ROOT)
    else:
        subprocess.run([sys.executable, "tools/rename.py"], cwd=ROOT)
    subprocess.run([sys.executable, "tools/slots.py"], cwd=ROOT, check=True)

    # stage it all (the tree was clean), then mark what still conflicts, so it
    # cannot be committed by accident
    git("add", "-A", "--", "src", "parked", "include", "config", "docs", "tools")
    index = ""
    for path, old, mine, lane in conflicts:
        mode = "100755" if (ROOT / path).stat().st_mode & 0o111 else "100644"
        index += f"0 {'0' * 40}\t{path}\n"
        for stage, data in ((1, old), (2, mine), (3, lane)):
            blob = text(git("hash-object", "-w", "--stdin", data=data).stdout).strip()
            index += f"{mode} {blob} {stage}\t{path}\n"
        print(f"conflict: {path}")
    if index:
        git("update-index", "--index-info", data=index.encode("utf-8", "surrogateescape"))
    print(f"merge_lane.py: {len(conflicts)} files conflict; not committed")
    lost([head, rev])


def main():
    args = sys.argv[1:]
    if args == ["--lost"]:
        lost(["HEAD", *(["MERGE_HEAD"] if (ROOT / ".git/MERGE_HEAD").exists() else [])])
    elif len(args) == 1 and not args[0].startswith("-"):
        work = Path(tempfile.mkdtemp(prefix="merge_lane-"))
        try:
            merge(args[0], work)
        finally:
            shutil.rmtree(work, ignore_errors=True)
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()
