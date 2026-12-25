"""C source handling shared by permute.py, levers.py and sweep.py."""

import re
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]

_PRELUDE = None


def preprocess(text):
    """The source as the compiler sees it, without line markers or comments."""
    return subprocess.run(["cpp", "-P", "-nostdinc", "-undef", "-DPERMUTER", "-I", str(ROOT / "include"), "-"],
                          input=text, check=True, capture_output=True, text=True).stdout


def clean(text):
    """A preprocessed candidate back in the tree's form: common.h's own
    declarations replaced by the #include."""
    global _PRELUDE
    if _PRELUDE is None:
        _PRELUDE = {line.strip() for line in preprocess('#include "common.h"\n').splitlines() if line.strip()}
    # (pycparser drops the attribute that makes s128 what it is, so its line is
    # known by name)
    body = [line for line in text.splitlines()
            if line.strip() not in _PRELUDE and not re.fullmatch(r"\s*typedef [\w ]+ s128;", line)]
    if any(line.strip() == "{" for line in body):
        body = tidy(body)
    out = re.sub(r"\n{3,}", "\n\n", "\n".join(body)).strip("\n")
    out = out.replace('__asm__("")', "NO_TAIL_CALL()")
    return f'#include "common.h"\n\n{out}\n'


def tidy(lines):
    """pycparser's layout in the tree's: braces on the line, four-space indents."""
    out = []
    for line in lines:
        if not line.strip():
            continue
        line = " " * 2 * (len(line) - len(line.lstrip(" "))) + line.lstrip(" ")
        if line.strip() == "{" and out and not out[-1].rstrip().endswith((";", "{", "}")):
            out[-1] += " {"
            continue
        if line.strip().startswith("else") and out and out[-1].strip() == "}":
            line = out.pop() + " " + line.strip()
        out.append(line)
    # one blank line between the declarations and each function
    for i in range(len(out) - 1, 0, -1):
        if out[i][0] not in " {}" and "(" in out[i] and out[i].endswith("{") or \
                out[i - 1].startswith("extern") and not out[i].startswith("extern"):
            out.insert(i, "")
    return out


def with_marker(text, g):
    """`clean` output with the small-data marker a -G build needs."""
    return text.replace('#include "common.h"\n', f'#include "common.h"\n/* G: {g} */\n', 1) if g else text
