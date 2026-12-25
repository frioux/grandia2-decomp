#!/usr/bin/env python3
"""Write C for the functions whose shape says all there is to say: empty
functions, constants, global and field accessors, and one-call wrappers.

    trivial.py <binary>...    (in the build container, after `make split`)

Run `make check` afterwards; it is the proof.
"""

import re
import sys

from binaries import BY_NAME
from decomp import ROOT, add, asm_functions

LOADS = {"lw": "s32", "lh": "s16", "lhu": "u16", "lb": "s8", "lbu": "u8", "lwc1": "f32", "ld": "s64"}
STORES = {"sw": "s32", "sh": "s16", "sb": "s8", "swc1": "f32", "sd": "s64"}
SYMBOL = r"%(hi|lo)\((\w+)\)"


def instructions(body):
    out = []
    for line in body:
        if "*/" in line:
            text = line.split("*/", 1)[1].split("#")[0].split(None, 1)
            out.append((text[0], [a.strip() for a in text[1].split(",")] if len(text) > 1 else []))
    return out


def number(text):
    return int(text, 0)


def declaration(kind, name):
    return f"extern {kind} {name};"


def shape(name, ins):
    """(declarations, definition) for a recognised function, or None."""
    ops = [m for m, _ in ins]
    a = [x for _, x in ins]

    if ops == ["jr", "nop"] and a[0] == ["$ra"]:
        return [], f"void {name}(void) {{\n}}\n"

    if ops[:1] == ["jr"] and len(ins) == 2 and a[0] == ["$ra"]:
        m, x = ins[1]
        if m == "daddu" and x == ["$v0", "$zero", "$zero"]:
            return [], f"s32 {name}(void) {{\n    return 0;\n}}\n"
        if m == "addiu" and x[:2] == ["$v0", "$zero"]:
            return [], f"s32 {name}(void) {{\n    return {x[2]};\n}}\n"
        if m == "daddu" and x == ["$v0", "$a0", "$zero"]:
            return [], f"s32 {name}(s32 value) {{\n    return value;\n}}\n"
        field = len(x) == 2 and re.fullmatch(r"(-?\w+)\(\$a0\)", x[1])
        if field:
            offset = field.group(1)
            if m in LOADS and x[0] in ("$v0", "$f0"):
                kind = LOADS[m]
                return [], f"{kind} {name}(u8 *p) {{\n    return *({kind} *)(p + {offset});\n}}\n"
            if m in STORES and x[0] in ("$a1", "$f12", "$zero"):
                kind = STORES[m]
                if x[0] == "$zero":
                    if m == "swc1":
                        return None
                    return [], f"void {name}(u8 *p) {{\n    *({kind} *)(p + {offset}) = 0;\n}}\n"
                return [], (f"void {name}(u8 *p, {kind} value) {{\n"
                            f"    *({kind} *)(p + {offset}) = value;\n}}\n")

    # global accessors: lui; jr ra; load/store/addiu
    if ops[:2] == ["lui", "jr"] and len(ins) == 3 and a[1] == ["$ra"]:
        high = re.fullmatch(SYMBOL, a[0][1])
        if not high:
            return None
        symbol, base = high.group(2), a[0][0]
        m, x = ins[2]
        if m == "addiu" and x[0] == "$v0" and x[1] == base and x[2] == f"%lo({symbol})":
            return [declaration("u8", f"{symbol}[]")], f"u8 *{name}(void) {{\n    return {symbol};\n}}\n"
        if len(x) != 2 or x[1] != f"%lo({symbol})({base})":
            return None
        if m in LOADS and x[0] in ("$v0", "$f0"):
            kind = LOADS[m]
            return [declaration(kind, symbol)], f"{kind} {name}(void) {{\n    return {symbol};\n}}\n"
        if m in STORES and x[0] in ("$a0", "$f12", "$zero") and not (m == "swc1" and x[0] == "$zero"):
            kind = STORES[m]
            argument, value = ("void", "0") if x[0] == "$zero" else (f"{kind} value", "value")
            return [declaration(kind, symbol)], f"void {name}({argument}) {{\n    {symbol} = {value};\n}}\n"

    # one call, in the jump's delay slot the last argument
    if ops == ["j", "nop"] and not a[0][0].startswith("."):
        callee = a[0][0]
        return [declaration("void", f"{callee}(void)")], f"void {name}(void) {{\n    {callee}();\n}}\n"
    if ops == ["j", "addiu"] and a[1][1] == "$zero" and re.fullmatch(r"\$a[0-3]", a[1][0]):
        callee, last = a[0][0], int(a[1][0][2])
        params = [f"s32 a{i}" for i in range(last)] or ["void"]
        passed = [f"a{i}" for i in range(last)] + [str(number(a[1][2]))]
        types = ", ".join(["s32"] * (last + 1))
        return ([declaration("void", f"{callee}({types})")],
                f"void {name}({', '.join(params)}) {{\n    {callee}({', '.join(passed)});\n}}\n")
    # a call with one string or table argument
    if ops == ["lui", "j", "addiu"] and a[0][0] == "$a0":
        high = re.fullmatch(SYMBOL, a[0][1])
        if high and a[2] == ["$a0", "$a0", f"%lo({high.group(2)})"]:
            symbol, callee = high.group(2), a[1][0]
            return ([declaration("char", f"{symbol}[]"), declaration("void", f"{callee}(char *)")],
                    f"void {name}(void) {{\n    {callee}({symbol});\n}}\n")

    # an overlay calling through the main executable's table at 0x100000
    if ops == ["addiu", "sd", "lui", "lw", "jalr", "nop", "ld", "jr", "addiu"] and a[0][2] == "-0x10":
        high = re.fullmatch(r"\((0x10\w{4}) >> 16\)", a[2][1])
        if high:
            slot = high.group(1)
            return [], f"void {name}(void) {{\n    (*(void (**)(void)){slot})();\n}}\n"
    return None


def declared_name(declaration_line):
    return re.search(r"(\w+)(\(|\[|;)", declaration_line).group(1)


def main():
    for binary in sys.argv[1:]:
        b = BY_NAME[binary]
        functions = asm_functions(binary)
        done = 0
        for name, (address, body) in sorted(functions.items(), key=lambda f: f[1][0]):
            found = shape(name, instructions(body))
            # the first function is the overlay's crt0, not C
            if not found or address - b.vram < 0x40:
                continue
            declarations, definition = found
            # the file this one would join must not declare its names otherwise
            config = (ROOT / f"config/{binary}.yaml").read_text()
            previous = re.findall(rf"\[0x([0-9A-F]+), c, (\w+)\]\n      - \[0x{address - b.vram:06X}, asm,", config)
            if previous:
                path = ROOT / f"src/{binary}/{previous[0][1]}.c"
                text = path.read_text()
                if any(re.search(rf"\b{declared_name(d)}\b", text) and d not in text for d in declarations):
                    continue
            before = set((ROOT / f"src/{binary}").glob("*.c"))
            add(binary, name, functions)
            config = (ROOT / f"config/{binary}.yaml").read_text()
            start = address - b.vram
            owner = [n for o, n in re.findall(r"\[0x([0-9A-F]+), c, (\w+)\]", config) if int(o, 16) <= start][-1]
            path = ROOT / f"src/{binary}/{owner}.c"
            text = path.read_text()
            new = [d for d in declarations if d not in text]
            if new:
                lines = text.split("\n")
                at = max(i for i, l in enumerate(lines) if l.startswith(("#include", "extern"))) + 1
                if lines[at - 1].startswith("#include"):
                    new = [""] + new
                lines[at:at] = new
                text = "\n".join(lines)
            path.write_text(text + "\n" + definition)
            done += 1
        print(f"{binary}: {done} functions written")


if __name__ == "__main__":
    main()
