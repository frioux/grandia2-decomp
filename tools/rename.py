#!/usr/bin/env python3
"""Give globals and functions names, everywhere, from a record that is kept.

    rename.py [scope old new evidence...]

config/renames.txt holds one rename to a line, `scope old new evidence`. With
no arguments every line is applied again, which is how to fix files that were
written under the old names (run it after a merge). With arguments the line is
appended first; `rename.py -f FILE` appends the lines of a file. A new line that
cannot be applied (not of that form, a name already taken or retired, an old name
nothing has, an address that would get two names) is reported and left out, and the rest
are applied. `-n` in front says what would happen and writes nothing. `old` may also
be a name, to replace one with another.

scope is where `old` means this address: `all` (the main executable and the
slot tables, seen from everywhere), `modules` (the battle modules' own
functions, src/modules/) or an overlay, whose addresses other
programs use for other things. Words are replaced whole in src/, parked/ and
include/ of the scope and in docs/ (a parked file keeps its own name, which
whoever is matching it may be editing), and the address gets its line in
config/symbol_addrs.txt or config/symbol_addrs.<scope>.txt. Applying a rename
twice changes nothing.
"""

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
LOG = ROOT / "config/renames.txt"
SCOPES = ("all", "main", "field", "battle", "title", "movie", "ending", "copylogo", "modules")
OVERLAYS = SCOPES[2:]
ADDRESS = re.compile(r"(?:func|D)_([0-9A-F]{8})$")
# `extern type name;` or `extern type name[];` on a line of its own
KEEP = re.compile(r"/\* keep: ((?:D|func)_[0-9A-F]{8}) \*/")
EXTERN = re.compile(r"^(?P<declaration>extern [\w \t*]*?\b(?P<name>[A-Za-z_]\w*)(?:\[\w]*\])*);[^\n]*\n", re.M)


def symbol_file(scope):
    return ROOT / ("config/symbol_addrs.txt" if scope == "all" else f"config/symbol_addrs.{scope}.txt")


def sources(scope):
    """The C files and headers in which the scope's addresses are meant."""
    dirs = ["src", "parked"]
    if scope == "all":
        found = [p for d in (*dirs, "include") for p in (ROOT / d).rglob("*.[ch]")]
    else:
        subs = [scope, f"mod/{scope}"] + (["modules"] if scope == "battle" else [])
        found = [p for d in dirs for s in subs for p in (ROOT / d / s).rglob("*.[ch]")]
        found += (ROOT / "include").glob(f"{scope}*.h")
        if scope == "battle":   # btl_slots.h is the modules' macros for the slot table
            found += (ROOT / "include").glob("btl_*.h")
    return found


def parse(line):
    scope, old, new, evidence = (line.split(None, 3) + ["", "", "", ""])[:4]
    if scope not in SCOPES or not re.fullmatch(r"[A-Za-z_]\w*", new) or ADDRESS.match(new) or not evidence:
        sys.exit(f"rename.py: not `scope old new evidence`: {line}")
    return scope, old, new, evidence.replace(":", ",").replace(";", ",")


def addresses(scope):
    """name -> address of the lines of a scope's symbol file."""
    path = symbol_file(scope)
    text = path.read_text() if path.exists() else ""
    return {n: int(a, 16) for n, a in re.findall(r"^(\w+) = 0x([0-9A-Fa-f]+);", text, re.M)}


def record(scope, renames):
    """Add or update the symbol file's lines. Returns (old, why) for each rename
    that cannot have one; the others are written."""
    path = symbol_file(scope)
    lines = path.read_text().splitlines() if path.exists() else []
    at = {}
    for i, line in enumerate(lines):
        if m := re.match(r"(\w+) = 0x([0-9A-Fa-f]+);", line):
            at[m.group(1)] = i
    known = addresses(scope)
    added, failed = [], []
    for old, (new, evidence) in renames.items():
        m = ADDRESS.match(old)
        address = int(m.group(1), 16) if m else known.get(old, known.get(new))
        if address is None:
            failed.append((old, f"no address for {old}"))
            continue
        # without a type splat takes a name in a code segment (the tables at
        # the start of an overlay) for a function
        kind = "type:u32 " if old.startswith("D_") else ""
        if new in known:
            if kind and new in at and " type:" not in lines[at[new]]:
                lines[at[new]] = lines[at[new]].replace("// ", f"// {kind}", 1)
            if known[new] != address:
                failed.append((old, f"{new} is already 0x{known[new]:08X}, not 0x{address:08X}"))
                continue
            if old in at:       # a name that has been replaced
                lines[at.pop(old)] = None
            continue
        line = f"{new} = 0x{address:08X}; // {kind}{evidence}"
        if old in at:
            lines[at[old]] = line
        else:
            added.append((address, line))
        known[new] = address
    if added and "// Named by tools/rename.py (config/renames.txt)." not in lines:
        lines += ["", "// Named by tools/rename.py (config/renames.txt)."]
    lines += [line for _, line in sorted(added)]
    path.write_text("".join(f"{x}\n" for x in lines if x is not None))
    return failed


def replace(paths, renames, write=True):
    if not renames:
        return 0
    others = "".join(f"|{n}" for n in renames if not ADDRESS.match(n))
    # NameSlot, the pointer table's slot of Name (include/slots.h), follows Name
    words = re.compile(rf"\b((?:D|func)_[0-9A-F]{{6,8}}{others})(Slot)?\b")

    kept = set()

    def new_name(match):
        word, slot = match.group(1), match.group(2) or ""
        # some files write an address without its leading zeros
        kind, _, digits = word.partition("_")
        old = word if word in renames else f"{kind}_{digits:0>8}"
        if old in kept:
            return match.group(0)
        return renames[old][0] + slot if old in renames else match.group(0)
    changed = 0
    for path in paths:
        text = path.read_text(errors="surrogateescape")
        # a file that uses one global as two types keeps the address name for
        # the second: `/* keep: D_XXXXXXXX */` on a line of its own
        kept = set(KEEP.findall(text))
        new = words.sub(new_name, text)
        if new != text:
            if write:
                path.write_text(new, errors="surrogateescape")
            changed += 1
    return changed


def declared(header, seen):
    """name -> declaration of the externs of a header and what it includes."""
    path = ROOT / "include" / header
    found = {}
    if header not in seen and path.exists():
        seen.add(header)
        text = path.read_text(errors="surrogateescape")
        for inner in re.findall(r'^#include "([^"]+)"', text, re.M):
            found.update(declared(inner, seen))
        for m in EXTERN.finditer(text):
            found[m["name"]] = " ".join(m["declaration"].split())
    return found


def unshadow(paths, names):
    """Drop a file's own declaration of a renamed thing that a header it
    includes, or an earlier line, declares another way: the two would not
    compile together. Two spellings of one address are how this happens."""
    changed = 0
    for path in paths:
        if path.suffix != ".c":
            continue
        text = path.read_text(errors="surrogateescape")
        seen, found = set(), {}
        for header in re.findall(r'^#include "([^"]+)"', text, re.M):
            found.update(declared(header, seen))

        def keep(m):
            name = m["name"]
            if name not in names:
                return m[0]
            # the header's declaration, else the file's first one
            own = " ".join(m["declaration"].split())
            return "" if found.setdefault(name, own) != own else m[0]
        new = EXTERN.sub(keep, text)
        if new != text:
            path.write_text(new, errors="surrogateescape")
            changed += 1
    return changed


def admit(lines, new):
    """The new lines that can be applied on top of the recorded ones, and why
    each of the others cannot."""
    files = {symbol_file(s): addresses(s) for s in SCOPES}
    used = {}           # scope -> words of its code
    recorded = {}       # (scope, old) -> name
    for line in lines:
        if line and not line.startswith("#"):
            scope, old, name, _ = line.split(None, 3)
            recorded[scope, old] = name

    def seen_from(scope):
        """The symbol files whose names a name of this scope must not repeat."""
        # the battle modules run inside the battle and use its names
        both = ["battle", "modules"] if scope in ("battle", "modules") else [scope]
        return list(files) if scope == "all" else [symbol_file(s) for s in ["all", *both]]

    def code(scope):
        if scope not in used:
            words = set()
            for path in sources(scope):
                if ROOT / "parked" not in path.parents:
                    text = path.read_text(errors="surrogateescape")
                    text = re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"', " ", text, flags=re.S)
                    words |= set(re.findall(r"[A-Za-z_]\w*", text))
            used[scope] = words
        return used[scope]

    def refusal(scope, old, name):
        if recorded.get((scope, old), name) != name:
            return f"{old} is already recorded as {recorded[scope, old]} (replace that name instead)"
        here = files[symbol_file(scope)]
        # a retired name would carry this rename on to whatever replaced it
        retired = recorded.get((scope, name)) or recorded.get(("all", name))
        if retired:
            return f"{name} is a retired name (replaced by {retired}): choose another"
        m = ADDRESS.match(old)
        address = int(m[1], 16) if m else next((files[f][old] for f in seen_from(scope) if old in files[f]), None)
        if address is None:
            return f"nothing is called {old}"
        other = [n for n, a in here.items() if a == address and n not in (old, name)]
        if m and other:
            return f"0x{address:08X} is already {other[0]} (propose `{scope} {other[0]} {name}` to replace it)"
        taken = [files[f][name] for f in seen_from(scope) if name in files[f] and files[f][name] != address]
        if taken:
            return f"{name} is already 0x{taken[0]:08X}"
        if not any(name in files[f] for f in seen_from(scope)) and name in code(scope):
            return f"the code already uses the word {name} for something else"

    good, bad = [], []
    for line in new:
        if not line.strip() or line.startswith("#"):
            continue
        try:
            scope, old, name, _ = parse(line)
        except SystemExit:
            bad.append((line, "not `scope old new evidence`"))
            continue
        if recorded.get((scope, old)) == name:
            continue        # applied before
        if why := refusal(scope, old, name):
            bad.append((line, why))
            continue
        good.append(line)
        recorded[scope, old] = name
        m = ADDRESS.match(old)
        here = files[symbol_file(scope)]
        here[name] = int(m[1], 16) if m else next(files[f][old] for f in seen_from(scope) if old in files[f])
        here.pop(old, None)
    return good, bad


def main():
    args = sys.argv[1:]
    dry = args[:1] == ["-n"]
    args = args[dry:]
    lines = LOG.read_text().splitlines() if LOG.exists() else []
    new = []
    if args[:1] == ["-f"]:
        new = Path(args[1]).read_text().splitlines()
    elif args:
        new = [" ".join(args)]
    good, bad = admit(lines, new)
    for line, why in bad:
        print(f"rename.py: left out, {why}: {line}")
    if new:
        print(f"rename.py: {len(good)} new lines, {len(bad)} left out")
    if dry:
        for scope, old, name, _ in map(parse, good):
            changed = replace(sources(scope), {old: (name, "")}, write=False)
            print(f"rename.py: would rename {scope} {old} to {name} in {changed} files")
        return
    fresh = {(s, o) for s, o, _, _ in map(parse, good)}
    lines += good

    # every clash is reported; what does not clash is applied
    problems = []
    scopes = {}
    targets = {}
    for line in lines:
        if not line or line.startswith("#"):
            continue
        scope, old, name, evidence = parse(line)
        renames = scopes.setdefault(scope, {})
        if old in renames and renames[old][0] != name:
            problems.append((scope, old, f"{scope} {old} has two names, {renames[old][0]} and {name}"))
            continue
        # `old` may be a name someone else gave: two names of one address can
        # both be replaced by a third, two addresses cannot take one name
        if ADDRESS.match(old) and targets.setdefault((scope, name), old) != old:
            problems.append((scope, old, f"{scope} {name} names both {targets[scope, name]} and {old}"))
            continue
        renames[old] = (name, evidence)
    for scope, renames in scopes.items():
        # a later line may rename a name: go straight to the last
        for old, (name, evidence) in renames.items():
            seen = {old}
            while name in renames and name not in seen:
                seen.add(name)
                name, evidence = renames[name]
            # a slot takes the name its function has now
            if name.endswith("Slot"):
                for where in (renames, scopes.get("all", {})):
                    if name[:-4] in where:
                        name = where[name[:-4]][0] + "Slot"
                        break
            renames[old] = (name, evidence)
        for old, why in record(scope, renames):
            problems.append((scope, old, why))
            del renames[old]
    # a new line that did not apply is not recorded
    dropped = {(s, o) for s, o, _ in problems} & fresh
    lines = [x for x in lines if not x or x.startswith("#") or parse(x)[:2] not in dropped]
    LOG.write_text("".join(f"{x}\n" for x in lines))
    for scope, old, why in problems:
        print(f"rename.py: not applied, {why}")

    # a doc's address name is unambiguous only if one program's sources use it
    changed = sum(replace(sources(scope), renames) for scope, renames in scopes.items())
    # but a name that is replaced is one anywhere
    words = {o: r for renames in scopes.values() for o, r in renames.items() if not ADDRESS.match(o)}
    changed += replace((ROOT / "docs").glob("*.md"), {**words, **scopes.get("all", {})})
    for scope, renames in scopes.items():
        path = symbol_file(scope)
        text = path.read_text()
        new = re.sub(r"^(\w+)Slot =", lambda m: f"{renames.get(m[1], m)[0]}Slot =" if m[1] in renames else m[0], text,
                     flags=re.M)
        # a slot may have had its own line under the name its function now takes
        seen = set()
        path.write_text("".join(x for x in new.splitlines(True)
                                if "Slot =" not in x or not (x in seen or seen.add(x))))
    for scope, renames in scopes.items():
        changed += unshadow(sources(scope), {name for name, _ in renames.values()})
    # two people naming one thing is what a merge brings
    for path in sorted((ROOT / "config").glob("symbol_addrs*.txt")):
        names = {}
        for name, address in re.findall(r"^(\w+) = 0x([0-9A-Fa-f]+);", path.read_text(), re.M):
            names.setdefault(int(address, 16), []).append(name)
        for address, both in names.items():
            if len(both) > 1:
                print(f"rename.py: {path.name} 0x{address:08X} has two names, {' and '.join(both)}: "
                      "add `scope dropped-name kept-name evidence`")
    total = sum(map(len, scopes.values()))
    print(f"rename.py: {total} names, {changed} files changed")
    if problems:
        sys.exit(f"rename.py: {len(problems)} renames not applied (above)")


if __name__ == "__main__":
    main()
