"""The seven code files of Grandia II (USA, SLUS_201.94) and where they load."""

import re
from pathlib import Path
from typing import NamedTuple

INCLUDE = Path(__file__).resolve().parent.parent / "include"
FUNCS_HEADER = re.compile(r'^#define (\w+_SUFFIX) (\w+)\n#include "(\w+_funcs\.h)"$', re.M)


class Binary(NamedTuple):
    name: str       # short name: asm/<name>, src/<name>, config/<name>.yaml
    path: str       # path on the disc, and under disc/ and build/
    sha1: str
    vram: int       # load address


MAIN_VRAM = 0x250000
MAIN_FILE_OFFSET = 0x1000   # the ELF's only PT_LOAD segment
MAIN_LOAD_SIZE = 0x1B1984

BINARIES = [
    Binary("main", "SLUS_201.94", "c79a858254886e20947ab55baa6e41efe9251d96", MAIN_VRAM),
    Binary("field", "BIN/FIELD.BIN", "bd46b03611f1029183879b471ebfbea1a3dae67a", 0x178000),
    Binary("battle", "BIN/BATTLE.BIN", "ccddd318d3510478e7990b67256af64541018970", 0x108000),
    Binary("title", "BIN/GR2TITLE.BIN", "6d7c2d51e3e7b7373df130f9d24848397320e3f6", 0x178000),
    Binary("movie", "BIN/GR2MOVIE.BIN", "0775011d256641f77d7be3ab1131659cabd94c9e", 0x108000),
    Binary("ending", "BIN/ENDING.BIN", "d2647cec0d1db9c881b161fb682a5dfae0937dd8", 0x178000),
    Binary("copylogo", "BIN/COPYLOGO.BIN", "4256c4468294794b1b07ef1288532f79fa97b444", 0x108000),
]
# The battle modules (tools/modules.py): not one file of the disc but 160, placed
# apart in one image that the build makes. BINARIES, what `make check` rebuilds
# whole, leaves it out.
MODULES = Binary("modules", "../build/modules/modules.rom", "", 0x01000000)
BY_NAME = {b.name: b for b in [*BINARIES, MODULES]}


def with_shared_functions(text):
    """C source with the functions a `*_funcs.h` header gives it (include/field_vec_funcs.h)
    written out under the names they get, for finding out what a file defines."""
    others = dict(re.findall(r"^#define (\w+) (\w+)$", text, re.M))  # copies named otherwise

    def functions(m):
        suffix, header = m[2], (INCLUDE / m[3]).read_text()
        for name, macro in re.findall(r"^#define (\w+) (\w+\(.*\))$", header, re.M):
            if "_NAME(" in macro or "_PASTE(" in macro:
                full = suffix + name if macro.endswith(f"_SUFFIX, {name})") else name + suffix
                full = others.get(name, others.get(full, full))
                header = re.sub(rf"(?<!#define )\b{name}\(", f"{full}(", header)
        return re.sub(r"^#.*\n", "", header, flags=re.M)
    return FUNCS_HEADER.sub(functions, text)
