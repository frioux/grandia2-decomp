#!/usr/bin/env python3
"""A decompiler for code built without optimisation (-O0 -g), as the battle
modules were.

    o0.py <binary> [--minutes N] [-j N] [--only NAMES] [--show func]

Such code is a transcription of its source: every variable lives on the stack
in declaration order, every statement ends in a store, a call or a branch, and
no value survives from one to the next. So the instructions are run
symbolically, the expression trees read off the registers at each statement's
end, and the control flow read off the branches' shapes. What comes out is
compiled and scored like any candidate; matches go to
build/sweep/wins/<binary>/, near misses to build/sweep/near/<binary>/.
--show prints the C for one function.
"""

import argparse
import copy
import difflib
import math
import multiprocessing
import re
import struct
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import core  # noqa: E402
import remote  # noqa: E402
from decomp import asm_functions, rodata_blocks  # noqa: E402
import modules  # noqa: E402


LINE = re.compile(r"^/\* \w+ (\w+) (\w+) \*/\s+(\S+)\s*(.*?)\s*(?:#.*)?$")
ARGS = ["$a0", "$a1", "$a2", "$a3", "$t0", "$t1", "$t2", "$t3"]
FARGS = [f"$f{i}" for i in range(12, 20)]
LOADS = {"lw": "s32", "lwu": "u32", "lh": "s16", "lhu": "u16", "lb": "s8", "lbu": "u8", "ld": "s64", "lwc1": "f32",
         "lq": "s128"}
STORES = {"sw": "s32", "sh": "s16", "sb": "s8", "sd": "s64", "swc1": "f32", "sq": "s128"}
SIZE = {"s8": 1, "u8": 1, "s16": 2, "u16": 2, "s32": 4, "u32": 4, "f32": 4, "s64": 8, "s128": 16, "f64": 8}
NEG = {"==": "!=", "!=": "==", "<": ">=", ">=": "<", ">": "<=", "<=": ">"}
MIRROR = {"==": "==", "!=": "!=", "<": ">", ">": "<", "<=": ">=", ">=": "<="}


def is_function(name):
    return name.startswith("func_") or name in modules.names().values()


class Give(Exception):
    """This function is beyond the decompiler."""


class E:
    """An expression: kind, operands, C type, and when its first operand was
    loaded (which side of a comparison came first)."""

    def __init__(self, kind, *a, t="s32", seq=0):
        self.kind, self.a, self.t, self.seq = kind, a, t, seq

    def __repr__(self):
        return f"E({self.kind}, {self.a}, {self.t})"


def K(value, t="s32"):
    return E("k", value, t=t)


class Call:
    def __init__(self, target, args):
        self.target, self.args = target, args
        self.used = None        # None, "s32", "f32", "f64": how the result was read
        self.emitted = False


def signed(v):
    return v - (1 << 32) if v & 0x80000000 else v


def number(v):
    if -256 < v < 256:
        return str(v)
    return hex(v) if v >= 0 else "-" + hex(-v)


def float_text(v):
    if math.isinf(v) or math.isnan(v):
        raise Give("odd float")
    for digits in range(1, 10):
        s = f"{v:.{digits}g}"
        if struct.pack("<f", float(s)) == struct.pack("<f", v):
            break
    if "e" not in s and "." not in s:
        s += ".0"
    return s + "f"


def from_bits(v):
    return struct.unpack("<f", struct.pack("<I", v & 0xFFFFFFFF))[0]


def double_from(v):
    return struct.unpack("<d", struct.pack("<Q", v & 0xFFFFFFFFFFFFFFFF))[0]


class Function:
    """One function's instructions and the facts of its frame."""

    def __init__(self, name, lines, tables, data, libgcc):
        self.name, self.tables, self.data, self.libgcc = name, tables, data, libgcc
        self.ins, self.labels = [], {}
        for line in lines:
            line = line.strip()
            if m := re.fullmatch(r"\.L(\w{8}):", line):
                self.labels[m.group(1)] = len(self.ins)
            elif m := LINE.match(line):
                ops = [o.strip() for o in m.group(4).split(",")] if m.group(4) else []
                self.ins.append((int(m.group(1), 16), m.group(3), ops))
        self.signed_divisions()
        self.compared_ternaries()
        self.frame()

    def signed_divisions(self):
        """`x / 8`: bgez x; (nop); addiu x, x, 7; sra x, x, 3."""
        ins = self.ins
        for i in range(len(ins) - 3):
            (_, op, ops), (_, _, mid), (a, add, add_ops), (at, sra, sra_ops) = ins[i:i + 4]
            if op == "bgez" and ins[i + 1][1] == "nop" and add == "addiu" and sra == "sra" \
                    and add_ops[0] == add_ops[1] == ops[0] == sra_ops[1] \
                    and self.labels.get(ops[-1].removeprefix(".L")) == i + 3 \
                    and int(add_ops[2], 0) == (1 << int(sra_ops[2], 0)) - 1:
                ins[i] = (ins[i][0], "nop", [])
                ins[i + 2] = (a, "nop", [])
                ins[i + 3] = (at, "sdiv", sra_ops)
                del self.labels[ops[-1].removeprefix(".L")]

    def compared_ternaries(self):
        """`x < (c ? a : b)` as a condition: each arm compares and jumps by
        itself. Back into one comparison of `c ? x < a : x < b`."""
        ins = self.ins
        for i in range(len(ins) - 13):
            ops = [ins[k][1] for k in range(i, i + 14)]
            if ops[:12] != ["slti", "bnez", "nop", "b", "nop", "slti", "bnez", "nop", "b", "nop", "b", "nop"]:
                continue
            yes, no = ins[i + 1][2][-1], ins[i + 6][2][-1]
            if yes != no or self.labels.get(ins[i + 3][2][-1].removeprefix(".L")) != i + 10 \
                    or self.labels.get(ins[i + 8][2][-1].removeprefix(".L")) != i + 10 \
                    or self.labels.get(yes.removeprefix(".L")) != i + 12:
                continue
            join = f"J{ins[i][0]:08X}"
            self.labels[join] = i + 6
            ins[i + 1] = (ins[i + 1][0], "b", [".L" + join])
            for k in (i + 3, i + 8):
                ins[k] = (ins[k][0], "nop", [])

    def frame(self):
        saves, i = [], 0
        ins = self.ins
        if not ins or ins[0][1] != "addiu" or ins[0][2][0] != "$sp":
            raise Give("no frame")
        for i in range(1, len(ins)):
            op, ops = ins[i][1], ins[i][2]
            if op == "daddu" and ops == ["$fp", "$sp", "$zero"]:
                break
            if op in ("sd", "swc1", "sq", "sw") and ops[1].endswith("($sp)"):
                saves.append(int(ops[1].split("(")[0] or "0", 0))
            else:
                raise Give("prologue " + op)
        else:
            raise Give("no frame pointer")
        self.vars_size = min(saves) if saves else -int(ins[0][2][2], 0)
        self.params = []        # (register, offset, type)
        i += 1
        while i < len(ins) and ins[i][1] in STORES and ins[i][2][0] in ARGS + FARGS and ins[i][2][1].endswith("($fp)"):
            op, ops = ins[i][1], ins[i][2]
            self.params.append((ops[0], int(ops[1].split("(")[0], 0), STORES[op]))
            i += 1
        self.start = i
        # the epilogue: daddu $sp, $fp, $zero ... jr $ra
        for j in range(len(ins) - 1, i - 1, -1):
            if ins[j][1] == "daddu" and ins[j][2] == ["$sp", "$fp", "$zero"]:
                self.end = j
                break
        else:
            raise Give("no epilogue")

    def index(self, label):
        label = label.removeprefix(".L")
        if label not in self.labels:
            raise Give("no label " + label)
        return self.labels[label]


class State:
    def __init__(self):
        self.reg = {}
        self.fresh = {}         # register -> order of its write since the last statement
        self.count = 0
        self.calls = []         # not yet emitted
        self.fcc = None
        self.dead = False
        self.stored, self.stored_text = None, None
        self.stored_at = 0

    def copy(self):
        other = copy.copy(self)
        other.reg, other.fresh, other.calls = dict(self.reg), dict(self.fresh), list(self.calls)
        return other

    def write(self, register, value):
        old = self.reg.get(register)
        if register in self.fresh and old is not None and old.kind in ("var", "load"):
            self.dead = True            # loaded and never read: a ++ or --
        self.count += 1
        self.reg[register] = value
        self.fresh[register] = self.count


class Decompiler:
    def __init__(self, function, style=()):
        self.f, self.style = function, set(style)
        self.slots = {}         # offset -> type, as accessed
        self.ints = set()       # offsets of ints that pass through the FPU
        self.addressed = set()
        self.externs = {}       # symbol -> declaration
        self.signatures = {}    # function -> (return, argument types)
        self.seq = 0
        self.returns = None     # the type returned, once a value is
        self.gotos = set()
        self.labelled = {}
        self.copies = None
        self.unaligned = set()
        self.blocks = set()     # sizes of the structs copied
        for _, offset, t in function.params:
            self.slots[offset] = t
        self.param_at = {offset: f"a{n}" for n, (_, offset, _) in enumerate(function.params)}

    # --- expressions ---------------------------------------------------------

    def loaded(self, kind, *a, t):
        self.seq += 1
        return E(kind, *a, t=t, seq=self.seq)

    def get(self, state, register):
        if register == "$zero":
            return K(0)
        if register == "$fp" or register == "$sp":
            return E("fp", 0)
        value = state.reg.get(register)
        if value is None:
            raise Give("read of unset " + register)
        state.fresh.pop(register, None)
        if value.kind == "call":
            call = value.a[0]
            kind = "f32" if register.startswith("$f") else "s32"
            if call.used is None:
                call.used = kind
                value.t = kind
            if call in state.calls:
                state.calls.remove(call)
        return value

    def address(self, state, operand, grouped=False):
        """(base expression, offset) of a memory operand."""
        if m := re.fullmatch(r"%lo\((\w+)(?: \+ (0x\w+))?\)\((\$\w+)\)", operand):
            state.fresh.pop(m.group(3), None)
            return E("sym", m.group(1), t="ptr"), int(m.group(2) or "0", 0)
        m = re.fullmatch(r"(-?(?:0x)?[0-9A-Fa-f]*)\((\$\w+)\)", operand)
        if not m:
            raise Give("operand " + operand)
        offset = int(m.group(1) or "0", 0)
        if m.group(2) in ("$fp", "$sp"):
            return E("fp", 0), offset
        base = self.get(state, m.group(2))
        if base.kind == "bin" and base.a[0] == "+" and offset < 0:
            # lui, addu, negative offset: the assembler's way past 0x7fff
            for high, rest in ((base.a[1], base.a[2]), (base.a[2], base.a[1])):
                if high.kind == "k" and high.a[0] and not high.a[0] & 0xFFFF and rest.kind != "k":
                    return rest, high.a[0] + offset
        if base.kind == "k":
            return K(0), signed(base.a[0] & 0xFFFFFFFF) + offset
        if base.kind == "bin" and base.a[0] == "+" and base.a[2].kind == "k" and base.a[2].a[0] >= 0 \
                and "keepadd" not in self.style and not grouped and (not offset or "foldadd" in self.style or not (
                    base.a[1].kind == "load" and base.a[1].a[0].kind == "sym")):
            # (an access at an offset from a sum was written as a member of a pointer
            # expression: one member chain would have been a single offset)
            return base.a[1], base.a[2].a[0] + offset
        return base, offset

    def slot(self, offset, t, store=False):
        if offset in self.ints and t == "f32":
            return self.slots[offset]
        old = self.slots.get(offset)
        if old is None or not store and offset not in self.param_at and old != t:
            if old in (None, "s32", "s16", "s8", "u16", "u8"):
                self.slots[offset] = t
        elif old == "s32" and t == "f32":
            self.slots[offset] = t
        return self.slots[offset]

    def load(self, state, operand, t):
        base, offset = self.address(state, operand)
        if base.kind == "fp":
            offset += base.a[0]
            self.slot(offset, t)
            return self.loaded("var", offset, t=t)
        if base.kind == "k":
            if not 0x100000 <= offset < 0x2000000:
                raise Give("load from a number")
            return self.loaded("load", E("sym", f"D_{offset:08X}", t="ptr"), 0, t=t)
        if t == "s64" and base.kind == "sym" and self.is_at(operand):
            value = self.f.data(base.a[0], 8)
            return K(struct.unpack("<Q", value)[0], "s64")
        return self.loaded("load", base, offset, t=t)

    def is_at(self, operand):
        return operand.endswith("($at)")

    # --- rendering -------------------------------------------------------------

    def symbol(self, name):
        if is_function(name):
            self.externs.setdefault(name, None)
        elif name.startswith("jtbl_"):
            raise Give("jump table as a value")
        else:
            self.externs[name] = f"extern u8 {name}[];"
        return name

    def var(self, offset):
        return self.param_at.get(offset) or f"v{offset:X}"

    def text(self, e, want=None):
        kind = e.kind
        if kind == "k":
            v = e.a[0]
            if want == "f32":
                return float_text(from_bits(v))
            if want == "f64":
                return self.double(double_from(v))
            if e.t == "s64":
                return number(v if v < 1 << 63 else v - (1 << 64)) + "L"
            v &= 0xFFFFFFFF
            if e.t == "u32" and v >= 0x80000000 and want != "f32":
                return hex(v)
            return number(signed(v)) if want != "u32" else hex(v) + "U"
        if kind == "fk":
            if want == "f64":
                return self.double(e.a[0])
            return float_text(e.a[0])
        if kind == "dk":
            return self.double(e.a[0])
        if kind == "bits":
            if want == "f32" and e.a[0].kind == "k":
                return float_text(from_bits(e.a[0].a[0]))
            return self.text(e.a[0], want)
        if kind == "var":
            offset = e.a[0]
            declared = self.slots.get(offset, e.t)
            name = self.var(offset)
            if declared != e.t and e.t != "s32":
                return f"*({e.t} *)&{name}"
            return name
        if kind == "fp":
            self.addressed.add(e.a[0])
            return f"ADDR{e.a[0]}_"
        if kind == "sym":
            return self.symbol(e.a[0])
        if kind == "load":
            base, offset = e.a
            t = e.t
            if offset == 0:
                if base.kind == "bin" and base.a[0] == "+" and (found := self.local_element(base, t)):
                    return found
                if base.kind == "bin" and base.a[0] == "+":
                    return f"*({t} *){self.pointer(base)}"
                return f"*({t} *){self.wrap(base)}"
            if offset < 0 or offset % SIZE[t]:
                return f"*({t} *)((u8 *){self.wrap(base)} + {number(offset)})"
            return f"M({t}, {self.text(base)}, {hex(offset)})"
        if kind == "bin":
            op, x, y = e.a
            if e.t == "ptr":
                return self.pointer(e)
            # shifting what a routine returned takes a copy of it first; multiplying does not
            if op == "<<" and x.kind == "cast" and x.a[0] == "u32" and y.kind == "k":
                op, y = "*", K(1 << y.a[0])
            # gcc turns a - (b + k) into (a - k) - b
            if op == "-" and x.kind == "bin" and x.a[0] == "-" and x.a[2].kind == "k" and y.kind != "k" \
                    and "minus" not in self.style:
                y, x = E("bin", "+", y, x.a[2], t=y.t, seq=y.seq), x.a[1]
            if op == "+" and (found := self.element(x, y)):
                return f"(s32){found}"
            # (p + k) + x is compiled as p + (x + k), x worked out first
            if op in ("+", "-") and e.t != "f32" and e.t != "f64" and x.kind != "k" and y.kind == "bin" \
                    and y.a[0] in ("+", "-") and y.a[2].kind == "k" and y.a[1].kind != "k" and x.seq > y.a[1].seq > 0 \
                    and "noreassoc" not in self.style:
                inner, k = y.a[0], y.a[2]
                first = inner if op == "+" else "-" if inner == "+" else "+"
                return f"({self.wrap(x)} {first} {self.wrap(k)} {op} {self.wrap(y.a[1])})"
            # which side of a + or * was written first does not show in the
            # operation, only in the order of the loads before it
            if "swap" in self.style and op in ("+", "*") and y.kind == "load" and x.kind != "load":
                x, y = y, x
            elif "early" in self.style and op in ("+", "*") and 0 < earliest(y) < earliest(x):
                x, y = y, x
            cast = e.t if e.t in ("u32",) else None
            if e.t == "f32":
                left, right = self.text(x, "f32"), self.text(y, "f32")
            elif e.t == "f64":
                left, right = self.text(x, "f64"), self.text(y, "f64")
            elif op in ("<<", ">>"):
                left, right = self.wrap(x, cast), self.wrap(y)
                if cast and x.t != "u32":
                    left = f"(u32){left}"
                return f"({left} {op} {right})"
            else:
                left, right = self.wrap(x), self.wrap(y)
                if cast and x.t != "u32" and y.t != "u32":
                    left = f"(u32){left}"
                if x.t == "ptr" and y.t == "ptr":
                    left, right = f"(s32){left}", f"(s32){right}"
                elif x.t == "ptr" and op not in ("+", "-") or y.t == "ptr" and op != "+":
                    left = f"(s32){left}" if x.t == "ptr" else left
                    right = f"(s32){right}" if y.t == "ptr" else right
            return f"({left} {op} {right})"
        if kind == "cmp":
            op, x, y = e.a
            if x.t == "f32" or y.t == "f32":
                wanted = "f32"
            elif x.t == "f64" or y.t == "f64":
                wanted = "f64"
            else:
                wanted = None
            if y.kind not in ("k", "fk", "dk", "bits") and x.kind not in ("k", "fk", "dk", "bits") \
                    and (x.seq > y.seq if "nomirror" in self.style else (earliest(x) or x.seq) > (earliest(y) or y.seq)):
                op, x, y = MIRROR[op], y, x
            left, right = self.text(x, wanted), self.text(y, wanted)
            if e.t == "u32" and x.t != "u32" and y.t != "u32":
                left = f"(u32){left}"
            elif e.t != "u32" and op in ("<", ">", "<=", ">=") and x.kind == "var" \
                    and self.slots.get(x.a[0]) == "u32":
                left = f"(s32){left}"           # the slot is unsigned, this test is not
            return f"({left} {op} {right})"
        if kind == "?:":
            c, x, y = e.a
            arm = "f32" if e.t == "f32" else None
            return f"({self.condition_text(c)} ? {self.text(x, arm)} : {self.text(y, arm)})"
        if kind == "not":
            c = e.a[0]
            if c.kind == "cmp" and "not" not in self.style and "f32" in (c.a[1].t, c.a[2].t) \
                    and c.a[0] in ("<", "<=", ">", ">="):
                return self.text(E("cmp", NEG[c.a[0]], c.a[1], c.a[2], t=c.t, seq=c.seq))
            return f"!{self.wrap(c)}"
        if kind in ("&&", "||"):
            return "(" + f" {kind} ".join(self.text(x) for x in e.a) + ")"
        if kind == "un":
            op, x = e.a
            if op == "fabs":
                return f"__builtin_fabsf({self.text(x, 'f32')})"
            return f"({op}{self.wrap(x, e.t if e.t in ('f32', 'f64') else None)})"
        if kind == "cast":
            t, x = e.a
            if x.kind == "k" and t == "f32":
                return float_text(float(signed(x.a[0])))
            return f"(({t}){self.wrap(x, x.t if x.t in ('f32', 'f64') else None)})"
        if kind == "call":
            return self.call_text(e.a[0])
        raise Give("cannot say " + kind)

    def double(self, v):
        if math.isinf(v) or math.isnan(v):
            raise Give("odd double")
        s = f"{v:.17g}"
        for digits in range(1, 18):
            if float(f"{v:.{digits}g}") == v:
                s = f"{v:.{digits}g}"
                break
        return s if "." in s or "e" in s else s + ".0"

    def wrap(self, e, want=None):
        s = self.text(e, want)
        return s if re.fullmatch(r"[\w]+|\(.*\)", s) and balanced(s) else f"({s})"

    def element(self, x, y):
        """x + (i * size + offset) with the index worked out first: the address
        of an element of an array inside what x points to."""
        def indexed(e):
            if e.kind == "bin" and e.a[0] == "+" and e.a[2].kind == "k":
                e = e.a[1]
            return e.kind == "bin" and e.a[0] in ("*", "<<") and e.a[2].kind == "k"

        if indexed(x) and not indexed(y):
            x, y = y, x
        offset = 0
        if y.kind == "bin" and y.a[0] == "+" and y.a[2].kind == "k":
            y, offset = y.a[1], signed(y.a[2].a[0] & 0xFFFFFFFF)
        if not (y.kind == "bin" and y.a[0] in ("*", "<<") and y.a[2].kind == "k" and "noarray" not in self.style
                and x.seq and y.seq and offset >= 0):
            return None
        member = y.seq > x.seq          # the base was loaded first: an array that is a member
        if member and "nomember" in self.style:
            return None
        if x.kind == "bin" and x.a[0] == "+" and x.a[2].kind == "k" and "nofield" not in self.style:
            x, more = x.a[1], signed(x.a[2].a[0] & 0xFFFFFFFF)     # an array inside *x
            offset += more
            if offset < 0:
                return None
        size = y.a[2].a[0] if y.a[0] == "*" else 1 << y.a[2].a[0]
        element = f"struct {{ u8 b[{number(size)}]; }}"
        if offset or member:
            pad = f"u8 pad[{number(offset)}]; " if offset else ""
            kind = f"struct {{ {pad}{element} e[1]; }}"
            return f"((u8 *)&(({kind} *){self.wrap(x)})->e[{self.text(y.a[1])}])"
        return f"((u8 *)&(({element} *){self.wrap(x)})[{self.text(y.a[1])}])"

    def local_element(self, address, t):
        """v[i] of a local array, typed once all its uses are known (render)."""
        _, x, y = address.a
        for block, index in ((x, y), (y, x)):
            if block.kind == "fp" and index.kind in ("bin", "moved") and "untyped" not in self.style:
                if index.kind == "moved":
                    continue
                op, i, k = index.a
                size = k.a[0] if op == "*" and k.kind == "k" else 1 << k.a[0] if op == "<<" and k.kind == "k" else 0
                if size == SIZE[t]:
                    self.addressed.add(block.a[0])
                    return f"\x01{block.a[0]}\x02{t}\x02{self.text(i)}\x03"
        return None

    def pointer(self, e):
        """An address sum: bytes added to a pointer."""
        _, x, y = e.a
        if found := self.element(x, y):
            return found
        if x.t == "ptr":
            return f"({self.wrap(x)} + {self.wrap(y)})"
        if y.t == "ptr":
            return f"({self.wrap(x)} + {self.wrap(y)})"
        return f"({self.wrap(x)} + {self.wrap(y)})"

    def arg_type(self, e, register):
        if register.startswith("$f"):
            return "f32"
        if e.kind == "k" and e.t == "u32":
            return "u32"
        return "s64" if e.t in ("s64", "f64") else "s32"

    def call_text(self, call):
        call.emitted = True
        returns = "f32" if call.used == "f32" else "s32"
        kinds = [self.arg_type(e, r) for r, e in call.args]
        args = ", ".join(self.text(e, "f32" if r.startswith("$f") else None) for r, e in call.args)
        signature = ", ".join(kinds) or "void"
        target = call.target
        if target.kind == "sym" and is_function(target.a[0]):
            name = target.a[0]
            declared = self.signatures.setdefault(name, (returns, signature))
            self.externs[name] = None
            if declared == (returns, signature):
                return f"{name}({args})"
            return f"(({returns} (*)({signature})){name})({args})"
        if target.kind == "load" and target.a[0].kind == "sym" and target.a[1] == 0:
            where = self.symbol(target.a[0].a[0])
            return f"(*({returns} (**)({signature})){where})({args})"
        return f"(({returns} (*)({signature})){self.wrap(target)})({args})"

    # --- statements ------------------------------------------------------------

    def flush(self, state, out):
        """Calls whose results nothing took are statements of their own."""
        for call in state.calls:
            if not call.emitted:
                out.append(self.call_text(call) + ";")
        state.calls.clear()

    def statement(self, state, out, text):
        self.flush(state, out)
        out.append(text)
        state.fresh.clear()
        state.dead = False

    def finish_copy(self, state, out):
        if not self.copies:
            return
        pieces, self.copies = self.copies, None
        dst, src = pieces["dst"], pieces["src"]
        size = pieces["size"]
        if pieces.get("bytes"):
            self.unaligned.add(size)
        kind = f"Block{size}"
        self.blocks.add(size)
        d = self.text(E("bin", "+", dst[0], K(dst[1]), t="ptr")) if dst[1] else self.wrap(dst[0])
        s = self.text(E("bin", "+", src[0], K(src[1]), t="ptr")) if src[1] else self.wrap(src[0])
        if dst[0].kind == "fp":
            self.slot(dst[0].a[0] + dst[1], "s32", True)
            self.addressed.add(dst[0].a[0] + dst[1])
            d = f"ADDR{dst[0].a[0] + dst[1]}_"
        if src[0].kind == "fp":
            self.slot(src[0].a[0] + src[1], "s32", True)
            self.addressed.add(src[0].a[0] + src[1])
            s = f"ADDR{src[0].a[0] + src[1]}_"
        sides = []
        for (base, offset), pointer in ((dst, d), (src, s)):
            if offset > 0 and base.kind != "fp" and "blockptr" not in self.style:
                sides.append(f"M({kind}, {self.text(base)}, {number(offset)})")
            else:
                sides.append(f"*({kind} *){pointer}")
        self.statement(state, out, f"{sides[0]} = {sides[1]};")

    def store(self, state, out, op, ops):
        t = STORES[op]
        value = self.get(state, ops[0])
        # a store through a sum of its own (addiu, then a store): a member of a
        # structure inside the one pointed to, or "grouped" would have folded it
        base, offset = self.address(state, ops[1], grouped="grouped" in self.style)
        if op == "swc1" and value.kind == "bits" and value.a[0].kind == "cast":
            # an int made from a float and stored without leaving the FPU
            t, value = "s32", value.a[0]
        if base.kind == "k":
            base, offset = E("sym", f"D_{offset:08X}", t="ptr"), 0
        if base.kind == "fp":
            offset += base.a[0]
            if t == "s32" and value.kind == "k" and value.t == "u32":
                t = "u32"
                if self.slots.get(offset) == "s32":
                    self.slots[offset] = t
            if t in ("s8", "s16") and self.above(value, t):
                t = "u" + t[1:]
                if self.slots.get(offset) == "s" + t[1:]:
                    self.slots[offset] = t
            declared = self.slot(offset, t, True)
            name = self.var(offset)
            want = declared if declared in ("f32",) else None
            if t == "f32" and declared != "f32":
                name = f"*(f32 *)&{name}"
                want = "f32"
            elif declared == "f32" and t != "f32":
                if value.kind == "k" and value.a[0] == 0:
                    want = "f32"
                else:
                    name, want = f"*({t} *)&{name}", None
            self.assign(state, out, name, value, want)
            return
        want = "f32" if t == "f32" else None
        lhs = self.text(E('load', base, offset, t=t))
        old = value.a[1] if value.kind == "bin" else None
        if old is not None and old.kind == "load" and old.a[0] is base and old.a[1] == offset \
                and base.kind not in ("k", "sym") and value.a[0] in ("+", "-", "*", "/", "&", "|", "^"):
            # the address worked out once for both: a compound assignment
            if lhs.startswith("*"):
                lhs = f"({lhs})"
            state.stored, state.stored_text = None, None
            if value.a[0] in ("+", "-") and value.a[2].kind == "k" and value.a[2].a[0] == 1:
                self.statement(state, out, f"{lhs}{value.a[0] * 2};")
            else:
                self.statement(state, out, f"{lhs} {value.a[0]}= {self.text(value.a[2], want)};")
            return
        if value.kind == "bin" and value.a[0] in ("+", "-") and value.a[1].kind == "load" and CALLS.search(lhs) \
                and self.text(value.a[1], want) == lhs:
            # one call for an index used by the load and the store: x[f()]++
            if lhs.startswith("*"):
                lhs = f"({lhs})"
            state.stored, state.stored_text = None, None
            if value.a[2].kind == "k" and value.a[2].a[0] == 1:
                self.statement(state, out, f"{lhs}{value.a[0] * 2};")
            else:
                self.statement(state, out, f"{lhs} {value.a[0]}= {self.text(value.a[2], want)};")
            return
        previous = state.stored
        if value.kind == "k" and previous is not None and previous.kind == "k" and previous.a[0] == value.a[0] \
                and 0 < base.seq < state.stored_at and out and out[-1] == state.stored_text:
            # this address was worked out before the last store: a = b = 0
            out[-1] = state.stored_text = f"{lhs} = {out[-1]}"
            return
        self.assign(state, out, lhs, value, want)

    def above(self, value, t):
        """Whether a constant stored is one only an unsigned field would hold."""
        if value.kind == "?:":
            return self.above(value.a[1], t) or self.above(value.a[2], t)
        return value.kind == "k" and (1 << (8 * SIZE[t] - 1)) <= value.a[0] < (1 << (8 * SIZE[t]))

    def assign(self, state, out, lhs, value, want):
        if value is state.stored and value.kind != "k" and out and out[-1] == state.stored_text:
            # the same register again: a = b = x
            out[-1] = state.stored_text = f"{lhs} = {out[-1]}"
            return
        state.stored = value
        state.stored_text = None
        if state.dead and value.kind == "bin" and value.a[0] in ("+", "-") and value.a[2].kind == "k" \
                and value.a[2].a[0] == 1 and self.text(value.a[1]).strip("()") == lhs.strip("()"):
            if lhs.startswith("*"):
                lhs = f"({lhs})"
            self.statement(state, out, f"{lhs}{value.a[0] * 2};")
            return
        self.statement(state, out, f"{lhs} = {self.text(value, want)};")
        state.stored_text = out[-1]
        state.stored_at = self.tick()

    def step(self, state, out, i):
        """Run instruction i, which is not a branch."""
        _, op, ops = self.f.ins[i]
        if op in ("sdl", "swl"):
            return self.copy_store(state, out, op, ops)
        if op in ("sdr", "swr"):
            state.fresh.pop(ops[0], None)
            return
        if self.copies and op == "sw" and self.copy_tail(state, ops):
            return
        if self.copies and op == "lw" and (self.f.ins[i + 1][1] == "sw" and self.f.ins[i + 1][2][0] == ops[0]
                                           or self.f.ins[i + 1][1] in ("sdl", "swl")):  # the odd last word
            return state.write(ops[0], self.load(state, ops[1], "s32"))
        if self.copies and op not in ("ldl", "ldr", "lwl", "lwr", "nop"):
            self.finish_copy(state, out)
        if op == "nop":
            return
        if op in ("beql", "bnel"):          # the test for division by zero
            self.get(state, ops[1])
            return
        if op in STORES:
            return self.store(state, out, op, ops)
        if op in LOADS:
            value = self.load(state, ops[1], LOADS[op])
            return state.write(ops[0], value)
        d = ops[0] if ops else None
        g = lambda r: self.get(state, r)
        if op in ("ldl", "lwl"):
            base, offset = self.address(state, ops[1])
            size = 8 if op == "ldl" else 4
            return state.write(d, E("block", base, offset - size + 1, size))
        if op in ("ldr", "lwr"):
            return
        if op == "lui":
            if m := re.fullmatch(r"%hi\((\w+)(?: \+ \w+)?\)", ops[1]):
                return state.write(d, E("hi", m.group(1)))
            return state.write(d, K((int(ops[1], 0) << 16) & 0xFFFFFFFF))
        if op in ("addiu", "daddiu"):
            if m := re.fullmatch(r"%lo\((\w+)(?: \+ \w+)?\)", ops[2]):
                g(ops[1])
                return state.write(d, E("sym", m.group(1), t="ptr", seq=self.tick()))
            x, k = g(ops[1]), int(ops[2], 0)
            if x.kind == "fp":
                if ops[1] not in ("$fp", "$sp"):        # an element of a local block: (u8 *)v + k
                    return state.write(d, E("bin", "+", x, K(k), t="ptr", seq=self.tick()))
                return state.write(d, E("fp", x.a[0] + k, t="ptr", seq=self.tick()))
            if x.kind == "k":
                return state.write(d, K((x.a[0] + k) & 0xFFFFFFFF))
            if k < 0:
                return state.write(d, E("bin", "-", x, K(-k), t=x.t, seq=x.seq))
            return state.write(d, E("bin", "+", x, K(k), t=x.t, seq=x.seq))
        if op in ("ori", "andi", "xori"):
            x, k = g(ops[1]), int(ops[2], 0)
            if x.kind == "k":
                v = x.a[0] | k if op == "ori" else x.a[0] & k if op == "andi" else x.a[0] ^ k
                # lui and ori are how an unsigned constant is built
                return state.write(d, K(v, "u32" if op == "ori" and v >= 0x80000000 else x.t))
            sign = {"ori": "|", "andi": "&", "xori": "^"}[op]
            return state.write(d, E("bin", sign, x, K(k), t=x.t if x.t != "ptr" else "s32", seq=x.seq))
        if op == "sdiv":
            x = g(ops[1])
            return state.write(d, E("bin", "/", x, K(1 << int(ops[2], 0)), t="s32", seq=x.seq))
        if op in ("sll", "sra", "srl", "dsll", "dsll32", "dsrl", "dsrl32", "dsra", "dsra32"):
            x, k = g(ops[1]), int(ops[2], 0)
            if op.endswith("32"):
                k += 32
            if x.kind == "k":
                if op in ("sll", "dsll", "dsll32"):
                    v = x.a[0] << k
                    return state.write(d, K(v & (0xFFFFFFFF if op == "sll" else (1 << 64) - 1),
                                            "s32" if op == "sll" else "s64"))
                return state.write(d, K(x.a[0] >> k, x.t))
            if op == "sll":
                if x.kind == "moved":
                    return state.write(d, self.times(x.a[0], 1 << k))
                return state.write(d, E("bin", "<<", x, K(k), t="s32", seq=x.seq))
            if op in ("sra", "srl"):
                if x.kind == "bin" and x.a[0] == "<<" and x.a[2].a[0] == k and k in (16, 24):
                    t = ("s" if op == "sra" else "u") + str(32 - k)
                    return state.write(d, E("cast", t, x.a[1], t=t, seq=x.seq))
                t = "u32" if op == "srl" else "s32"
                if x.kind == "bin" and x.a[0] == "+" and x.a[2].kind == "bin" and x.a[2].a[:1] == (">>",) \
                        and x.a[2].t == "u32":
                    # signed division by a power of two
                    y = x.a[1]
                    return state.write(d, E("bin", "/", y, K(1 << k), t="s32", seq=y.seq))
                return state.write(d, E("bin", ">>", x, K(k), t=t, seq=x.seq))
            raise Give(op)
        if op in ("addu", "daddu", "subu", "and", "or", "xor", "nor", "slt", "sltu", "sllv", "srav", "srlv", "mul"):
            if op == "daddu" and ops[2] == "$zero":
                x = g(ops[1])
                if x.kind not in ("k", "fp", "call") and d in ("$v0", "$v1", "$a0", "$a1", "$a2", "$a3") \
                        and i + 1 < len(self.f.ins) and self.f.ins[i + 1][1] == "sll":
                    return state.write(d, E("moved", x, t=x.t, seq=x.seq))
                return state.write(d, x)
            x = g(ops[1])
            if op in ("slt", "sltu"):
                if len(ops) < 3:
                    raise Give(op)
            y = g(ops[2])
            x = x.a[0] if x.kind == "moved" and op not in ("addu", "subu") else x
            if op in ("addu", "subu"):
                return state.write(d, self.sum("+" if op == "addu" else "-", x, y))
            if op == "daddu":
                return state.write(d, self.sum("+", x, y))
            if op == "slt":
                return state.write(d, E("cmp", "<", x, y, seq=x.seq))
            if op == "sltu":
                if x.kind == "k" and x.a[0] == 0:
                    if y.kind == "bin" and y.a[0] == "^":
                        return state.write(d, E("cmp", "!=", y.a[1], y.a[2], seq=y.seq))
                    return state.write(d, E("cmp", "!=", y, K(0), seq=y.seq))
                return state.write(d, E("cmp", "<", x, y, t="u32", seq=x.seq))
            if op == "nor":
                if y.kind == "k" and y.a[0] == 0:
                    return state.write(d, E("un", "~", x, t=x.t, seq=x.seq))
                return state.write(d, E("un", "~", E("bin", "|", x, y, seq=x.seq), seq=x.seq))
            sign = {"and": "&", "or": "|", "xor": "^", "sllv": "<<", "srav": ">>", "srlv": ">>", "mul": "*"}[op]
            t = "u32" if op == "srlv" or "u32" in (x.t, y.t) else "s32"
            return state.write(d, E("bin", sign, x, y, t=t, seq=x.seq))
        if op in ("slti", "sltiu"):
            x, k = g(ops[1]), int(ops[2], 0)
            if op == "sltiu" and k == 1:
                if x.kind == "bin" and x.a[0] == "^":
                    return state.write(d, E("cmp", "==", x.a[1], x.a[2], seq=x.seq))
                return state.write(d, E("cmp", "==", x, K(0), seq=x.seq))
            return state.write(d, E("cmp", "<", x, K(k), t="u32" if op == "sltiu" else "s32", seq=x.seq))
        if op == "negu":
            x = g(ops[1])
            return state.write(d, E("un", "-", x, t=x.t, seq=x.seq))
        if op == "negu" or op == "subu":
            raise Give(op)
        if op == "mult" or op == "multu":
            if len(ops) == 3:
                x, y = g(ops[1]), g(ops[2])
                return state.write(d, E("bin", "*", x, y, t="s32", seq=x.seq))
            raise Give("mult to hi/lo")
        if op in ("div", "divu"):
            x, y = g(ops[-2]), g(ops[-1])
            state.lo = E("bin", "/", x, y, t="u32" if op == "divu" else "s32", seq=x.seq)
            state.hi = E("bin", "%", x, y, t="u32" if op == "divu" else "s32", seq=x.seq)
            return
        if op == "mflo":
            return state.write(d, state.lo)
        if op == "mfhi":
            return state.write(d, state.hi)
        if op == "break":
            return
        if op in ("add.s", "sub.s", "mul.s", "div.s"):
            x, y = g(ops[1]), g(ops[2])
            sign = {"add.s": "+", "sub.s": "-", "mul.s": "*", "div.s": "/"}[op]
            if sign == "+" and x is y:          # how x * 2.0f comes out
                sign, y = "*", E("fk", 2.0, 0x40000000, t="f32")
            return state.write(d, E("bin", sign, x, y, t="f32", seq=x.seq))
        if op in ("neg.s", "abs.s", "sqrt.s"):
            x = g(ops[1])
            if op == "sqrt.s":
                raise Give(op)
            return state.write(d, E("un", "-" if op == "neg.s" else "fabs", x, t="f32", seq=x.seq))
        if op == "mov.s":
            return state.write(d, g(ops[1]))
        if op == "mtc1":
            x = g(ops[0])
            if x.kind == "k":
                return state.write(ops[1], E("fk", from_bits(x.a[0]), x.a[0], t="f32"))
            return state.write(ops[1], E("bits", x, t="f32", seq=x.seq))
        if op == "mfc1":
            x = g(ops[1])
            return state.write(d, x.a[0] if x.kind == "bits" else x)
        if op == "cvt.s.w":
            x = g(ops[1])
            if x.kind == "bits":
                x = x.a[0]
            if x.kind == "fk":
                return state.write(d, E("cast", "f32", K(x.a[1]), t="f32"))
            if x.kind == "load" and x.t == "f32":       # an int, read by lwc1
                x = E("load", *x.a, t="s32", seq=x.seq)
            if x.kind == "var" and x.t == "f32":
                self.ints.add(x.a[0])
                self.slots[x.a[0]] = "s32"
                x = E("var", *x.a, t="s32", seq=x.seq)
            return state.write(d, E("cast", "f32", x, t="f32", seq=x.seq))
        if op in ("trunc.w.s", "cvt.w.s", ".word"):
            if op == ".word":
                word = int(ops[0].split()[0], 16)
                if word & 0xFFE0003F != 0x46000024 and word & 0xFFE0003F != 0x46000064:
                    raise Give("word")
                d, source = f"$f{(word >> 6) & 31}", f"$f{(word >> 11) & 31}"
            else:
                source = ops[1]
            x = g(source)
            return state.write(d, E("bits", E("cast", "s32", x, t="s32", seq=x.seq), t="f32", seq=x.seq))
        if op.startswith("c.") and op.endswith(".s"):
            x, y = g(ops[0]), g(ops[1])
            sign = {"c.eq.s": "==", "c.lt.s": "<", "c.le.s": "<="}.get(op)
            if not sign:
                raise Give(op)
            state.fcc = E("cmp", sign, x, y, seq=x.seq)
            return
        raise Give(op)

    def tick(self):
        self.seq += 1
        return self.seq

    def times(self, x, k):
        if x.kind == "bin" and x.a[0] == "*" and x.a[2].kind == "k":
            return E("bin", "*", x.a[1], K(x.a[2].a[0] * k), t="s32", seq=x.seq)
        return E("bin", "*", x, K(k), t="s32", seq=x.seq)

    def sum(self, sign, x, y):
        """x + y or x - y, putting back together a multiplication by a constant."""
        def factor(e):
            if e.kind == "moved":
                return e.a[0], 1, True
            if e.kind == "bin" and e.a[0] == "*" and e.a[2].kind == "k":
                return e.a[1], e.a[2].a[0], True
            if e.kind == "bin" and e.a[0] == "<<" and e.a[2].kind == "k":
                return e.a[1], 1 << e.a[2].a[0], False
            return e, 1, False

        (a, i, p), (b, j, q) = factor(x), factor(y)
        if (p or q) and a is b:
            return E("bin", "*", a, K(i + j if sign == "+" else i - j), t="s32", seq=a.seq)
        x = x.a[0] if x.kind == "moved" else x
        y = y.a[0] if y.kind == "moved" else y
        if x.kind == "fp" and y.kind != "k":
            pass
        t = "ptr" if "ptr" in (x.t, y.t) else "u32" if "u32" in (x.t, y.t) else "s32"
        return E("bin", sign, x, y, t=t, seq=x.seq)

    def copy_store(self, state, out, op, ops):
        value = self.get(state, ops[0])
        if value.kind != "block":
            raise Give("unaligned store")
        base, offset = self.address(state, ops[1])
        size = 8 if op == "sdl" else 4
        offset -= size - 1
        src, src_offset = value.a[0], value.a[1]
        base, offset = split(base, offset)          # a member, however the flags read other sums
        src, src_offset = split(src, src_offset)
        if src.kind == "fp":
            src, src_offset = E("fp", 0), src.a[0] + src_offset
        if base.kind == "fp":
            base, offset = E("fp", 0), base.a[0] + offset
        same = lambda a, b: a is b or a.kind == b.kind == "fp" or a.kind == b.kind == "var" and a.a == b.a \
            or a.kind == b.kind == "sym" and a.a == b.a
        c = self.copies
        if c:
            for side, b, o in (("dst", base, offset), ("src", src, src_offset)):
                start = c[side]
                if not (same(start[0], b) and 0 <= o - start[1] < c["size"] + 16):
                    self.finish_copy(state, out)
                    c = None
                    break
        if not c:
            self.copies = {"dst": (base, offset), "src": (src, src_offset), "size": size}
            self.copies["bytes"] = op == "swl"
        else:
            c["bytes"] = c["bytes"] or op == "swl"
            low = min(c["dst"][1], offset)
            c["size"] = max(c["dst"][1] + c["size"], offset + size) - low
            c["dst"] = (c["dst"][0], low)
            c["src"] = (c["src"][0], min(c["src"][1], src_offset))

    def copy_tail(self, state, ops):
        """A struct whose size is not a multiple of 8 ends in an aligned load
        and store around the unaligned ones; take them into the copy."""
        value, c = state.reg.get(ops[0]), self.copies
        if value is None or value.kind not in ("load", "var"):
            return False
        src = (E("fp", 0), value.a[0]) if value.kind == "var" else value.a
        base, offset = self.address(state, ops[1])
        if base.kind == "fp":
            base, offset = E("fp", 0), base.a[0] + offset
        for (found, at), (start, first) in ((src, c["src"]), ((base, offset), c["dst"])):
            if found.kind != start.kind or found.kind != "fp" and found.a != start.a or at != first + c["size"]:
                return False
        state.fresh.pop(ops[0], None)
        c["size"] += 4
        return True

    # --- calls and branches -------------------------------------------------------

    def call(self, state, out, target):
        _, op, ops = self.f.ins[target]
        if op == "jal":
            goal = E("sym", ops[0], t="ptr")
        else:
            goal = self.get(state, ops[-1])
        # arguments: the registers written for this statement and not yet read
        ints = []
        for r in ARGS:
            if r not in state.fresh:
                break
            ints.append(r)
        floats = []
        for r in FARGS:
            if r not in state.fresh:
                break
            floats.append(r)
        ordered = sorted(ints + floats, key=state.fresh.get)
        # each class in register order, the two interleaved as they were set
        queue_i, queue_f = iter(ints), iter(floats)
        ordered = [next(queue_f) if r in floats else next(queue_i) for r in ordered]
        args = [(r, self.get(state, r)) for r in ordered]
        libgcc = self.f.libgcc.get(ops[0]) if op == "jal" else None
        if libgcc:
            result = self.double_op(libgcc, [e for _, e in args])
            for r in list(state.reg):
                if r in ARGS or r in FARGS or r in ("$v0", "$v1", "$f0", "$f1", "$f2", "$f3"):
                    del state.reg[r]
            state.fresh.clear()
            state.write("$f0" if result.t == "f32" else "$v0", result)
            return
        # an earlier call nothing has read is a statement before this one
        if state.calls:
            self.flush(state, out)
        call = Call(goal, args)
        for r in list(state.reg):
            if r in ARGS or r in FARGS or r in ("$v0", "$v1", "$f0", "$f1", "$f2", "$f3"):
                del state.reg[r]
        state.fresh.clear()
        state.write("$v0", E("call", call, seq=self.tick()))
        state.write("$f0", E("call", call, t="f32", seq=self.seq))
        state.calls.append(call)

    def double_op(self, name, args):
        x = args[0]
        seq = x.seq or self.tick()

        def wide(e):
            if e.kind == "k":
                return E("dk", double_from(e.a[0]), t="f64")
            return e

        if name in ("dpadd", "dpsub", "dpmul", "dpdiv"):
            sign = {"dpadd": "+", "dpsub": "-", "dpmul": "*", "dpdiv": "/"}[name]
            return E("bin", sign, wide(x), wide(args[1]), t="f64", seq=seq)
        if name == "fptodp":
            return E("cast", "double", x, t="f64", seq=seq)
        if name == "dptofp":
            return E("cast", "f32", wide(x), t="f32", seq=seq)
        if name == "dptoli":
            return E("cast", "s32", wide(x), t="s32", seq=seq)
        if name == "litodp":
            return E("cast", "double", x, t="f64", seq=seq)
        if name == "fptoui":
            return E("cast", "u32", x, t="u32", seq=seq)
        if name == "dpcmp":
            return E("dpcmp", wide(x), wide(args[1]), seq=seq)
        raise Give("libgcc " + name)

    def jump_condition(self, state, i):
        """What must hold for the branch at i to be taken."""
        _, op, ops = self.f.ins[i]
        if op.endswith("l") and op not in ("bc1f", "bc1t"):
            raise Give("likely branch")
        if op in ("bc1f", "bc1t"):
            if state.fcc is None:
                raise Give("no comparison")
            return E("not", state.fcc) if op == "bc1f" else state.fcc
        x = self.get(state, ops[0])
        if op in ("beq", "bne"):
            y = self.get(state, ops[1])
            if y.kind == "k" and y.a[0] == 0:
                op = "beqz" if op == "beq" else "bnez"
            else:
                return E("cmp", "==" if op == "beq" else "!=", x, y, seq=x.seq)
        if x.kind == "dpcmp":
            sign = {"beqz": "==", "bnez": "!=", "blez": "<=", "bgtz": ">", "bltz": "<", "bgez": ">="}[op]
            return E("cmp", sign, x.a[0], x.a[1], seq=x.seq)
        if op == "bnez":
            return x
        if op == "beqz":
            return E("not", x)
        sign = {"blez": "<=", "bgtz": ">", "bltz": "<", "bgez": ">="}[op]
        return E("cmp", sign, x, K(0), seq=x.seq)

    # --- structure ---------------------------------------------------------------

    def negate(self, c):
        if c.kind == "not":
            return c.a[0]
        if c.kind == "cmp":
            op, x, y = c.a
            if (x.t == "f32" or y.t == "f32") and op not in ("==", "!="):
                # there is no c.gt.s: a > b is !(a <= b)
                if "not" in self.style:
                    return E("not", c)
            return E("cmp", NEG[op], x, y, t=c.t, seq=c.seq)
        return E("not", c)

    def condition_text(self, c):
        if c.kind == "cmp" and c.a[0] == "!=" and c.a[2].kind == "k" and c.a[2].a[0] == 0:
            c = c.a[1]
        s = self.text(c)
        if s.startswith("(") and s.endswith(")") and balanced(s[1:-1]):
            s = s[1:-1]
        return s

    def is_branch(self, i):
        op = self.f.ins[i][1]
        if op in ("beql", "bnel") and self.f.ins[i + 1][1] == "break":
            return False
        return op[0] == "b" and op != "break" or op in ("j", "jr")

    def target(self, i):
        return self.f.index(self.f.ins[i][2][-1])

    def after(self, i):
        """The next instruction that isn't a nop."""
        while i < len(self.f.ins) and self.f.ins[i][1] == "nop":
            i += 1
        return i

    def same(self, a, b):
        return self.after(a) == self.after(b)

    def condition_only(self, i, end, state):
        """If only the evaluation of a condition lies between i and the next
        conditional branch: (its index, the state there)."""
        saved, self.copies = self.copies, None      # a look ahead leaves no trace
        try:
            probe = state.copy()
            out = []
            for j in range(i, end):
                if j in self.label_at and j != i:
                    return None
                _, op, _ = self.f.ins[j]
                if self.is_branch(j):
                    if op in ("b", "j", "jr"):
                        return None
                    return j, probe
                if op in STORES or op in ("jal", "jalr", "sdl", "swl"):
                    return None
                try:
                    self.step(probe, out, j)
                except Give:            # it goes on from registers set before i
                    return None
            return None
        finally:
            self.copies = saved

    def block(self, i, end, ctx, state=None):
        """Statements of instructions [i, end)."""
        out = []
        state = state or State()
        while i < end:
            if i in self.loops and i not in ctx.get("open", ()):
                i = self.loop(i, out, ctx, state)
                continue
            address, op, ops = self.f.ins[i]
            if i in self.labelled:
                self.flush(state, out)      # a call not yet written comes first
                out.append(f"L{self.labelled[i]}:;")
            if op in ("jal", "jalr"):
                if self.copies:
                    self.finish_copy(state, out)
                self.call(state, out, i)
                i += 2 if i + 1 < end and self.f.ins[i + 1][1] == "nop" else 1
                continue
            if not self.is_branch(i):
                self.step(state, out, i)
                i += 1
                continue
            if self.copies:
                self.finish_copy(state, out)
            if op == "jr":
                i = self.switch(i, end, out, ctx, state)
                continue
            goal = self.target(i)
            if op in ("b", "j"):
                self.leave(state, out, ctx, goal, i + 2 >= end and ctx.get("tail"))
                i += 2 if i + 1 < end and self.f.ins[i + 1][1] == "nop" else 1
                state = State()
                continue
            if found := self.ternary(i, end, state):
                i = found
                continue
            i = self.branch(i, end, out, ctx, state)
            state = State()
        if self.copies:
            self.finish_copy(state, out)
        self.ending(state, out, ctx)
        return out

    def ending(self, state, out, ctx):
        """A value left in $v0 or $f0 where control reaches the epilogue is what
        the function returns."""
        if ctx.get("tail"):
            for register, t in (("$f0", "f32"), ("$v0", "s32")):
                value = state.reg.get(register)
                if value is not None and register in state.fresh and value.kind != "call":
                    self.returns = t
                    self.statement(state, out, f"return {self.text(self.get(state, register), t)};")
                    return
        self.flush(state, out)

    def leave(self, state, out, ctx, goal, last):
        if goal == self.f.end or self.after(goal) == self.f.end:
            for register, t in (("$f0", "f32"), ("$v0", "s32")):
                value = state.reg.get(register)
                if value is not None and register in state.fresh and value.kind != "call":
                    self.returns = t
                    self.statement(state, out, f"return {self.text(self.get(state, register), t)};")
                    return
            self.flush(state, out)
            if ctx.get("brk") is None or not self.same(goal, ctx["brk"]):
                out.append("return;")
                return
        if ctx.get("brk") is not None and self.same(goal, ctx["brk"]):
            self.statement(state, out, "break;")
        elif ctx.get("cont") is not None and self.same(goal, ctx["cont"]):
            self.statement(state, out, "continue;")
        else:
            self.gotos.add(goal)
            self.statement(state, out, f"goto L{self.labelled.setdefault(goal, goal)};")

    def branch(self, i, end, out, ctx, state):
        """An if starting at the conditional branch at i; returns where it ends."""
        jump = self.jump_condition(state, i)
        goal = self.target(i)
        if goal <= i:
            raise Give("backward branch outside a loop")
        nxt = i + 2 if i + 1 < len(self.f.ins) and self.f.ins[i + 1][1] == "nop" else i + 1
        self.flush(state, out)
        if found := self.compare_chain(i, state) or self.one_range(i, goal, nxt, state):
            return self.cases(found, end, out, ctx)
        if "nograph" not in self.style and (found := self.graph(i, jump, goal, nxt, end, state)):
            return self.then(*found, end, out, ctx)
        # if (a || b): every test that holds goes to the body, past a jump around it
        any_of, at = [jump], nxt
        while True:
            found = self.condition_only(at, end, State())
            if not found or not self.same(self.target(found[0]), goal):
                break
            any_of.append(self.jump_condition(found[1], found[0]))
            at = found[0] + 2 if self.f.ins[found[0] + 1][1] == "nop" else found[0] + 1
        if at < end and self.f.ins[at][1] in ("b", "j") and self.same(goal, at + 2):
            # if (!a) break; and the like: the test jumps round the jump
            away = self.target(at)
            if len(any_of) == 1 and away > goal and "body" not in self.style:
                if ctx.get("brk") is not None and self.same(away, ctx["brk"]):
                    word = "break;"
                elif ctx.get("cont") is not None and self.same(away, ctx["cont"]):
                    word = "continue;"
                elif (away == self.f.end or self.after(away) == self.f.end) and self.returns is None:
                    word = "return;"
                else:
                    self.gotos.add(away)
                    word = f"goto L{self.labelled.setdefault(away, away)};"
                out.append(f"if ({self.condition_text(self.negate(jump))}) {word}")
                return goal
        if at < end and self.f.ins[at][1] in ("b", "j") and self.same(goal, at + 2) and self.target(at) > goal:
            condition = any_of[0] if len(any_of) == 1 else E("||", *any_of)
            return self.then(condition, goal, self.target(at), end, out, ctx)
        # a || b: branches into the body, the last one past it
        ors = [jump]
        probe_at, probe_state = nxt, State()
        while True:
            found = self.condition_only(probe_at, end, probe_state)
            if not found:
                break
            j, after_state = found
            after = j + 2 if self.f.ins[j + 1][1] == "nop" else j + 1
            jumped = self.jump_condition(after_state, j)
            if self.same(after, goal):
                ors.append(self.negate(jumped))
                condition = E("||", *ors)
                return self.then(condition, after, self.target(j), end, out, ctx)
            if self.same(self.target(j), goal):
                ors.append(jumped)
                probe_at, probe_state = after, State()
                continue
            break
        return self.then(self.negate(jump), nxt, goal, end, out, ctx)

    def graph(self, i, jump, goal, nxt, end, state):
        """Any mix of && and ||: the tests that follow one another, each with
        where it goes when it holds and when not, merged pair by pair while one
        is the only way into the next. Returns then()'s arguments."""
        def skip(p):
            return p + 2 if self.f.ins[p + 1][1] == "nop" else p + 1

        def jumps_on(p):
            """Where a plain jump at p, right after a test, leads."""
            return self.target(p) if p < end and self.f.ins[p][1] in ("b", "j") else p

        nodes = {i: [jump, goal, jumps_on(nxt)]}
        after = {i: skip(nxt) if jumps_on(nxt) != nxt else nxt}
        p = after[i]
        probe = state       # a later test may go on from an earlier one's registers
        while p < end:
            found = self.condition_only(p, end, probe)
            if not found:
                break
            j, probe = found
            over = skip(j)
            nodes[p] = [self.jump_condition(probe, j), self.target(j), jumps_on(over)]
            after[p] = skip(over) if jumps_on(over) != over else over
            p = after[p]
        if len(nodes) < 2:
            return None
        order = list(nodes)

        def start_of(q):
            return next((n for n in order if n in nodes and self.same(n, q)), q)

        for node in nodes.values():
            node[1], node[2] = start_of(node[1]), start_of(node[2])
        last = {n: n for n in order}    # the last test each node has taken in
        changed = True
        while changed:
            changed = False
            for a in order:
                if a not in nodes:
                    continue
                c, t, f = nodes[a]
                for b, edge in ((f, 2), (t, 1)):
                    if b == a or b not in nodes or b == i \
                            or sum((n[1] == b) + (n[2] == b) for n in nodes.values()) != 1:
                        continue
                    d, bt, bf = nodes[b]
                    other = t if edge == 2 else f
                    if edge == 2 and self.same(bt, other):
                        nodes[a] = [E("||", c, d), t, bf]
                    elif edge == 2 and self.same(bf, other):
                        nodes[a] = [E("||", c, self.negate(d)), t, bt]
                    elif edge == 1 and self.same(bf, other):
                        nodes[a] = [E("&&", c, d), bt, f]
                    elif edge == 1 and self.same(bt, other):
                        nodes[a] = [E("&&", c, self.negate(d)), bf, f]
                    else:
                        continue
                    del nodes[b]
                    last[a] = max(last[a], last[b])
                    changed = True
                    break
        condition, t, f = nodes[i]
        if last[i] == i:
            return None
        body = after[last[i]]
        if self.same(t, body) and f > body:
            return condition, body, f
        if self.same(f, body) and t > body:
            return self.negate(condition), body, t
        return None

    def then(self, condition, start, goal, end, out, ctx):
        """if (condition) { [start, goal) } [else { [goal, ...) }]"""
        ands = [condition]
        while True:
            found = self.condition_only(start, min(goal, end), State())
            if not found:
                break
            j, probe = found
            if not self.same(self.target(j), goal):
                break
            ands.append(self.negate(self.jump_condition(probe, j)))
            start = j + 2 if self.f.ins[j + 1][1] == "nop" else j + 1
        if len(ands) > 1:
            condition = E("&&", *ands)
        text = self.condition_text(condition)
        if goal > end and self.f.ins[end][1] in ("b", "j") and self.same(self.target(end), goal):
            goal = end          # gcc sends a jump to a jump where that one goes
        if goal > end:
            if not (self.same(goal, end) or goal == ctx.get("brk")):
                if self.after(goal) == self.f.end or goal == self.f.end:
                    goal = end
                else:
                    raise Give("branch out of the block")
            else:
                goal = end
        # does the body end by jumping over an else?
        last = goal - 1
        while last > start and self.f.ins[last][1] == "nop":
            last -= 1
        other = None
        # a test inside the body that also leads past it means the jump that
        # ends the body is the inner block's own, and there is no else
        inner = any(self.is_branch(k) and self.f.ins[k][1] not in ("b", "j", "jr") and self.target(k) == goal
                    for k in range(start, goal))
        if last >= start and self.f.ins[last][1] in ("b", "j") and goal < end and not inner:
            over = self.target(last)
            returning = (over == self.f.end or self.after(over) == self.f.end) and "noelse" in self.style
            if goal < over <= end and over != ctx.get("brk") and over != ctx.get("cont") and not returning \
                    or (self.same(over, end) and ctx.get("tail") and not returning):
                other = min(over, end)
        tail = ctx.get("tail") and (other or goal) >= end
        if other is None:
            body = self.block(start, goal, dict(ctx, tail=tail and goal >= end))
            out.append(f"if ({text}) {{")
            out.extend(body)
            out.append("}")
            return goal
        body = self.block(start, last, dict(ctx, tail=tail))
        rest = self.block(goal, other, dict(ctx, tail=tail))
        out.append(f"if ({text}) {{")
        out.extend(body)
        if rest and rest[0].startswith("if (") and whole(rest):
            out.append("} else " + rest[0])
            out.extend(rest[1:])
        else:
            out.append("} else {")
            out.extend(rest)
            out.append("}")
        return other

    def find_loops(self):
        """{top: (index of the last branch back to it)}"""
        self.label_at = set(self.f.labels.values())
        self.loops = {}
        for i in range(self.f.start, self.f.end):
            op = self.f.ins[i][1]
            if self.is_branch(i) and op != "jr" and op != "jal":
                goal = self.target(i)
                if goal <= i:
                    self.loops[goal] = max(i, self.loops.get(goal, 0))

    def loop(self, top, out, ctx, state):
        back = self.loops[top]
        self.flush(state, out)
        state.reg.clear()
        _, op, _ = self.f.ins[back]
        end = back + 2 if self.f.ins[back + 1][1] == "nop" else back + 1
        opened = dict(ctx, open=ctx.get("open", ()) + (top,), tail=False)
        if op in ("b", "j"):
            found = self.condition_only(top, back, State())
            if found:
                j, probe = found
                goal = self.target(j)
                nxt = j + 2 if self.f.ins[j + 1][1] == "nop" else j + 1
                if self.f.ins[nxt][1] in ("b", "j") and self.same(goal, nxt + 2) and self.same(self.target(nxt), end):
                    condition, start = self.jump_condition(probe, j), goal
                elif self.same(goal, end):
                    condition, start = self.negate(self.jump_condition(probe, j)), nxt
                else:
                    condition = None
                if condition is not None:
                    text = self.condition_text(condition)
                    body = self.block(start, back, dict(opened, brk=end, cont=top))
                    out.extend(self.counted(text, body))
                    out.append("}")
                    return end
            body = self.block(top, back, dict(opened, brk=end, cont=top))
            out.append("for (;;) {")
            out.extend(body)
            out.append("}")
            return end
        # do { } while (): the test is the last thing before the branch back
        inner = State()
        body = []
        i = top
        sub = dict(opened, brk=end, cont=None)
        # statements up to the branch, then its condition
        body = self.until(top, back, sub, inner)
        condition = self.jump_condition(inner, back)
        text = self.condition_text(condition)
        out.append("do {")
        out.extend(body)
        out.append(f"}} while ({text});")
        return end

    def counted(self, condition, body):
        """A while loop's opening line and body; a for loop where the body ends
        in a label jumped to and then only steps, which is what `continue`
        does (a goto there costs a nop more)."""
        at = next((n for n in range(len(body) - 1, -1, -1) if re.fullmatch(r"L\d+:;", body[n])), None)
        if at is not None:
            label, steps = body[at][:-2], body[at + 1:]
            if steps and all(re.fullmatch(r"(?!if |goto )[^{}]*(=|\+\+|--)[^{}]*;", s) for s in steps) \
                    and any(f"goto {label};" in s for s in body[:at]):
                header = ", ".join(s[:-1] for s in steps)
                return [f"for (; {condition}; {header}) {{",
                        *(s.replace(f"goto {label};", "continue;") for s in body[:at])]
        return [f"while ({condition}) {{", *body]

    def until(self, i, stop, ctx, state):
        """block(), but leaving the last condition's registers in `state`."""
        out = []
        while i < stop:
            if i in self.loops and i not in ctx.get("open", ()):
                i = self.loop(i, out, ctx, state)
                continue
            _, op, _ = self.f.ins[i]
            if op in ("jal", "jalr"):
                self.call(state, out, i)
                i += 2 if self.f.ins[i + 1][1] == "nop" else 1
                continue
            if not self.is_branch(i):
                self.step(state, out, i)
                i += 1
                continue
            if op in ("b", "j"):
                self.leave(state, out, ctx, self.target(i), False)
                i += 2 if self.f.ins[i + 1][1] == "nop" else 1
                state.reg.clear()
                continue
            i = self.branch(i, stop, out, ctx, state)
            state.reg.clear()
            state.fresh.clear()
        return out

    def ternary(self, i, end, state):
        """c ? a : b, a branch inside a statement: both arms only compute into
        one register. Returns where they join, else None."""
        ins = self.f.ins
        goal = self.target(i)
        start = i + 2 if ins[i + 1][1] == "nop" else i + 1
        if goal == start + 1 and goal <= end and ins[start][1] == "addiu" and ins[start][2][0] == ins[start][2][1] \
                and (old := state.reg.get(ins[start][2][0])) is not None and old.kind != "call":
            # v + (c ? k : 0)
            condition = self.negate(self.jump_condition(state, i))
            k = K(int(ins[start][2][2], 0))
            value = E("?:", condition, k, K(0), t="s32", seq=condition.seq)
            state.write(ins[start][2][0], E("bin", "+", old, value, t=old.t, seq=old.seq))
            return goal
        if goal == start + 1 and goal <= end and ins[start][1] == "neg.s" and ins[start][2][0] == ins[start][2][1] \
                and (old := state.reg.get(ins[start][2][0])) is not None and old.kind != "call":
            # c ? v : -v, with v worked out before the test
            condition = self.jump_condition(state, i)
            value = E("?:", condition, old, E("un", "-", old, t="f32", seq=old.seq), t="f32", seq=condition.seq)
            state.write(ins[start][2][0], value)
            return goal
        if goal == start + 1 and goal <= end and ins[start][1] == "daddu" and ins[start][2][1:] == ["$zero", "$zero"] \
                and (old := state.reg.get(ins[start][2][0])) is not None and old.kind == "k":
            # c ? k : 0, with k loaded before the test
            condition = self.jump_condition(state, i)
            state.write(ins[start][2][0], E("?:", condition, old, K(0), t="s32", seq=condition.seq))
            return goal
        if not start < goal < end:
            return None
        jump_at = goal - 1
        while jump_at > start and ins[jump_at][1] == "nop":
            jump_at -= 1
        if ins[jump_at][1] not in ("b", "j"):
            return None
        join = self.target(jump_at)
        if not goal < join <= end:
            return None
        for k in [*range(start, jump_at), *range(goal, join)]:
            op = ins[k][1]
            if op in STORES or op in ("sdl", "swl", "jr") \
                    or op == "break" and ins[k - 1][1] not in ("beql", "bnel"):
                return None
        arms, written = [], []
        for a, b in ((start, jump_at), (goal, join)):
            probe = state.copy()
            probe.calls = []    # the pending ones are not the arm's to write out
            before = probe.count
            said = []
            k = a
            while k < b:
                if ins[k][1] in ("jal", "jalr"):
                    self.call(probe, said, k)
                    k += 2 if ins[k + 1][1] == "nop" else 1
                    continue
                if not self.is_branch(k):
                    self.step(probe, said, k)
                    k += 1
                    continue
                if ins[k][1] in ("b", "j") or not (k := self.ternary(k, b, probe)):
                    return None         # not a ternary inside this one
            if said:
                return None             # statements: an if, not a ?:
            arms.append(probe)
            written.append({r for r, n in probe.fresh.items() if n > before})
        common = written[0] & written[1]
        if len(common) != 1:
            return None
        register = common.pop()
        condition = self.negate(self.jump_condition(state, i))
        x, y = arms[0].reg[register], arms[1].reg[register]
        t = "f32" if register.startswith("$f") else "s32"
        value = E("?:", condition, x, y, t=t, seq=condition.seq)
        if found := "noconv" not in self.style and (self.conversion(x, y) or self.conversion(y, x)) or self.hoist(condition, x, y):
            value = found
        if register.startswith("$v") and x.kind == y.kind == "cmp" and x.a[0] == y.a[0] == "<" \
                and x.a[1] is y.a[1] and x.a[2].kind == y.a[2].kind == "k":
            # v < (c ? a : b): v waits in a saved register while c is tested
            limit = E("?:", condition, x.a[2], y.a[2], t="s32", seq=condition.seq)
            value = E("cmp", "<", x.a[1], limit, t=x.t, seq=x.seq)
        state.write(register, value)
        return join

    def conversion(self, x, y):
        """(f32) of a u32 and (u32) of a float are two branches in the object
        code: the arms x and y put back into the cast they came from."""
        def int_to_float(e):
            return e.a[1] if e.kind == "cast" and e.a[0] == "f32" else None

        def plain(e):
            """e without the bit casts around it."""
            while e.kind == "bits":
                e = e.a[0]
            return e

        x, y = plain(x), plain(y)
        value = int_to_float(x)
        if value is not None and y.kind == "bin" and y.a[0] == "*" and y.a[2].kind == "fk" and y.a[2].a[0] == 2.0:
            halves = int_to_float(y.a[1])
            if halves is not None and halves.kind == "bin" and halves.a[0] == "|" \
                    and halves.a[2].kind == "bin" and halves.a[2].a[0] == ">>":
                return E("cast", "f32", E("cast", "u32", value, t="u32", seq=value.seq), t="f32", seq=value.seq)
        if x.kind == "cast" and x.a[0] == "s32" and y.kind == "bin" and y.a[0] == "|" and y.a[2].kind == "k" \
                and y.a[2].a[0] == 0x80000000:
            return E("cast", "u32", x.a[1], t="u32", seq=x.seq)
        return None

    def hoist(self, condition, x, y):
        """`(v - (c ? 1 : 21)) * 5` is compiled as `c ? (v - 1) * 5 :
        (v - 21) * 5`, with v kept in a saved register."""
        def walk(x, y):
            if x.kind != "bin" or y.kind != "bin" or x.a[0] != y.a[0]:
                return None
            op, a, k = x.a
            _, b, m = y.a
            if a is b and a.kind in ("bin", "cast", "un"):     # worked out once, before the test
                return E("bin", op, a, E("?:", condition, k, m, t=x.t, seq=condition.seq), t=x.t, seq=x.seq), a
            if k.kind != "k" or m.kind != "k":
                return None
            if k.a[0] == m.a[0]:
                found = walk(a, b)
                return found and (E("bin", op, found[0], k, t=x.t, seq=x.seq), found[1])
            if op != "-" or a is not b:
                return None
            return (E("bin", "-", a, E("?:", condition, k, m, t="s32", seq=condition.seq), t=x.t, seq=x.seq), a)
        for a, b, flip in ((x, y, False), (y, x, True)):
            # v and v + k: `v + (c ? 0 : k)`
            if b.kind == "bin" and b.a[0] in ("+", "-") and b.a[1] is a and b.a[2].kind == "k" and a.kind == "bin":
                arms = (b.a[2], K(0)) if flip else (K(0), b.a[2])
                return E("bin", b.a[0], a, E("?:", condition, *arms, t="s32", seq=condition.seq), t=b.t, seq=a.seq)
        found = walk(x, y)
        if found:
            return found[0]

        # a factor worked out before the test: the arms differ in one leaf of
        # trees built on the same value
        shared = []

        def common(x, y):
            if x is y:
                shared.append(x.kind in ("bin", "cast", "un"))
                return x
            if x.kind == y.kind and x.kind in ("cast", "un") and x.a[0] == y.a[0]:
                inner = common(x.a[1], y.a[1])
                return inner and E(x.kind, x.a[0], inner, t=x.t, seq=x.seq)
            if x.kind == y.kind == "bin" and x.a[0] == y.a[0]:
                op, a, k = x.a
                _, b, m = y.a
                if op in ("*", "+") and self.text(a) != self.text(b) and self.text(k) != self.text(m) \
                        and (self.text(a) == self.text(m) or self.text(k) == self.text(b)):
                    b, m = m, b         # the arm was folded with its operands swapped
                if a is b or self.text(a) == self.text(b):
                    left, right = common(a, b) if a is b else a, common(k, m)
                    return right and E("bin", op, left, right, t=x.t, seq=x.seq)
                if self.text(k) == self.text(m):
                    left = common(a, b)
                    return left and E("bin", op, left, k, t=x.t, seq=x.seq)
            if "factor" not in self.style or x.kind == "call" or y.kind == "call":
                return None
            return E("?:", condition, x, y, t=x.t, seq=condition.seq)

        value = common(x, y) if "factor" in self.style else None
        return value if value is not None and any(shared) else None

    def compare_chain(self, i, state, follow=True):
        """A switch on few or scattered values: tests of one register, which
        stays loaded, then a jump to the default. ({label: values}, value
        expression, default, where the tests end) or None."""
        def test(p):
            _, op, ops = ins[p]
            return ("beq", [ops[0], "$zero", ops[1]]) if op == "beqz" else (op, ops)

        def tests(p):
            """Whether the code at p goes on comparing."""
            while ins[p][1] == "nop":
                p += 1
            op, ops = test(p)
            if op in ("addiu", "ori", "daddiu", "lui"):
                return op == "lui" and not ops[1].startswith("%") and ins[p + 1][1] in ("ori", "beq", "slt", "sltu") \
                    or op != "lui" and ops[1] == "$zero"
            return op in ("b", "j") or op in ("beq", "bltz", "bgez", "blez", "bgtz") and ops[0] == register \
                or op in ("slt", "slti", "sltu", "sltiu") and ops[1] == register

        ins = self.f.ins
        start = i
        # a tree that begins with a limit: `slti t, value, N; beqz t, ...`
        limit = ins[i - 1][1] == "slti" and ins[i][1] in ("beqz", "beq") and ins[i][2][0] == ins[i - 1][2][0]
        if limit:
            start, register = i - 1, ins[i - 1][2][1]
        elif test(i)[0] != "beq" and ins[i][1] not in ("bltz", "bgez", "blez", "bgtz"):
            return None
        else:
            register = ins[i][2][0]
        value = state.reg.get(register)
        if value is None or (limit or ins[i][1] != "beq" and ins[i][1] != "beqz") and value.kind not in ("load", "var"):
            return None
        cases, default, finished = {}, None, i
        # each path of the tree knows what the value can still be: [low, high)
        paths = [(start, None, None)]
        ranges, ends, jumps = [], [], []
        constants = {r: e.a[0] for r, e in state.reg.items() if e.kind == "k"}
        while paths:
            p, low, high = paths.pop(0)
            while True:
                if p >= self.f.end:
                    return None
                op, ops = test(p)
                if op == "nop":
                    p += 1
                elif op in ("addiu", "ori", "daddiu") and ops[1] == "$zero" and ops[0] != register:
                    constants[ops[0]] = int(ops[2], 0) & 0xFFFFFFFF
                    p += 1
                elif op == "lui" and not ops[1].startswith("%") and ops[0] != register:
                    constants[ops[0]] = int(ops[1], 0) << 16
                    p += 1
                elif op == "beq" and ops[0] == register and (ops[1] == "$zero" or ops[1] in constants):
                    cases.setdefault(self.target(p), []).append(signed(constants[ops[1]]) if ops[1] != "$zero" else 0)
                    p += 2
                elif op in ("slt", "slti", "sltu", "sltiu") and ops[1] == register and p + 1 < self.f.end \
                        and ins[p + 1][1] in ("beqz", "bnez") or op in ("bltz", "bgez", "blez", "bgtz") \
                        and ops[0] == register:
                    # the values on the branch taken, and on the one falling through
                    less = None
                    if op == "slti":
                        less = int(ops[2], 0)
                        p += 1
                        below = ins[p][1] == "bnez"
                    elif op.startswith("s"):
                        p += 1
                        below = None
                    else:
                        less, below = {"bltz": (0, True), "bgez": (0, False),
                                       "blez": (1, True), "bgtz": (1, False)}[op]
                    goal = self.target(p)
                    under = (low, less if high is None or less is not None and less < high else high)
                    over = (less if low is None or less is not None and less > low else low, high)
                    taken, fall = (under, over) if below else (over, under)
                    if less is None or below is None:
                        taken = fall = (None, None)
                    if tests(goal) and not (ins[goal][1] == "b" and (not follow or None not in taken)):
                        paths.append((goal, *taken))
                    else:
                        ranges.append((goal, *taken))
                    low, high = fall
                    p += 2
                elif op in ("b", "j"):
                    ends.append((self.target(p), low, high))
                    jumps.append(p)
                    finished = max(finished, p + 2)
                    break
                else:
                    return None
        # the default is where the values without limits go
        open_ends = {goal for goal, low, high in ends + ranges if low is None or high is None}
        if len(open_ends) == 2:
            # a default that only breaks: reached by a jump, or walked through
            for body in list(open_ends):
                if ins[body][1] == "b" and self.target(body) in open_ends:
                    other = self.target(body)
                    ends = [(body if goal == other else goal, low, high) for goal, low, high in ends]
                    ranges = [(body if goal == other else goal, low, high) for goal, low, high in ranges]
                    open_ends = {body}
                    finished = max([p + 2 for p in jumps if p != body], default=i)
                    break
        if len(open_ends) > 1:
            return None
        default = open_ends.pop() if open_ends else ends[0][0] if ends else None
        listed = {n for values in cases.values() for n in values}
        for goal, low, high in ends + ranges:
            if goal != default:
                if low is None or high is None or high - low > 8:
                    return None
                values = [n for n in range(low, high) if n not in listed]
                if values:
                    cases.setdefault(goal, []).extend(values)
                    listed.update(values)
        if default is None or not cases or limit and sum(map(len, cases.values())) < 3:
            return None
        if value.kind in ("cmp", "not", "&&", "||", "dpcmp") \
                or "nochain" in self.style and [len(v) for v in cases.values()] == [1]:
            return None
        if follow and min(cases) < finished:     # the default is a jump of its own, not more tests
            return self.compare_chain(i, state, False)
        state.fresh.pop(register, None)
        return cases, value, default, finished

    def one_range(self, i, goal, nxt, state):
        """A switch whose only cases are one range: `slti N, beqz default;
        slti M, bnez default; b body` on one loaded value."""
        ins = self.f.ins
        at = [k for k in range(nxt, self.f.end) if ins[k][1] != "nop"][:3]
        if len(at) < 3 or ins[i][1] not in ("beq", "beqz") or ins[i - 1][1] != "slti" \
                or [ins[at[0]][1], ins[at[1]][1], ins[at[2]][1]] not in (["slti", "bnez", "b"], ["slti", "bne", "b"]):
            return None
        register, high = ins[i - 1][2][1], int(ins[i - 1][2][2], 0)
        value, low = state.reg.get(register), int(ins[at[0]][2][2], 0)
        body = self.target(at[2])
        if ins[at[0]][2][1] != register or value is None or value.kind not in ("load", "var") \
                or self.target(at[1]) != goal or body != at[2] + 2 or not low < high <= low + 8:
            return None
        state.fresh.pop(register, None)
        return {body: list(range(low, high))}, value, goal, body

    def cases(self, found, end, out, ctx):
        cases, value, default, first = found
        starts = sorted(cases)
        if starts[0] < first or any(s > end for s in starts) and ctx.get("brk") is None:
            if starts[0] < first:
                raise Give("switch shape")
        # (the cases' own breaks all come before a default that comes last)
        exits = {}
        for k in range(first, default if default > starts[-1] else end):
            if self.f.ins[k][1] in ("b", "j") and self.target(k) > k and self.target(k) >= starts[-1]:
                exits[self.target(k)] = exits.get(self.target(k), 0) + 1
        finish = max(exits, key=exits.get) if exits else default
        if finish < default and default <= end:
            finish = default
        # no default: the tests' last jump goes to where the switch ends, which
        # may itself be only the enclosing switch's `break`
        if default > starts[-1] and default < end and self.f.ins[default][1] in ("b", "j") and default > first \
                and self.f.ins[default - 2][1] in ("b", "j") and "nodefault" not in self.style:
            finish = default
        finish = min(finish, end)
        if default < finish and default not in starts:
            starts = sorted(starts + [default])
        bounds = [s for s in starts if s < finish] + [finish]
        if not bounds[:-1]:
            raise Give("switch without cases")
        written = []
        for a, b in zip(bounds, bounds[1:]):
            body = self.block(a, b, dict(ctx, brk=finish, tail=False))
            written.append((cases.get(a, []), a == default, body))
        out.append(f"switch ({self.text(value)}) {{")
        for values, is_default, body in written:
            out.extend(f"case {number(v)}:" for v in values)
            if is_default:
                out.append("default:")
            out.extend(body or ["break;"])
        out.append("}")
        return finish

    def switch(self, i, end, out, ctx, state):
        """A jump through a table."""
        value = self.get(state, self.f.ins[i][2][0])
        if value.kind != "load":
            raise Give("jr")
        base, _ = value.a
        if base.kind != "bin":
            raise Give("jr")
        table = next((e for e in base.a[1:] if e.kind == "sym" and e.a[0] in self.f.tables), None)
        if not table or self.pending_switch is None:
            raise Give("no table")
        index, count, default, low = self.pending_switch
        entries = [self.f.index(x) for x in self.f.tables[table.a[0]][:count]]
        starts = sorted(set(entries))
        # where the cases go when they are done
        exits = {}
        for k in range(starts[0], default if default > starts[-1] else end):
            if self.f.ins[k][1] in ("b", "j") and self.target(k) > k and self.target(k) >= starts[-1]:
                exits[self.target(k)] = exits.get(self.target(k), 0) + 1
        finish = max(exits, key=exits.get) if exits else default
        if default != finish and not self.same(default, finish):
            if default not in entries:
                starts = sorted(set(starts) | {default})
        finish = min(finish, end)
        cases = []
        bounds = [s for s in starts if s < finish] + [finish]
        for a, b in zip(bounds, bounds[1:]):
            values = [n + low for n, e in enumerate(entries) if e == a]
            body = self.block(a, b, dict(ctx, brk=finish, tail=False))
            cases.append((values, a == default, body))
        head = f"switch ({self.text(index)}) {{"
        self.flush(state, out)          # a call made before the switch
        out.append(head)
        for values, is_default, body in cases:
            out.extend(f"case {number(v)}:" for v in values)
            if is_default:
                out.append("default:")
            out.extend(body or ["break;"])
        out.append("}")
        return finish

    pending_switch = None

    def switch_head(self):
        """The bounds test in front of each jr: it is part of the switch, not an
        if. Returns {index of the test's first instruction: ...}"""
        heads = {}
        ins = self.f.ins
        for i in range(self.f.start, self.f.end):
            if ins[i][1] == "jr" and ins[i][2] != ["$ra"]:
                for j in range(i - 1, max(i - 12, self.f.start) - 1, -1):
                    if ins[j][1] == "beqz" and ins[j - 1][1] == "sltiu":
                        heads[j - 1] = i
                        break
                else:
                    raise Give("switch without a bounds test")
        return heads

    # --- the whole function ---------------------------------------------------------

    def run(self):
        self.find_loops()
        heads = self.switch_head()
        original_step = self.step

        def step(state, out, i):
            if i in heads:
                _, _, ops = self.f.ins[i]
                x = self.get(state, ops[1])
                low = 0
                if x.kind == "bin" and x.a[0] in ("-", "+") and x.a[2].kind == "k":
                    low = x.a[2].a[0] if x.a[0] == "-" else -x.a[2].a[0]
                    x = x.a[1]
                self.pending_switch = (x, int(ops[2], 0), self.target(i + 1), low)
                state.reg[ops[0]] = K(1)
                return
            if i - 1 in heads:
                return
            original_step(state, out, i)

        self.step = step
        is_branch = self.is_branch
        self.is_branch = lambda i: is_branch(i) and i - 1 not in heads
        body = self.block(self.f.start, self.f.end, {"tail": True, "brk": None, "cont": None})
        # labels at places no statement starts at
        written = {line.split(":")[0] for line in body if re.match(r"L\d+:", line)}
        for where in self.gotos:
            if f"L{where}" not in written and (where == self.f.end or self.after(where) == self.f.end):
                body.append(f"L{where}:;")
            elif f"L{where}" not in written:
                # no statement starts there: a jump to the very next instruction
                body = [line.replace(f"goto L{where};", f"goto L{where}; L{where}:;") for line in body]
        return self.render(body)

    def render(self, body):
        body = fall_through(body)
        params = []
        for n, (_, offset, t) in enumerate(self.f.params):
            params.append(f"{self.slots.get(offset, t) if t != 's32' else self.slots.get(offset, t)} a{n}")
        returns = self.returns or "void"
        # locals, in the order of their places
        offsets = sorted((set(self.slots) | self.addressed) - set(self.param_at))
        first = max([o + SIZE[t] for _, o, t in self.f.params] or [0])
        offsets = [o for o in offsets if first <= o < self.f.vars_size]
        body, arrays = self.local_arrays(body)
        if "bytes" not in self.style:
            body = [re.sub(r"^(\s*)(\(.*->e\[.*\]\.a) = \(\(\2\) ([+-]) 1\);$", r"\1\2\3\3;", self.typed_elements(line))
                    for line in body]
        if "label" not in self.style:
            body = labels_before_break(body)
        if "keepdefault" not in self.style:
            body = shared_tail(body)
        if any(o >= self.f.vars_size or o < 0 for o in (set(self.slots) | self.addressed)):
            raise Give("outside the frame")
        declarations, at, names, self.merged = [], first, {}, {}
        offsets, body = self.vectors(offsets, body, declarations, names)
        offsets, body = self.unions(offsets, body, declarations, names)
        for n, offset in enumerate(offsets):
            following = offsets[n + 1] if n + 1 < len(offsets) else self.f.vars_size
            if offset in arrays:
                t = arrays[offset]
                self.padding(declarations, at, offset)
                declarations.append(f"{t} v{offset:X}[{(following - offset) // SIZE[t]}];")
                names[offset] = f"v{offset:X}"
                at = following
                continue
            if offset in names:             # a vector or union, declared in its place
                self.padding(declarations, at, offset)
                declarations.append(self.merged[offset])
                at = offset + (16 if offset in self.whole else SIZE[self.slots[offset]])
                continue
            t = self.slots.get(offset)
            if offset in self.addressed:
                size = following - offset
                if t is None or size > SIZE[t] and "scalars" not in self.style:
                    self.padding(declarations, at, offset)
                    if t is None:
                        declarations.append(f"u8 v{offset:X}[{hex(size)}];")
                        names[offset] = f"v{offset:X}"
                        at = offset + size
                        continue
                    declarations.append(f"{t} v{offset:X}[{size // SIZE[t]}];")
                    names[offset] = f"v{offset:X}"
                    at = offset + size
                    body = [re.sub(rf"(?<![\w.]){'v%X' % offset}\b(?!\[)", f"v{offset:X}[0]", line) for line in body]
                    continue
            self.padding(declarations, at, offset)
            declarations.append(f"{t} v{offset:X};")
            names[offset] = f"&v{offset:X}"
            at = offset + SIZE[t]
        if self.f.vars_size - at >= 16:
            self.padding(declarations, at, self.f.vars_size)
        for offset in self.addressed:
            if offset in self.param_at:
                names[offset] = f"&{self.param_at[offset]}"
            if offset not in names:
                raise Give("address outside")
        body = [re.sub(r"ADDR(\d+)_", lambda m: f"((u8 *){names[int(m.group(1))]})", line) for line in body]
        externs = []
        for name in sorted(self.externs):
            if self.externs[name]:
                externs.append(self.externs[name])
            else:
                r, signature = self.signatures.get(name, ("s32", ""))
                externs.append(f"extern {r} {name}({signature});")
        lines = ['#include "common.h"', ""]
        if any("M(" in line for line in body):
            lines += ["#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)", ""]
        for size in sorted(self.blocks):
            # a last word moved unaligned (swl) says the struct has no alignment
            member = f"u8 b[{size}]" if size in self.unaligned else f"s32 w[{size // 4}]"
            lines += [f"typedef struct {{ {member}; }} Block{size};", ""]
        if externs:
            lines += externs + [""]
        lines.append(f"{returns} {self.f.name}({', '.join(params) or 'void'}) {{")
        inner = declarations + body
        depth = 1
        for line in inner:
            if line.startswith("}"):
                depth -= 1
            label = line.startswith(("case ", "default:"))
            lines.append("    " * (depth - label) + line)
            if line.endswith("{"):
                depth += 1
        lines.append("}")
        return "\n".join(lines) + "\n"

    def typed_elements(self, line):
        """An access to the first word of an array element, as a member of it:
        the address of the element is then worked out in the compiler's order
        for a structure."""
        def write(m):
            t, pad, size, base, index = m[1], m[2] or "", int(m[3], 0), m[4], m[5]
            if size < SIZE[t] or base.count("(") != base.count(")") or index.count("[") != index.count("]"):
                return m[0]
            rest = f" u8 p[{number(size - SIZE[t])}];" if size > SIZE[t] else ""
            return f"((struct {{ {pad}struct {{ {t} a;{rest} }} e[1]; }} *){base})->e[{index}].a"

        return re.sub(r"\*\((\w+) \*\)\(\(u8 \*\)&\(\(struct \{ (u8 pad\[\w+\]; )?struct \{ u8 b\[(\w+)\]; \} e\[1\]; \} \*\)"
                      r"([^;]*?)\)->e\[([^;]*?)\]\)", write, line)

    def local_arrays(self, body):
        """Put the element accesses into the text: v[i] where every use of the
        block agrees on the element, else through casts."""
        mark = re.compile("\x01(\\d+)\x02(\\w+)\x02([^\x01\x03]*)\x03")
        types = {}
        for line in body:
            for offset, t in re.findall("\x01(\\d+)\x02(\\w+)\x02", line):
                types.setdefault(int(offset), set()).add(t)
        arrays = {}
        for offset, found in types.items():
            if len(found) == 1:
                arrays[offset] = next(iter(found))
            elif found == {"s32", "f32"}:
                arrays[offset] = "f32"

        def write(m):
            offset, t, index = int(m[1]), m[2], m[3]
            if offset not in arrays:
                return f"*({t} *)((u8 *)ADDR{offset}_ + ({index}) * {SIZE[t]})"
            if arrays[offset] != t:
                return f"*({t} *)&v{offset:X}[{index}]"
            return f"v{offset:X}[{index}]"

        out = []
        for line in body:
            while mark.search(line):
                line = mark.sub(write, line)
            # a float cleared through the integer registers is `= 0` to a float too
            out.append(re.sub(r"^\*\(s32 \*\)&(v[0-9A-F]+\[.*\]) = 0;$", r"\1 = 0;", line))
        return out, arrays

    def vectors(self, offsets, body, declarations, names):
        """A block whose address is taken and whose other words are used by
        themselves: a vector of four."""
        covered, self.whole = set(), set()
        for offset in offsets:
            if offset in covered or offset not in self.addressed or offset % 16 or "novector" in self.style \
                    or offset + 16 > self.f.vars_size:
                continue
            inside = [o for o in offsets if offset < o < offset + 16]
            types = [self.slots.get(o) for o in [offset, *inside]]
            if not inside or any(o in self.addressed for o in inside) or any(o % 4 for o in inside) \
                    or any(t not in (None, "s32", "u32", "f32") for t in types):
                continue
            t = "f32" if "f32" in types else "s32"
            name = f"v{offset:X}"
            self.merged[offset] = f"{t} {name}[4];"
            for o in [offset, *inside]:
                element = f"{name}[{(o - offset) // 4}]"
                if t == "f32" and self.slots.get(o) not in (None, "f32"):
                    element = f"*({self.slots[o]} *)&{element}"
                body = [re.sub(rf"(?<![\w.])v{o:X}\b", element, line) for line in body]
                covered.add(o)
            covered.discard(offset)
            names[offset] = name
            self.whole.add(offset)
        return [o for o in offsets if o not in covered], body

    def unions(self, offsets, body, declarations, names):
        """A word whose bytes or halves are also used by themselves: a union,
        or the compiler would give the parts places of their own."""
        covered = set()
        for n, offset in enumerate(offsets):
            t = self.slots.get(offset)
            if offset in covered or offset in self.whole or t not in ("s32", "u32", "f32"):
                continue
            inside = [o for o in offsets[n + 1:] if o < offset + 4]
            if not inside or any(SIZE[self.slots.get(o, "s32")] > 2 or o in self.addressed for o in inside):
                continue
            name = f"v{offset:X}"
            self.merged[offset] = (f"union {{ {t} w; u8 b[4]; s8 sb[4]; u16 h[2]; s16 sh[2]; }} {name};")
            body = [re.sub(rf"(?<![\w.]){name}\b", f"{name}.w", line) for line in body]
            for o in inside:
                t2, k = self.slots[o], o - offset
                member = {"u8": f"b[{k}]", "s8": f"sb[{k}]", "u16": f"h[{k // 2}]", "s16": f"sh[{k // 2}]"}[t2]
                body = [re.sub(rf"(?<![\w.])v{o:X}\b", f"{name}.{member}", line) for line in body]
                covered.add(o)
            names[offset] = f"&{name}.w"
        return [o for o in offsets if o not in covered], body

    def padding(self, declarations, at, offset):
        k = 0
        while at < offset:
            if at % 4 == 0 and offset - at >= 4:
                declarations.append(f"s32 pad{at:X};")
                at += 4
            else:
                declarations.append(f"u8 pad{at:X};")
                at += 1


def fall_through(body):
    """A case that ends by jumping to the next one is one that runs into it."""
    n = 0
    while n + 2 < len(body):
        jump = re.fullmatch(r"goto (L\d+);", body[n])
        if jump and re.match(r"(case .*|default):", body[n + 1]) and body[n + 2] == f"{jump[1]}:;":
            del body[n + 2], body[n]
            if not any(f"goto {jump[1]};" in line for line in body):
                continue
            body.insert(n + 1, f"{jump[1]}:;")
        n += 1
    return body


def split(base, offset):
    """(base, offset) with a constant added to the base moved into the offset."""
    if base.kind == "bin" and base.a[0] == "+" and base.a[2].kind == "k" and base.a[2].a[0] >= 0:
        return base.a[1], base.a[2].a[0] + offset
    return base, offset


CALLS = re.compile(r"\bfunc_\w+\(|\(\*\*\)")


def balanced(s):
    depth = 0
    for i, c in enumerate(s):
        depth += c == "("
        depth -= c == ")"
        if depth < 0 or depth == 0 and c == ")" and i != len(s) - 1 and s.startswith("("):
            return False
    return depth == 0


def whole(lines):
    """Whether the lines are one if statement."""
    depth = 0
    for i, line in enumerate(lines):
        if line.startswith("}"):
            depth -= 1
        if line.endswith("{"):
            depth += 1
        if depth == 0 and i != len(lines) - 1:
            return False
    return depth == 0


# the readings that differ only in the object code, so that only compiling tells
def earliest(e):
    """The order of the first load that went into e, 0 for none."""
    found, todo = 0, [e]
    while todo:
        e = todo.pop()
        if e.kind in ("load", "var") and e.seq:
            found = min(found or e.seq, e.seq)
        todo += [a for a in e.a if isinstance(a, E)]
    return found


def labels_before_break(body):
    """`goto L; ... L:; break;` is `break;`: a user label costs a nop."""
    text = [line.strip() for line in body]
    for n, line in enumerate(text[:-1]):
        label = re.fullmatch(r"(L[0-9A-F]+):;", line)
        if not label or text[n + 1] != "break;":
            continue
        jump = f"goto {label[1]};"
        body = [b.replace(jump, "break;") for b in body]
        body[n] = None
    return [line for line in body if line is not None]


def shared_tail(body):
    """A last `default:` that other cases `goto` is the code after the switch:
    they `break` to it, and what ended in `break` returns."""
    text = [line.strip() for line in body]
    if "default:" not in text or len(text) < 3 or text[-1] != "}":
        return body
    at = len(text) - 1 - text[::-1].index("default:")
    label = re.fullmatch(r"(L[0-9A-F]+):;", text[at + 1]) if at + 1 < len(text) else None
    if not label:
        return body
    jump = f"goto {label[1]};"
    # the constructs open around each line
    opened, inside = [], []
    for line in text:
        if line.startswith("}"):
            if not opened:
                return body
            opened.pop()
        inside.append(list(opened))
        if line.endswith("{"):
            opened.append((len(inside) - 1, re.match(r"(?:case [^:]*: |default: )?(switch|while|for|do)\b", line)))
    if not inside[at]:
        return body
    switch = inside[at][-1][0]
    if not text[switch].startswith("switch") or inside[switch] or inside[-1]:
        return body
    out = list(body[:at])
    for n in range(switch + 1, at):
        breakable = [start for start, kind in inside[n] if kind]
        if text[n] in ("break;", jump) and breakable and breakable[-1] == switch:
            out[n] = out[n].replace("break;", "return;") if text[n] == "break;" else out[n].replace(jump, "break;")
        elif jump in text[n]:
            return body
    if any(jump in line for line in out):
        return body
    indent = len(body[switch]) - len(body[switch].lstrip())
    tail = [line[4:] if line.startswith(" " * (indent + 8)) else line for line in body[at + 2:-1]]
    if any(line.strip() == "break;" for line in tail):
        return body
    return out + [body[-1]] + tail


def post_copies(text):
    """`*d = *s; s = s + n; d = d + n;` of blocks is `*d++ = *s++` of pointers."""
    return re.sub(r"\*\(Block(\d+) \*\)(\w+) = \*\(Block\1 \*\)(\w+);\n"
                  r"(\s*)\3 = \(\3 \+ \1\);\n\s*\2 = \(\2 \+ \1\);",
                  r"*(*(Block\1 **)&\2)++ = *(*(Block\1 **)&\3)++;", text)


def remainders(text):
    """`x - x / n * n` is `x % n`."""
    return re.sub(r"\((\(.+?\)|\w+) - \(\(\1 / (\d+)\) \* \2\)\)", r"(\1 % \2)", text)


def members(text):
    """`*(Block *)(p + n)` as the member it is, on either side of a copy."""
    return re.sub(r"\*\(Block(\d+) \*\)\((\w+|\(M\([^()]*(?:\([^()]*\))?[^()]*\)\)) \+ (\d+)\)", r"M(Block\1, \2, \3)", text)


def rewritten(text, style):
    """The readings that are easier to make in the text than on the way there."""
    text = remainders(text)
    if "factor" in style:
        text = factor_conditionals(text)
    if "postcopy" in style:
        text = post_copies(text)
    if "wide" in style:         # a narrow local is loaded and stored as a word
        text = re.sub(r"(?m)^(    )(?:u16|s16|u8|s8) (v\w+;)$", r"\1s32 \2", text)
    if "nopad" in style:
        text = re.sub(r"(?m)^    u8 pad\w+;\n", "", text)
    if "short" in style:        # the shifts of a conversion to short
        text = re.sub(r"\(\(\(\(s32\)\((.+?)\)\) \* 0x10000\) >> 16\)", r"((s16)(\1))", text)
    if "chain" in style:        # b = a = value, of structures
        text = re.sub(r"(?m)^( +)(M\(Block\d+, \w+, \w+\)) = (.+);\n +(M\(Block\d+, \w+, \w+\)) = \2;$",
                      r"\1\4 = \2 = \3;", text)
    if "emptythen" in style:    # `if (a) {} else if (b)`: the empty arm jumps to the end of the chain
        text = re.sub(r"(?m)^( +)if \((.*)\) (?:break|continue);\n\1if \(", r"\1if (\2) {\n\1} else if (", text)
    if "whilenot" in style:     # a test that leaves at the top of an endless loop is its condition
        text = re.sub(r"(?m)^( +)for \(;;\) \{\n +if \((.*)\) (?:\{\n +break;\n +\}|break;)$",
                      r"\1while (!(\2)) {", text)
    if "signpick" in style:    # `y * (c ? -1 : 1)` comes out as a choice between y and -y
        text = re.sub(r"\((\(?[\w &]+\)?) \? \((M\(f32, \w+, \w+\)) \* -1\.0f\) : \2\)", r"(\2 * (\1 ? -1.0f : 1.0f))", text)
    if "floatstep" in style:   # a float stepped by one is `++` or `--`
        text = re.sub(r"(?m)^( +)(M\(f32, \w+, \w+\)) = \(\2 ([+-]) 1\.0f\);$", lambda m: f"{m[1]}{m[2]}{m[3] * 2};", text)
    if "countfirst" in style:  # `i < p->n`: the counter is loaded first
        text = re.sub(r"(?<![\w.>-])(M\(\w+, \w+, \w+\)) (>|<=) (v\w+)\b", lambda m: f"{m[3]} {'<' if m[2] == '>' else '>='} {m[1]}", text)
    if "swapcmp" in style:     # `v > x` and `x < v` load their sides in the order written
        text = re.sub(r"(?m)^( +)(while|if) \(!\(\(u32\)(.*) < (\w+)\)\) \{$", r"\1\2 (!(\4 > (u32)\3)) {", text)
    if "ptrdiff" in style:     # a shifted difference of addresses was a difference of pointers
        text = re.sub(r"\(\((\w+) - (\([^()]*\)|\w+)\) >> ([123])\)",
                      lambda m: f"(({['s16', 's32', 'long long'][int(m[3]) - 1]} *){m[1]} - ({['s16', 's32', 'long long'][int(m[3]) - 1]} *){m[2]})",
                      text)
    if "times" in style:       # a big element is a product, shifted before the base is loaded
        text = re.sub(r"\(s32\)\(\(u8 \*\)&\(\(struct \{ u8 b\[(0x[0-9a-f]+|\d+)\]; \} \*\)\((M\(s32, \w+, \w+\))\)\)\[(\w+)\]\)",
                      r"(((\3) * \1) + \2)", text)
    if "labelfirst" in style:  # a label ahead of `default:` costs no `nop`
        text = re.sub(r"(?m)^( +)default:\n( +)(L\w+):;$", r"\2\3:;\n\1default:", text)
    if "orgoto" in style:
        text = or_goto(text)
    if "postinc" in style:     # `a[n] = x; n++;` as one statement: the address of n is taken first
        text = re.sub(r"(?m)^( +)(\w+)\[(\w+)\] = (.*);\n +\3 = \(\3 \+ 1\);$", r"\1\2[\3++] = \4;", text)
    if "breakfirst" in style:
        text = break_first(text)
    if "blockindex" in style:   # a structure copied from an element: its address is worked out first
        text = re.sub(r"(?m)(= )M\(Block(\d+), (\w+), (\w+)\);$",
                      lambda m: f"{m[1]}((Block{m[2]} *){m[3]})[{int(m[4], 0) // int(m[2])}];"
                      if int(m[4], 0) % int(m[2]) == 0 else m[0], text)
    if "register" in style:     # a table pointer held in a register across a call in the index
        text = registered(text)
    if "braced" in style:       # an angle from a macro: evaluated before the load of what it is added to
        text = re.sub(r"\(\((\w+) \+ (0x[0-9a-f]+)\) \+ \((M\((?:[^()]|\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\))*\))\)\)",
                      r"(\3 + ({ \1 + \2; }))", text)
    if "member" in style or "lmember" in style:
        if "lmember" in style:      # the right side only
            text = re.sub(r"(?m)( = )(.*Block.*)$", lambda m: m[1] + members(m[2]), text)
        else:
            text = members(text)
    if "increment" in style:
        # a signed member counted up is loaded unsigned
        text = re.sub(r"(?m)^( +)M\(s(8|16), (.+?)\) = \(\(M\(u\2, \3\)\) ([+-]) 1\);$", r"\1M(s\2, \3)\4\4;", text)
        text = re.sub(r"(?m)^( +)(\*\(\w+ \*\).+?|M\(.+?\)) = \(\(\2\) ([+-]) 1\);$", r"\1(\2)\3\3;", text)
    if "uconst" in style:       # a constant with the top bit set, built unsigned
        text = re.sub(r"M\(s32, (.*\) = 0x[89a-f][0-9a-f]{7};)$", r"M(u32, \1", text, flags=re.M)
    return text


def closing(text, at):
    """Where the parenthesis opened at `at` closes, or None."""
    depth = 0
    for i in range(at, len(text)):
        depth += (text[i] == "(") - (text[i] == ")")
        if not depth:
            return i
    return None


def registered(text):
    """`((M(s32, p, o)) + (index with a call))` with the pointer loaded into a
    register first: `({ register s32 b = M(..); b; }) + ({ index; })`."""
    at = 0
    while (at := text.find("((M(s32, ", at)) >= 0:
        end = closing(text, at + 1)
        if end is not None and text.startswith(" + (", end + 1):
            last = closing(text, end + 4)
            index = text[end + 4:last + 1] if last is not None else ""
            if "(**)" in index:
                base = text[at + 2:end]
                text = (text[:at + 1] + f"({{ register s32 b = {base}; b; }}) + ({{ {index}; }})" + text[last + 1:])
        at += 1
    return members_in_registers(text)


def members_in_registers(text):
    """An element of an array that is a member, the same way."""
    opening = re.compile(r"\(\(u8 \*\)&\(\(struct \{ struct \{ u8 b\[(\w+)\]; \} e\[1\]; \} \*\)(\w+)\)->e\[")
    while m := opening.search(text):
        depth, end = 1, m.end()
        while end < len(text) and depth:
            depth += (text[end] == "[") - (text[end] == "]")
            end += 1
        if depth or not text.startswith(")", end):
            return text
        new = f"(({{ register s32 b = {m[2]}; b; }}) + ({{ ({text[m.end():end - 1]}) * {m[1]}; }}))"
        start = m.start() - 5 if text[:m.start()].endswith("(s32)") else m.start()
        text = text[:start] + new + text[end + 1:]
    return text


def break_first(text):
    """A loop whose whole body is one `if` leaves first: `if (!c) break;`."""
    lines = text.split("\n")
    i = 0
    while i < len(lines):
        head = re.match(r"( +)while \(.*\) \{$", lines[i])
        if head and i + 1 < len(lines):
            inner = head[1] + "    "
            test = re.match(re.escape(inner) + r"if \((.*)\) \{$", lines[i + 1])
            end = next((k for k in range(i + 2, len(lines)) if lines[k] in (inner + "}", inner + "} else {")), None)
            if test and end and lines[end] == inner + "}" and end + 1 < len(lines) and lines[end + 1] == head[1] + "}":
                body = [line[4:] for line in lines[i + 2:end]]
                lines[i + 1:end + 1] = [inner + f"if (!({test[1]})) break;", *body]
        i += 1
    return "\n".join(lines)


def or_goto(text):
    """`if (a != k) { if (!b) goto L; } body } L:` is `if (a == k || b) { body }`."""
    lines = text.split("\n")
    for i, line in enumerate(lines):
        head = re.match(r"( +)if \((\w+) != (\w+)\) \{$", line)
        if not head or i + 3 >= len(lines):
            continue
        skip = re.match(re.escape(head[1]) + r"    if \(!\((.*)\)\) goto (\w+);$", lines[i + 1])
        if not skip or lines[i + 2] != head[1] + "}":
            continue
        label = next((k for k in range(i + 3, len(lines)) if lines[k].strip() == f"{skip[2]}:;"), None)
        if label is None or lines[label - 1] != head[1][4:] + "}":
            continue
        body = ["    " + text for text in lines[i + 3:label - 1]]
        lines[i:label + 1] = [f"{head[1]}if ({head[2]} == {head[3]} || {skip[1]}) {{", *body, head[1] + "}", lines[label - 1]]
        return or_goto("\n".join(lines))
    return text


def binary_parts(s):
    """(left, operator, right) of a parenthesised binary expression, or None."""
    if not (s.startswith("(") and balanced(s[1:-1]) and s.endswith(")")):
        return None
    depth, inner = 0, s[1:-1]
    for i, c in enumerate(inner):
        depth += (c == "(") - (c == ")")
        if depth == 0 and c == " " and inner[i + 1:i + 3] in ("* ", "/ ", "+ ", "- "):
            return inner[:i], inner[i + 1], inner[i + 3:]
    return None


def balanced(s):
    depth = 0
    for c in s:
        depth += (c == "(") - (c == ")")
        if depth < 0:
            return False
    return depth == 0


def factored(cond, yes, no):
    """`c ? x * a : x * b` as the source wrote it, `x * (c ? a : b)`: the
    compiler moves what is applied to a conditional into both its arms."""
    p, q = binary_parts(yes), binary_parts(no)
    if p and q and p[1] == q[1]:
        if p[2] == q[2]:
            return f"({factored(cond, p[0], q[0])} {p[1]} {p[2]})"
        if p[0] == q[0]:
            return f"({p[0]} {p[1]} {factored(cond, p[2], q[2])})"
    return f"({cond} ? {yes} : {no})"


def factor_conditionals(text):
    at = 0
    while (at := text.find(" ? ", at)) >= 0:
        # the parenthesis around this conditional, and its colon
        depth, start = 0, at
        while start > 0:
            start -= 1
            if text[start] == ")":
                depth += 1
            elif text[start] == "(":
                if not depth:
                    break
                depth -= 1
        depth, colon, end = 0, None, at + 3
        while end < len(text):
            c = text[end]
            if c == "(":
                depth += 1
            elif c == ")":
                if not depth:
                    break
                depth -= 1
            elif not depth and colon is None and text.startswith(" : ", end):
                colon = end
            end += 1
        if colon is not None and end < len(text):
            new = factored(text[start + 1:at], text[at + 3:colon], text[colon + 3:end])
            if not new.startswith(f"({text[start + 1:at]} ? "):
                text = text[:start] + new + text[end + 1:]
                at = start
        at += 1
    return text


FLAGS = ["factor", "postcopy", "wide", "nopad", "uconst", "short", "member", "lmember", "increment", "braced", "register", "blockindex", "chain", "emptythen", "whilenot", "breakfirst", "postinc", "orgoto", "labelfirst", "ptrdiff", "times", "swapcmp", "signpick", "factor", "countfirst", "floatstep", "grouped", "noelse", "keepadd", "scalars", "not", "noarray", "body", "nograph", "swap", "blockptr", "nofield",
         "nochain", "novector", "minus", "noreassoc", "nodefault", "untyped", "noconv", "nomember", "nomirror", "bytes", "keepdefault", "foldadd", "early", "label"]


class Source:
    """The assembly of a binary's functions, and what their references mean."""

    def __init__(self, binary):
        self.binary = core.Binary(binary)
        self.functions = asm_functions(binary)
        self.tables = {}
        for name, block in rodata_blocks(binary).items():
            if name.startswith("jtbl_"):
                self.tables[name] = re.findall(r"\.word \.L(\w{8})", block)
        self.libgcc = {}
        if binary == "modules":
            self.libgcc = modules.libgcc_names()

    def data(self, symbol, size):
        address = int(symbol[-8:], 16)
        at = address - self.binary.info.vram
        if not 0 <= at <= len(self.binary.image) - size:
            raise Give("data outside the image")
        return self.binary.image[at:at + size]

    def decompile(self, name, style=()):
        lines = self.functions[name][1]
        function = Function(name, lines, self.tables, self.data, self.libgcc.get(name, {}))
        return rewritten(Decompiler(function, style).run(), style)

    def candidate(self, name, style):
        """(C, None) under one set of flags, or (None, why not)."""
        try:
            return self.decompile(name, style), None
        except Give as e:
            return None, str(e)
        except RecursionError:
            return None, "too deep"
        except (KeyError, ValueError, IndexError, AttributeError, TypeError) as e:
            return None, f"bug {type(e).__name__}: {e}"


_source = None      # for the forked processes of search()


def _candidate(job):
    return _source.candidate(*job)


def search(source, names, engine):
    """The flags are tried one at a time, then added one at a time to whatever
    came closest, as long as that helps. {name: (score, text, result)} and
    {name: why} for those nothing was written for."""
    global _source
    _source = source
    best, gave, seen = {}, {}, {}
    frontier = {n: [frozenset()] + [frozenset([f]) for f in FLAGS] for n in names}
    # writing the candidates is nearly all of the work: the engine's share of the
    # processes does that too. Forked, so that they inherit `source`.
    with multiprocessing.get_context("fork").Pool(engine.workers) as pool:
        _rounds(pool, frontier, engine, best, gave, seen)
    return best, {n: why for n, why in gave.items() if n not in best}


def _rounds(pool, frontier, engine, best, gave, seen):
    while frontier:
        jobs = []
        wanted = [(name, style) for name, styles in frontier.items() for style in styles]
        written = iter(pool.map(_candidate, wanted))
        for name, styles in frontier.items():
            texts = seen.setdefault(name, set())
            for style in styles:
                text, why = next(written)
                if text is None:
                    gave[name] = why
                elif text not in texts:
                    texts.add(text)
                    jobs.append((name, style, text))
        improved = {}
        for (name, style, text), result in engine.stream(((name, style, text), text, [name], None)
                                                         for name, style, text in jobs):
            if name not in best or (result.score, len(style)) < (best[name][0], len(best[name][3])):
                if name not in best or result.score < best[name][0]:
                    improved[name] = style
                best[name] = (result.score, text, result, style)
        frontier = {n: [style | {f} for f in FLAGS if f not in style] for n, style in improved.items()
                    if style and best[n][0]}


def signed_half(word):
    return (word & 0xFFFF) - ((word & 0x8000) << 1)


def saved(words):
    """(integer, float) registers the prologue saves, besides $ra and $fp."""
    ints, floats = [], []
    for w in words[1:16]:
        if w >> 16 & 0xFFE0 == 0xFFA0 and w >> 16 & 31 not in (30, 31):     # sd r, k($sp)
            ints.append(w >> 16 & 31)
        elif w >> 26 == 0x39 and w >> 21 & 31 == 29:                        # swc1 f, k($sp)
            floats.append(w >> 16 & 31)
    return ints, floats


def cluster(source, best):
    """Group the near misses by what differs first: the operations only the
    disc has there and those only ours has, or for equal operations the first
    pair of words that differ."""
    names = sorted(n for n, r in best.items() if 0 < r.score < core.FAILED)
    blobs = []
    for name in names:
        r = best[name]
        blobs += [r.ours[:core.trim(r.ours)], r.theirs[:core.trim(r.theirs)]]
    text = []
    for n in range(0, len(blobs), 400):
        text += core.disassemble(blobs[n:n + 400], 0x1000000)
    groups = {}
    for i, name in enumerate(names):
        r = best[name]
        ours, theirs = blobs[2 * i], blobs[2 * i + 1]
        a, b = text[2 * i], text[2 * i + 1]
        key = [[w & (0xFC00003F if w >> 26 == 0 else 0xFC000000) for w in side] for side in (theirs, ours)]
        matcher = difflib.SequenceMatcher(a=key[0], b=key[1], autojunk=False)
        found = None
        for tag, i1, i2, j1, j2 in matcher.get_opcodes():
            if tag != "equal":
                found = (i1, f"{' '.join(x.split()[0] for x in b[i1:i2][:3]) or '-'} / "
                             f"{' '.join(x.split()[0] for x in a[j1:j2][:3]) or '-'}")
                break
            for k in range(i2 - i1):
                x, y = theirs[i1 + k], ours[j1 + k]
                if x >> 26 in (1, 4, 5, 6, 7, 20, 21) or x >> 26 == 0x11 and (x >> 21) & 31 == 8:
                    x, y = x >> 16, y >> 16         # a branch's offset only says that code further on differs
                if x != y:
                    found = (i1 + k, f"{b[i1 + k].split()[0]} operands")
                    break
            if found:
                break
        if found:
            key = found[1]
            disc, mine = saved(theirs), saved(ours)
            if disc != mine:        # a value kept across a call by one and not the other, before anything else
                key = f"saved registers: disc {len(disc[0])}+{len(disc[1])}f, ours {len(mine[0])}+{len(mine[1])}f"
            elif theirs[0] != ours[0]:
                key = f"locals: frame {-signed_half(theirs[0])} against {-signed_half(ours[0])}"
            groups.setdefault(key, []).append((r.score, name, found[0]))
    for key, members in sorted(groups.items(), key=lambda x: -len(x[1])):
        print(f"{len(members):4} {key}:  " + " ".join(f"{n}@{at}:{s}" for s, n, at in sorted(members)[:6]))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("binary", choices=list(core.BY_NAME))
    ap.add_argument("-j", type=int)
    ap.add_argument("--only", help="a file of function names")
    ap.add_argument("--show", action="append", default=[])
    ap.add_argument("--cluster", action="store_true", help="group the near misses by their first difference")
    args = ap.parse_args()
    if not core.can_compile():
        remote.forward("tools/fast/o0.py", sys.argv[1:],
                       fetch=[f"build/sweep/wins/{args.binary}", f"build/sweep/near/{args.binary}"])
    source = Source(args.binary)
    if args.show:
        with core.Engine(source.binary, args.j) as engine:
            best, gave = search(source, args.show, engine)
        for name in args.show:
            if name in gave:
                print(f"{name}: {gave[name]}")
                continue
            score, text, result, style = best[name]
            print(text)
            print(f"score: {score} with {sorted(style)}")
            if 0 < score < core.FAILED:
                core.show_diff(result)
        return

    start = time.time()
    names = sorted(source.functions)
    if args.only:
        wanted = set(Path(args.only).read_text().split())
        names = [n for n in names if n in wanted]
    with core.Engine(source.binary, args.j) as engine:
        best, gave = search(source, names, engine)
    wins = build = near = 0
    for directory in ("wins", "near"):
        (core.ROOT / f"build/sweep/{directory}/{args.binary}").mkdir(parents=True, exist_ok=True)
    for name, (score, text, _, _) in sorted(best.items()):
        if score == 0:
            (core.ROOT / f"build/sweep/wins/{args.binary}/{name}.c").write_text(text)
            wins += 1
        elif score < core.FAILED:
            (core.ROOT / f"build/sweep/near/{args.binary}/{name}.c").write_text(text)
            near += 1
        else:
            (core.ROOT / f"build/sweep/near/{args.binary}/{name}.c").write_text(text)
            build += 1
    reasons = {}
    for why in gave.values():
        reasons[why] = reasons.get(why, 0) + 1
    print(f"{len(names)} functions: {wins} match, {near} near, {build} do not compile, {len(gave)} not decompiled "
          f"({time.time() - start:.0f}s)")
    if args.cluster:
        cluster(source, {n: found[2] for n, found in best.items()})
    for why, n in sorted(reasons.items(), key=lambda x: -x[1])[:25]:
        print(f"  {n:4} {why}")


if __name__ == "__main__":
    main()
