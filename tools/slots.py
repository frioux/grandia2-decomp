#!/usr/bin/env python3
"""Call through the pointer tables by name (include/slots.h, and
include/btl_slots.h for the battle modules).

    slots.py [file.c]...

Rewrites every C file of src/, parked/ and include/ (or those named): a cast of a slot's
address becomes the header's NameSlot, and a whole call through it with the
header's usual type becomes Name. A header's own macro that has a slot's name for
another type becomes NameFn, and so do the calls in the files that include it.
The code compiled is the same. Running it
again changes nothing; run it after a merge, after tools/rename.py.
"""

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
RET = r"(?:const\s+|unsigned\s+|struct\s+)?\w+(?:\s*\*+)?"
ARGS = r"(?:[^()]|\((?:[^()])*\))*"
# the slot read as a number, which is then cast to the function's type
NUMBER = r"\*\s*\(\s*[su]32\s*\*\s*\)\s*"
OF_NUMBER = rf"\(\s*(?P<ret>{RET})\s*\(\s*\*\s*\)\s*\((?P<args>{ARGS})\)\s*\)"
CAST = rf"\(\s*(?P<ret>{RET})\s*\(\s*\*\s*\*\s*\)\s*\((?P<args>{ARGS})\)\s*\)"


def read_header(name):
    """(slot address -> name, name -> usual type) of a slot header."""
    text = (ROOT / "include" / name).read_text()
    addresses = {int(a, 16): n for n, a in re.findall(r"^#define (\w+)Slot (0x[0-9A-F]+)$", text, re.M)}
    return addresses, usual_types(text)


def usual_types(text):
    return {n: flat(r + a) for n, r, a in
            [*re.findall(rf"^#define (\w+) \(\*\(({RET}) \(\*\*\)\(({ARGS})\)\)\w+Slot\)$", text, re.M),
             *re.findall(rf"^#define (\w+) \(\(({RET}) \(\*\)\(({ARGS})\)\)\*\(s32 \*\)\w+Slot\)$", text, re.M)]}


def flat(text):
    return re.sub(r"\s+", "", text)


def code_words(text):
    """Identifiers of a file outside comments and strings."""
    return set(re.findall(r"[A-Za-z_]\w*", re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"', " ", text, flags=re.S)))


def convert(text, header, addresses, usual, shared=False):
    """Until nothing more changes: a macro giving way can free a name.
    `shared` is a header, whose own macros other files call by name."""
    while (new := rewrite(text, header, addresses, usual, shared)) != text:
        text = new
    return text


def rewrite(text, header, addresses, usual, shared):
    original = text
    # a literal address that is cast to a table of functions
    def slot(m):
        address = int(m["address"], 16)
        return m["cast"] + addresses[address] + "Slot" if address in addresses else m[0]
    before = CAST.replace("?P<ret>", "?:").replace("?P<args>", "?:")
    text = re.sub(rf"(?P<cast>(?:{before}|\*\s*\(\s*[su]32\s*\*\s*\))\s*)(?P<address>0x0*10[0-9A-Fa-f]{{4}})\b", slot, text)

    def call(token):
        return [re.compile(rf"\(\*\s*\(\s*{CAST}\s*{token}\s*\)\s*\)"),
                re.compile(rf"\(\*\s*{CAST}\s*{token}\s*\)"),
                re.compile(rf"\(\s*{CAST}\s*{token}\s*\)\s*\[\s*0\s*\]"),
                re.compile(rf"\(\s*{OF_NUMBER}\s*{NUMBER}{token}\s*\)"),
                re.compile(rf"\(\s*{OF_NUMBER}\s*\(\s*\*\s*\(\s*\(\s*[su]32\s*\*\s*\)\s*{token}\s*\)\s*\)\s*\)"),
                re.compile(rf"\(\s*{OF_NUMBER}\s*\(\s*{NUMBER}{token}\s*\)\s*\)")]

    for name in sorted(set(re.findall(r"\b(\w+)Slot\b", text))):
        if name not in usual:
            continue
        patterns = call(f"{name}Slot")
        # a file's own macro for the slot gives way to the header's
        for pattern in [] if shared else patterns:
            for m in list(re.finditer(rf"^#define (\w+) +\(?{pattern.pattern}\)?[ \t]*\n", text, re.M)):
                own = m[1]
                if flat(m["ret"] + m["args"]) != usual[name]:
                    continue
                rest = text.replace(m[0], "")
                rest = re.sub(rf"^#undef {own}[ \t]*\n", "", rest, flags=re.M)
                if own != name and name in code_words(rest):
                    continue
                text = re.sub(rf"\b{own}\b", name, rest) if own != name else rest

        if shared:
            continue

        def collapse(m):
            return name if flat(m["ret"] + m["args"]) == usual[name] else m[0]

        collapsed = text
        for pattern in patterns:
            collapsed = pattern.sub(collapse, collapsed)
        if collapsed == text:
            continue
        # the name must not already mean something else in this file
        bare = text
        for pattern in patterns:
            bare = pattern.sub(" ", bare)
        if name in code_words(bare) and f'#include "{header}"' not in text:
            continue
        text = collapsed

    # a macro the file keeps for another type cannot have the header's name
    for name in sorted(usual):
        if re.search(rf"^#define {name}\b", text, re.M):
            text = re.sub(rf"\b{name}\b", f"{name}Fn", text)

    words = code_words(text)
    if header == "btl_slots.h":
        ours = {n for n in usual if n in words or f"{n}Slot" in words}
        for name in ours:
            text = re.sub(rf"^extern u8 {name}Slot\[\];\n", "", text, flags=re.M)
    needed = any(f"{n}Slot" in words or n in words and n in usual for n in addresses.values())
    if header == "btl_slots.h":
        needed = bool(ours)
    if text != original and needed and f'#include "{header}"' not in text:
        includes = list(re.finditer(r"^#include [^\n]*\n", text, re.M))
        at = includes[-1].end() if includes else 0
        text = text[:at] + f'#include "{header}"\n' + text[at:]
    return text


def follow(text, path, gave_up, graphs):
    """The calls of a C file that meant a macro of a header it includes, where
    that macro has just been renamed (else they would now mean the slot
    header's, of another type)."""
    if not gave_up:
        return text
    include = next((d / "include" for d in path.parents if (d / "include").is_dir()), ROOT / "include")
    graph = graphs.setdefault(include, {})

    def included(source):
        return re.findall(r'^#include "([^"]+)"', source, re.M)

    seen, todo = set(), included(text)
    while todo:
        header = todo.pop()
        if header in seen:
            continue
        seen.add(header)
        if header not in graph:
            file = include / header
            graph[header] = included(file.read_text(errors="surrogateescape")) if file.exists() else []
        todo += graph[header]
    for header, names in gave_up.items():
        if header.parent == include and header.name in seen:
            for name in names:
                if not re.search(rf"^#define {name}\b", text, re.M):
                    text = re.sub(rf"\b{name}\b(?=\s*\()", f"{name}Fn", text)
    return text


def main():
    addresses, usual = read_header("slots.h")
    text = (ROOT / "include/btl_slots.h").read_text()
    btl = {n: n for n in re.findall(r"^extern unsigned char (\w+)Slot\[\];", text, re.M)}
    btl_usual = usual_types(text)
    paths = [Path(a).resolve() for a in sys.argv[1:]] or \
        sorted([*(ROOT / "src").rglob("*.c"), *(ROOT / "parked").rglob("*.c"), *(ROOT / "include").glob("*.h")])
    paths = [p for p in paths if p.name not in ("slots.h", "btl_slots.h")]
    # headers first: a macro that gives up a slot's name takes its callers along
    paths.sort(key=lambda p: p.suffix != ".h")
    gave_up, graphs = {}, {}            # header -> the names, include directory -> its include graph
    changed = 0
    for path in paths:
        old = path.read_text(errors="surrogateescape")
        if path.parent.name == "modules":
            new = convert(old, "btl_slots.h", btl, btl_usual)
        else:
            new = convert(old, "slots.h", addresses, usual, path.suffix == ".h")
        if path.suffix == ".h":
            names = {n for n in usual if re.search(rf"^#define {n}\b", old, re.M)
                     and re.search(rf"^#define {n}Fn\b", new, re.M)}
            if names:
                gave_up[path] = names
        else:
            new = follow(new, path, gave_up, graphs)
        if new != old:
            path.write_text(new, errors="surrogateescape")
            changed += 1
    print(f"slots.py: {changed} files changed")


if __name__ == "__main__":
    main()
