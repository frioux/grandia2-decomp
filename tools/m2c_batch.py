#!/usr/bin/env python3
"""Try m2c's draft of every small function; keep the ones that already match.

    m2c_batch.py [--max-instructions N] <binary>...   (in the build container, after `make split`)

A kept function is written to src/ only if the file it lands in compiles to
exactly the disc's code. Run `make check` afterwards.
"""

import argparse
import multiprocessing
import os
import re
import subprocess
import tempfile
from pathlib import Path

from binaries import BY_NAME
from compile import compile_c
from decomp import ROOT, add, asm_functions, function_text, size_of
from match import check_object, symbol_table

HEADER = '#include "common.h"\n'
SMALL_DATA = "/* G: 8 */\n"   # for code that addresses data through $gp
FIELD = re.compile(r"M2C_FIELD\(")


def rewrite_fields(code):
    """M2C_FIELD(p, T *, n) -> *(T *)((u8 *)(p) + n)"""
    while m := FIELD.search(code):
        depth, i, parts, last = 1, m.end(), [], m.end()
        while depth:
            c = code[i]
            depth += c == "("
            depth -= c == ")"
            if c == "," and depth == 1:
                parts.append(code[last:i].strip())
                last = i + 1
            i += 1
        parts.append(code[last:i - 1].strip())
        pointer, kind, offset = parts
        code = code[:m.start()] + f"(*({kind})((u8 *)({pointer}) + {offset}))" + code[i:]
    return code


def draft(name, body):
    """(declarations, definition) from m2c, or None."""
    with tempfile.NamedTemporaryFile("w", suffix=".s") as f:
        f.write(function_text(name, body))
        f.flush()
        run = subprocess.run(["m2c", "--target", "mipsee-gcc-c", "--valid-syntax", f.name],
                             capture_output=True, text=True, timeout=60)
    code = run.stdout
    if run.returncode or "M2C_ERROR" in code or "Decompilation failure" in code:
        return None
    code = re.sub(r"/\*.*?\*/", "", code, flags=re.S)
    code = re.sub(r"[ \t]*//.*$", "", code, flags=re.M)
    # an unknown return type is a function nothing uses the value of
    code = re.sub(r"^M2C_UNK (?=\w+\()", "void ", code, flags=re.M)
    code = rewrite_fields(code.replace("M2C_UNK", "s32")).replace("NULL", "0")
    # a call through a pointer at a fixed address needs parentheses
    code = re.sub(r"\*\(([\w \*]+\(\*\*\)\([^()]*\))\)(0x[0-9A-F]+)\(", r"(*(\1)\2)(", code)
    start = re.search(rf"^[\w \*]*\b{name}\([^;]*\{{", code, re.M)
    if not start:
        return None
    declarations = [d.strip() for d in code[:start.start()].split("\n") if d.strip()]
    declarations = [d if d.startswith("extern") else "extern " + d for d in declarations]
    declarations = [d for d in declarations if not re.search(rf"\b{name}\(", d)]
    return declarations, code[start.start():].strip() + "\n"


def unscaled(definition):
    """m2c sometimes counts a typed pointer's steps in bytes; count elements."""
    sizes = {"s16": 2, "u16": 2, "s32": 4, "u32": 4, "f32": 4, "s64": 8}
    for kind, name in re.findall(r"\b(s16|u16|s32|u32|f32|s64) \*(\w+)", definition):
        definition = re.sub(rf"(?<![\w*])({name} [+-]= )(0x[0-9A-F]+|\d+)\b",
                            lambda m: m.group(1) + str(int(m.group(2), 0) // sizes[kind]), definition)
    return definition


def variants_of(declarations, definition):
    """Ways to say the same draft; m2c can't see what decides between them."""
    found = [(declarations, definition)]
    # a tail call's value may or may not be returned
    if m := re.match(r"(?!void )[\w \*]+?\b(\w+\()", definition):
        body = re.sub(r"\breturn (\w+\()", r"\1", definition)
        found.append((declarations, "void " + body[m.start(1):]))
    # a global that is dereferenced is a pointer
    pointers = [re.sub(r"^extern (?:s32|u32) (D_\w+);$", r"extern u8 *\1;", d)
                if (m := re.match(r"extern \w+ (D_\w+);$", d))
                and re.search(rf"\*\({m.group(1)}\b|{m.group(1)} \+ ", definition) else d
                for d in declarations]
    if pointers != declarations:
        found += [(pointers, f) for _, f in found[:]]
    found += [(d, unscaled(f)) for d, f in found if unscaled(f) != f]
    return found


def assemble_file(text, declarations, definition):
    """`text` with the new declarations after the existing ones and the function appended."""
    new = [d for d in declarations if d not in text]
    if new:
        lines = text.split("\n")
        at = max(i for i, l in enumerate(lines) if l.startswith(("#include", "extern"))) + 1
        if lines[at - 1].startswith("#include"):
            new = [""] + new
        lines[at:at] = new
        text = "\n".join(lines)
    return text.rstrip("\n") + "\n\n" + definition


def builds_and_matches(text, addresses, image, vram, names, workdir):
    source = Path(workdir) / "t.c"
    source.write_text(text)
    obj = Path(workdir) / "t.o"
    # compiler messages from failed guesses are noise
    saved = os.dup(2)
    with open(os.devnull, "w") as null:
        os.dup2(null.fileno(), 2)
        try:
            compile_c(source, obj)
        except subprocess.CalledProcessError:
            return False
        finally:
            os.dup2(saved, 2)
            os.close(saved)
    return check_object(obj, addresses, image, vram, names) >= set(addresses)


def uses_gp(body):
    return any("%gp_rel(" in line for line in body)


def attempt(job):
    name, address, body, image_path, vram, names = job
    try:
        found = draft(name, body)
    except (subprocess.TimeoutExpired, ValueError, IndexError):
        return name, None
    if not found:
        return name, None
    declarations, definition = found
    image = Path(image_path).read_bytes()
    header = HEADER + (SMALL_DATA if uses_gp(body) else "")
    with tempfile.TemporaryDirectory() as workdir:
        for d, f in variants_of(declarations, definition):
            text = assemble_file(header, d, f)
            if builds_and_matches(text, {name: address}, image, vram, names, workdir):
                return name, (d, f)
    return name, None


def defined_in(text):
    return re.findall(r"^(?!extern)[A-Za-z][\w \*]*?\b(\w+)\([^;]*\{", text, re.M)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--max-instructions", type=int, default=120)
    ap.add_argument("binaries", nargs="+", choices=list(BY_NAME))
    args = ap.parse_args()
    for binary in args.binaries:
        b = BY_NAME[binary]
        image_path = ROOT / "disc" / ("main.rom" if binary == "main" else b.path)
        image = image_path.read_bytes()
        names = symbol_table(binary)
        functions = asm_functions(binary)
        jobs = [(name, address, body, image_path, b.vram, names)
                for name, (address, body) in functions.items()
                # not the crt0, not functions needing a jump table
                if address - b.vram >= 0x40 and size_of(body) <= 4 * args.max_instructions
                and not any(re.search(r"\bjr\s+\$(?!ra)", line) for line in body)]
        with multiprocessing.Pool() as pool:
            found = {n: r for n, r in pool.map(attempt, jobs, chunksize=4) if r}
        done = 0
        with tempfile.TemporaryDirectory() as workdir:
            for name in sorted(found, key=lambda n: functions[n][0]):
                address = functions[name][0]
                declarations, definition = found[name]
                config = ROOT / f"config/{binary}.yaml"
                before = config.read_text()
                add(binary, name, functions)
                start = address - b.vram
                owner = [n for o, n in re.findall(r"\[0x([0-9A-F]+), c, (\w+)\]", config.read_text())
                         if int(o, 16) <= start][-1]
                path = ROOT / f"src/{binary}/{owner}.c"
                text = assemble_file(path.read_text(), declarations, definition)
                if uses_gp(functions[name][1]) and SMALL_DATA not in text:
                    text = text.replace(HEADER, HEADER + SMALL_DATA)
                wanted = {n: address if n == name else int(n[-8:], 16) if re.search(r"_[0-9A-F]{8}$", n)
                          else names[n] for n in defined_in(text)}
                if builds_and_matches(text, wanted, image, b.vram, names, workdir):
                    path.write_text(text)
                    done += 1
                    continue
                # its declarations clash with the file before it: a file of its own
                config.write_text(before)
                add(binary, name, functions, join=False)
                path = ROOT / f"src/{binary}/{address:X}.c"
                header = HEADER + (SMALL_DATA if uses_gp(functions[name][1]) else "")
                path.write_text(assemble_file(header, declarations, definition))
                done += 1
        print(f"{binary}: {done} of {len(jobs)} drafts match", flush=True)


if __name__ == "__main__":
    main()
