"""What m2c can be told about the code it is drafting: the prototypes and data
declarations the tree already has, and for functions not yet written the
signature m2c itself gave them. Without this every call is drafted with the
arguments m2c guesses from the caller alone, and a missing or extra argument is
one of the commonest reasons a draft does not match.

Only common.h's types are used, so that a declaration can be copied into any
draft: a pointer to anything else becomes `void *`, and a declaration with any
other type is left out.
"""

import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import modules  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]

TYPES = {"void", "char", "short", "int", "long", "float", "double", "signed", "unsigned", "const", "volatile",
         "s8", "u8", "s16", "u16", "s32", "u32", "s64", "u64", "s128", "f32"}
DEFINITION = re.compile(r"^(?!extern|typedef|static)([A-Za-z_][\w \t]*?[\w \t\*]*?)\b(\w+)\(([^;{]*?)\)\s*\{", re.M)
EXTERN = re.compile(r"^extern\s+([^;(]*?)\b(\w+)\s*((?:\[\w*\])*)\s*;", re.M)


def plain(type_text):
    """`type_text` in common.h's types, or None."""
    words = re.findall(r"\w+|\*", type_text)
    stars = words.count("*")
    names = [w for w in words if w != "*"]
    if all(w in TYPES for w in names) and names:
        return " ".join(names) + (" " + "*" * stars if stars else "")
    return "void " + "*" * stars if stars else None


def prototype(returns, name, parameters):
    """A declaration of the function, or None if it uses types of its own."""
    returns = plain(returns)
    if returns is None:
        return None
    parameters = parameters.strip()
    if parameters in ("", "void"):
        return f"{returns} {name}({parameters});"
    found = []
    for p in parameters.split(","):
        if "(" in p or "[" in p or "..." in p:
            return f"{returns} {name}();"
        m = re.fullmatch(r"\s*(.*?)(\w+)?\s*", p)
        kind, word = m.group(1), m.group(2)
        if word and (not kind.strip() or word in TYPES):
            kind, word = p, None                # a type alone
        kind = plain(kind)
        if kind is None:
            return f"{returns} {name}();"
        found.append(kind)
    return f"{returns} {name}({', '.join(found)});"


# the compiler's double routines, so that m2c passes them what they take
ROUTINES = {"fptodp": "s64 fptodp(f32);", "litodp": "s64 litodp(s64);", "dptofp": "f32 dptofp(s64);",
            "dptoli": "s32 dptoli(s64);", "dpadd": "s64 dpadd(s64, s64);", "dpsub": "s64 dpsub(s64, s64);",
            "dpmul": "s64 dpmul(s64, s64);", "dpdiv": "s64 dpdiv(s64, s64);", "dpcmp": "s32 dpcmp(s64, s64);"}


def from_sources(binary):
    """{name: declaration line} from the C of main (shared by every overlay)
    and of the binary."""
    functions, data = {}, {}
    for directory in dict.fromkeys(("main", binary)):
        for path in sorted((ROOT / f"src/{directory}").glob("*.c")):
            text = re.sub(r"/\*.*?\*/|//[^\n]*", "", path.read_text(), flags=re.S)
            for returns, name, parameters in DEFINITION.findall(text):
                if line := prototype(returns, name, parameters):
                    functions[name] = "extern " + line
            for kind, name, array in EXTERN.findall(text):
                if (kind := plain(kind)) is not None:
                    # an unknown pointee is bytes: m2c can index them
                    kind = kind.replace("void *", "u8 *")
                    data.setdefault(name, set()).add(f"extern {kind} {name}{array};")
    # data that files declare differently is left to each draft
    functions.update({n: lines.pop() for n, lines in data.items() if len(lines) == 1})
    functions.update({n: "extern " + line for n, line in ROUTINES.items()})
    if binary == "modules":
        # a copy of a written function, called under its own address
        for copy, first in modules.aliases().items():
            name, alias = modules.name_of(f"{first:08X}"), modules.name_of(f"{copy:08X}")
            if copy != first and name in functions:
                functions[alias] = re.sub(rf"\b{name}\b", alias, functions[name])
    return functions


def from_draft(name, definition):
    """The prototype a drafted definition implies."""
    if m := DEFINITION.search(definition):
        if m.group(2) == name and (line := prototype(*m.groups())):
            return "extern " + line
    return None


def text_of(declarations):
    """The context file: common.h's types, then the declarations."""
    common = (ROOT / "include/common.h").read_text()
    typedefs = "\n".join(l for l in common.splitlines() if l.startswith("typedef"))
    return typedefs + "\n\n" + "\n".join(line.removeprefix("extern ") for line in declarations.values()) + "\n"


def used_by(declarations, definition):
    """The context's lines for what a draft made with it refers to: m2c does
    not repeat them."""
    words = set(re.findall(r"\b\w+\b", definition))
    return [declarations[n] for n in sorted(words) if n in declarations]
