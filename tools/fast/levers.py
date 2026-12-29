#!/usr/bin/env python3
"""Try the systematic rewrites that decide register and scheduling mismatches.

    levers.py <binary> <func> [--source file.c] [--rounds N] [--keep N] [-j N]

The C comes from parked/<binary>/<func>.c, else from src/. Every lever below is
applied at every place it fits, each result is compiled and scored, and the
best few are taken further (a beam search, not random: the same input gives the
same answer). Matching bytes are the judge, so a rewrite need not preserve
meaning in general: at score 0 it did here. Short of that, a step marked
"[may change behaviour]" has to be checked against the disassembly before the
C is kept, even though it scores better.

Prints the score, the chain of levers that reached it, and writes the C to
build/levers/<binary>/<func>.c. docs/levers.md records which ones pay.
"""

import argparse
import copy
import difflib
import itertools
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import core  # noqa: E402
import remote  # noqa: E402
import source as csource  # noqa: E402
import vendor  # noqa: E402

vendor.use()
from perm_pycparser import c_ast as A, c_generator, c_parser  # noqa: E402

INTS = ["s32", "u32", "s16", "u16", "s8", "u8"]
WIDE = INTS + ["s64", "u64"]
SWAPPABLE = {"+": "+", "*": "*", "&": "&", "|": "|", "^": "^", "==": "==", "!=": "!=",
             "<": ">", ">": "<", "<=": ">=", ">=": "<="}
NEGATED = {"==": "!=", "!=": "==", "<": ">=", ">=": "<", ">": "<=", "<=": ">"}


# --- the source as a tree ------------------------------------------------------

class Unit:
    """One C file, its function `name` open for rewriting."""

    def __init__(self, text, name):
        pre = csource.preprocess(text)
        self.ast = c_parser.CParser().parse(pre)
        self.name = name
        self.generator = c_generator.CGenerator()
        found = [i for i, e in enumerate(self.ast.ext) if isinstance(e, A.FuncDef) and e.decl.name == name]
        if not found:
            raise ValueError(f"{name}: not defined here")
        self.index = found[0]

    @property
    def func(self):
        return self.ast.ext[self.index]

    def render(self):
        return self.generator.visit(self.ast)

    def clone(self, text):
        other = copy.copy(self)
        other.ast = c_parser.CParser().parse(text)
        return other


def declare(name, type_, storage=()):
    return A.Decl(name, [], [], list(storage), [], [], type_, None, None, None)


def walk(node, parent=None, slot=None):
    """(node, parent, slot) of every node, parents first, in source order."""
    yield node, parent, slot
    for slot_name, child in node.children():
        yield from walk(child, node, slot_name)


def put(parent, slot, value):
    if m := re.fullmatch(r"(\w+)\[(\d+)\]", slot):
        getattr(parent, m.group(1))[int(m.group(2))] = value
    else:
        setattr(parent, slot, value)


def swapped(parent, slot, old, new):
    """Replace a node for the duration of one variant."""
    put(parent, slot, new)
    try:
        yield
    finally:
        put(parent, slot, old)


def blocks(func):
    """Every statement list."""
    for node, _, _ in walk(func.body):
        if isinstance(node, A.Compound) and node.block_items:
            yield node, "block_items"
        elif isinstance(node, (A.Case, A.Default)) and node.stmts:
            yield node, "stmts"


def replaced(owner, attr, items):
    old = getattr(owner, attr)
    setattr(owner, attr, items)
    try:
        yield
    finally:
        setattr(owner, attr, old)


def locals_of(func):
    return [d for d in (func.body.block_items or []) if isinstance(d, A.Decl)]


def params_of(func):
    args = func.decl.type.args
    return [p for p in args.params if isinstance(p, A.Decl) and p.name] if args else []


def externs(unit):
    return [e for e in unit.ast.ext[:unit.index] if isinstance(e, A.Decl) and "extern" in e.storage
            and not isinstance(e.type, A.FuncDecl)]


def int_type(node):
    """The IdentifierType of a declaration's integer base type."""
    t = node.type
    while isinstance(t, (A.PtrDecl, A.ArrayDecl, A.FuncDecl)):
        t = t.type
    if isinstance(t, A.TypeDecl) and isinstance(t.type, A.IdentifierType) and t.type.names[0] in WIDE:
        return t.type
    return None


def negate(cond):
    if isinstance(cond, A.UnaryOp) and cond.op == "!":
        return cond.expr
    if isinstance(cond, A.BinaryOp) and cond.op in NEGATED:
        return A.BinaryOp(NEGATED[cond.op], cond.left, cond.right)
    return A.UnaryOp("!", cond)


def block(statement):
    if isinstance(statement, A.Compound):
        return list(statement.block_items or [])
    return [] if statement is None else [statement]


def names_in(node):
    return {n.name for n, _, _ in walk(node) if isinstance(n, A.ID)}


def effects(node, own):
    """(read, written) by a statement, with "*" standing for memory, which
    holds everything that is not one of `own`, the function's variables. None
    for a statement nothing may move across: a label, a case, a jump."""
    reads, writes = set(), set()

    def target(lvalue):
        if isinstance(lvalue, A.ID) and lvalue.name in own:
            return {lvalue.name}
        return {"*"} | ({lvalue.name} if isinstance(lvalue, A.ID) else set())

    for n, _, _ in walk(node):
        if isinstance(n, (A.Label, A.Case, A.Default, A.Goto, A.Return, A.Break, A.Continue)):
            return None
        if isinstance(n, A.ID):
            reads.add(n.name)
            if n.name not in own:
                reads.add("*")
        elif isinstance(n, A.ArrayRef) or isinstance(n, A.StructRef) and n.type == "->" \
                or isinstance(n, A.UnaryOp) and n.op == "*":
            reads.add("*")
        if isinstance(n, A.Assignment):
            writes |= target(n.lvalue)
        elif isinstance(n, A.UnaryOp) and n.op in ("p++", "p--", "++", "--", "&"):
            writes |= target(n.expr)
        elif isinstance(n, A.FuncCall):     # may read or write any memory
            reads.add("*")
            writes.add("*")
    return reads, writes


def independent(a, b, own):
    """Whether two neighbouring statements do the same in either order."""
    x, y = effects(a, own), effects(b, own)
    return x is not None and y is not None and not x[1] & (y[0] | y[1]) and not y[1] & x[0]


def own_names(func):
    return {d.name for d in locals_of(func) + params_of(func)}


def contains(node, kinds):
    return any(isinstance(n, kinds) for n, _, _ in walk(node))


# --- the levers ----------------------------------------------------------------
# Each is a generator: it changes the tree, yields a description, puts it back.
# A rewrite that can change what the C does says MAY at the end of its
# description; the levers in UNSAFE always can.

MAY = " [may change behaviour]"
SAFE = False  # --safe: leave those rewrites out

def decl_order(unit):
    """order of local declarations"""
    func = unit.func
    items = func.body.block_items or []
    count = len(locals_of(func))
    if count < 2 or not all(isinstance(d, A.Decl) for d in items[:count]):
        return
    decls, rest = items[:count], items[count:]
    if count <= 4:
        orders = list(itertools.permutations(range(count)))[1:]
    else:
        orders = []
        for i in range(count):
            for j in range(count):
                order = list(range(count))
                order.insert(j, order.pop(i))
                if order != list(range(count)) and order not in orders:
                    orders.append(order)
    for order in orders:
        for _ in replaced(func.body, "block_items", [decls[i] for i in order] + rest):
            yield "declaration order " + ",".join(decls[i].name for i in order)


def register(unit):
    """register hints"""
    decls = locals_of(unit.func) + params_of(unit.func)
    for group in [[d] for d in decls] + ([decls] if len(decls) > 1 else []):
        old = [d.storage for d in group]
        for d in group:
            d.storage = [s for s in d.storage if s != "register"] + (["register"] if "register" not in d.storage else [])
        yield "register " + ",".join(d.name for d in group)
        for d, storage in zip(group, old):
            d.storage = storage


def types(unit, decls, what):
    for d in decls:
        kind = int_type(d)
        if not kind:
            continue
        old = kind.names
        for new in INTS:
            if [new] != old:
                kind.names = [new]
                yield f"{what} {d.name}: {old[0]} -> {new}"
        kind.names = old


def local_type(unit):
    """integer types of locals"""
    yield from types(unit, locals_of(unit.func), "local")


def param_type(unit):
    """integer types of parameters"""
    yield from types(unit, params_of(unit.func), "param")


def global_type(unit):
    """integer types of the data it declares"""
    yield from types(unit, externs(unit), "extern")


def pointer_param(unit):
    """a pointer parameter as s32, or back"""
    for p in params_of(unit.func):
        old = p.type
        if isinstance(old, A.PtrDecl):
            p.type = A.TypeDecl(p.name, [], None, A.IdentifierType(["s32"]))
        else:
            kind = int_type(p)
            if not kind or kind.names[0] not in ("s32", "u32"):
                continue
            p.type = A.PtrDecl([], A.TypeDecl(p.name, [], None, A.IdentifierType(["u8"])))
        yield f"param {p.name}: {'pointer -> s32' if isinstance(old, A.PtrDecl) else 's32 -> pointer'}"
        p.type = old


def call_return(call, unit):
    """Make what `call` returns s32 instead of void; returns an undo, or None."""
    name = call.name
    if isinstance(name, A.ID):
        for e in unit.ast.ext:
            if isinstance(e, A.Decl) and e.name == name.name and isinstance(e.type, A.FuncDecl):
                t = e.type.type
                if isinstance(t, A.TypeDecl) and isinstance(t.type, A.IdentifierType) and t.type.names == ["void"]:
                    t.type.names = ["s32"]
                    return lambda: setattr(t.type, "names", ["void"])
                return lambda: None
        return lambda: None             # not declared: int already
    found = [n for n, _, _ in walk(name) if isinstance(n, A.IdentifierType) and n.names == ["void"]]
    if not found:
        return lambda: None
    kind = found[0]                     # the return type of a slot-table pointer comes first
    kind.names = ["s32"]
    return lambda: setattr(kind, "names", ["void"])


def tail_calls(func):
    """(statement list owner, attribute, index) of calls followed by nothing but a return."""
    def tails(owner, attr):
        items = getattr(owner, attr) or []
        for i, s in enumerate(items):
            bare = i + 1 < len(items) and isinstance(items[i + 1], A.Return) and items[i + 1].expr is None
            last = i == len(items) - 1
            if isinstance(s, A.FuncCall) and (bare or last):
                yield owner, attr, i
            if isinstance(s, A.If) and (bare or last):
                for branch in (s.iftrue, s.iffalse):
                    if isinstance(branch, A.Compound):
                        yield from tails(branch, "block_items")
            elif isinstance(s, A.If):
                for branch in (s.iftrue, s.iffalse):
                    if isinstance(branch, A.Compound) and branch.block_items \
                            and isinstance(branch.block_items[-1], A.Return):
                        yield from tails(branch, "block_items")
    yield from tails(func.body, "block_items")


def tail_return(unit):
    """`return f();` instead of `f();` at the end: jal and return, not j"""
    func = unit.func
    t = func.decl.type.type
    if not isinstance(t, A.TypeDecl) or not isinstance(t.type, A.IdentifierType):
        return
    found = list(tail_calls(func))
    for group in [[x] for x in found] + ([found] if len(found) > 1 else []):
        old = t.type.names
        if old == ["void"]:
            t.type.names = ["s32"]
        undo = []
        for owner, attr, i in group:
            items = getattr(owner, attr)
            undo.append((call_return(items[i], unit), items, i, items[i]))
            items[i] = A.Return(items[i])
        yield "return the value of the call at the end"
        for restore, items, i, call in reversed(undo):
            items[i] = call
            restore()
        t.type.names = old


def call_through_word(unit):
    """a call through a pointer at a constant address as one read through an s32 (or u32), which stores of that type cannot pass"""
    found = []
    for node, parent, slot in list(walk(unit.func.body)):
        if isinstance(node, A.FuncCall) and isinstance(node.name, A.UnaryOp) and node.name.op == "*" \
                and isinstance(node.name.expr, A.Cast) and isinstance(node.name.expr.expr, A.Constant) \
                and isinstance(node.name.expr.to_type.type, A.PtrDecl) and isinstance(node.name.expr.to_type.type.type, A.PtrDecl):
            found.append(node)
    for word in ("s32", "u32"):
        undo = []
        for call in found:
            old = call.name
            outer = copy.deepcopy(old.expr.to_type)
            outer.type = old.expr.to_type.type.type
            through = copy.deepcopy(old.expr.to_type)
            through.type = A.PtrDecl([], A.TypeDecl(None, [], None, A.IdentifierType([word])))
            call.name = A.Cast(outer, A.UnaryOp("*", A.Cast(through, old.expr.expr)))
            undo.append((call, old))
        if found:
            yield f"calls read the pointer as {word}"
        for call, old in undo:
            call.name = old


def no_tail_call(unit):
    """NO_TAIL_CALL() after a call in last position: jal and return, not j"""
    found = list(tail_calls(unit.func))
    barrier = A.FuncCall(A.ID("__asm__"), A.ExprList([A.Constant("string", '""')]))
    for group in [[x] for x in found] + ([found] if len(found) > 1 else []):
        undo = []
        for owner, attr, i in sorted(group, key=lambda x: -x[2]):
            items = getattr(owner, attr)
            items.insert(i + 1, barrier)
            undo.append((items, i + 1))
        yield "NO_TAIL_CALL after the call at the end"
        for items, i in reversed(undo):
            del items[i]


def call_types(unit):
    """functions and pointers called: returning s32 instead of void"""
    calls = [n for n, _, _ in walk(unit.func.body) if isinstance(n, A.FuncCall)]
    undo = []
    for call in calls:
        restore = call_return(call, unit)
        undo.append(restore)
        yield f"{unit.generator.visit(call.name)} returns s32"
        restore()
        undo.pop()
    if len(calls) > 1:
        undo = [call_return(call, unit) for call in calls]
        yield "every callee returns s32"
        for restore in reversed(undo):
            restore()


def missing_params(unit):
    """the parameters m2c left out because nothing reads them (arg1 is not first)"""
    args = unit.func.decl.type.args
    if not args:
        return
    numbers = {int(m.group(1)): p for p in params_of(unit.func) if (m := re.fullmatch(r"arg(\d)", p.name))}
    if not numbers or sorted(numbers) == list(range(len(numbers))):
        return
    old = args.params
    ints = []
    for n in range(max(numbers) + 1):
        ints.append(numbers.get(n) or declare(f"arg{n}", A.TypeDecl(f"arg{n}", [], None, A.IdentifierType(["s32"]))))
    others = [p for p in old if p not in numbers.values()]
    args.params = ints + others
    yield "add the unused leading parameters"
    args.params = old


SIZES = {"s8": 1, "u8": 1, "s16": 2, "u16": 2, "s32": 4, "u32": 4, "f32": 4, "s64": 8, "u64": 8}


def element(t):
    """Bytes per step of a pointer or array of an integer or float type."""
    if isinstance(t, (A.PtrDecl, A.ArrayDecl)):
        inner = t.type
        if isinstance(inner, A.PtrDecl):
            return 4
        if isinstance(inner, A.TypeDecl) and isinstance(inner.type, A.IdentifierType):
            return SIZES.get(inner.type.names[0], 0)
    return 0


def typename(t):
    """A cast's target for the type of declaration `t`, without the name."""
    t = copy.deepcopy(t)
    spot = t
    while not isinstance(spot, A.TypeDecl):
        spot = spot.type
    spot.declname = None
    return A.Typename(None, [], None, [], t)


BYTES = A.PtrDecl([], A.TypeDecl(None, [], None, A.IdentifierType(["u8"])))


def byte_offsets(unit):
    """offsets m2c gives in bytes added to a typed pointer, which steps in elements"""
    func = unit.func
    declared = {d.name: d.type for d in externs(unit) + params_of(func) + locals_of(func)}

    def pointer(node):
        """the pointer type of an expression that steps in more than bytes"""
        if isinstance(node, A.ID) and node.name in declared:
            t = declared[node.name]
            return A.PtrDecl([], t.type) if element(t) > 1 else None
        if isinstance(node, A.UnaryOp) and node.op == "&" and isinstance(node.expr, A.ID):
            t = declared.get(node.expr.name)
            if isinstance(t, A.TypeDecl) and SIZES.get(getattr(t.type, "names", [""])[0], 0) > 1:
                return A.PtrDecl([], t)
        return None

    sites = []
    for node, parent, slot in list(walk(func.body)):
        if isinstance(node, A.BinaryOp) and node.op in "+-":
            left, right = pointer(node.left), pointer(node.right)
            if bool(left) != bool(right):
                cast = A.Cast(typename(BYTES), node.left if left else node.right)
                inner = A.BinaryOp(node.op, cast if left else node.left, node.right if left else cast)
                sites.append((parent, slot, node, A.Cast(typename(left or right), inner)))
        elif isinstance(node, A.Assignment) and node.op in ("+=", "-=") and pointer(node.lvalue) \
                and isinstance(node.rvalue, A.Constant):
            size = element(declared[node.lvalue.name])
            value = int(node.rvalue.value.rstrip("uUlL"), 0)
            if value % size == 0:
                sites.append((parent, slot, node, A.Assignment(node.op, node.lvalue,
                                                               A.Constant("int", hex(value // size)))))
    for group in ([sites] if len(sites) > 1 else []) + [[x] for x in sites]:
        for parent, slot, _, new in group:
            put(parent, slot, new)
        yield "byte offsets on typed pointers" + ("" if len(group) == len(sites) else " at one place")
        for parent, slot, old, _ in reversed(group):
            put(parent, slot, old)


def deref_int(unit):
    """dereferencing an integer expression"""
    sites = [(node, node.expr) for node, _, _ in walk(unit.func.body)
             if isinstance(node, A.UnaryOp) and node.op == "*" and isinstance(node.expr, A.BinaryOp)]
    for node, expr in sites:
        node.expr = A.Cast(typename(BYTES), expr)
        yield "load through (u8 *)"
        node.expr = expr


def fixed_address(unit):
    """a load or store at a constant address as a variable there"""
    found = {}
    for node, parent, slot in list(walk(unit.func.body)):
        if isinstance(node, A.UnaryOp) and node.op == "*" and isinstance(node.expr, A.Cast) \
                and isinstance(node.expr.expr, A.Constant) and isinstance(node.expr.to_type.type, A.PtrDecl):
            try:
                address = int(node.expr.expr.value.rstrip("uUlL"), 0)
            except ValueError:
                continue
            if 0x100000 <= address < 0x2000000:
                found.setdefault(address, []).append((parent, slot, node))
    for array in (False, True):
        undo, added = [], []
        for address, uses in found.items():
            name = f"D_{address:08X}"
            t = copy.deepcopy(uses[0][2].expr.to_type.type.type)
            spot = t
            while not isinstance(spot, A.TypeDecl):
                spot = spot.type
            spot.declname = name
            added.append(declare(name, A.ArrayDecl(t, None, []) if array else t, ["extern"]))
            for parent, slot, node in uses:
                put(parent, slot, A.ArrayRef(A.ID(name), A.Constant("int", "0")) if array else A.ID(name))
                undo.append((parent, slot, node))
        if not found:
            return
        ext = unit.ast.ext
        unit.ast.ext = ext[:unit.index] + added + ext[unit.index:]
        index = unit.index
        unit.index += len(added)
        yield "constant address as a variable" + (" (array)" if array else "")
        unit.ast.ext, unit.index = ext, index
        for parent, slot, node in reversed(undo):
            put(parent, slot, node)


def return_type(unit):
    """void against a returned value"""
    func = unit.func
    decl = func.decl.type
    t = decl.type
    if not isinstance(t, A.TypeDecl) or not isinstance(t.type, A.IdentifierType):
        return
    old = t.type.names
    if old == ["void"]:
        t.type.names = ["s32"]
        yield "return type s32, nothing returned"
    else:
        t.type.names = ["void"]
        undo = []
        for node, parent, slot in list(walk(func.body)):
            if isinstance(node, A.Return) and node.expr is not None:
                call = isinstance(node.expr, A.FuncCall)
                put(parent, slot, A.Compound([node.expr, A.Return(None)]) if call else A.Return(None))
                undo.append((parent, slot, node))
        yield "return type void" + (MAY if undo else "")
        for parent, slot, node in reversed(undo):
            put(parent, slot, node)
    t.type.names = old


def operand_order(unit):
    """operand order of commutative operators and comparisons"""
    for node, _, _ in list(walk(unit.func.body)):
        if isinstance(node, A.BinaryOp) and node.op in SWAPPABLE:
            old = node.op, node.left, node.right
            node.op, node.left, node.right = SWAPPABLE[node.op], node.right, node.left
            yield f"swap operands of {old[0]}"
            node.op, node.left, node.right = old


def compare_form(unit):
    """x < 8 against x <= 7, x != 0 against x"""
    for node, parent, slot in list(walk(unit.func.body)):
        if isinstance(node, A.BinaryOp) and isinstance(node.right, A.Constant) and node.op in ("<", "<=", ">", ">="):
            try:
                value = int(node.right.value.rstrip("uUlL"), 0)
            except ValueError:
                continue
            step, op = {"<": (-1, "<="), "<=": (1, "<"), ">": (1, ">="), ">=": (-1, ">")}[node.op]
            yield from (f"{node.op} {value} -> {op} {value + step}" for _ in swapped(
                parent, slot, node, A.BinaryOp(op, node.left, A.Constant("int", str(value + step)))))
        if (isinstance(node, A.BinaryOp) and node.op == "!=" and isinstance(node.right, A.Constant)
                and node.right.value == "0" and slot == "cond"):
            yield from ("x != 0 -> x" for _ in swapped(parent, slot, node, node.left))


def if_else(unit):
    """swap the arms of an if, negate its condition"""
    for node, _, _ in list(walk(unit.func.body)):
        if isinstance(node, A.If) and node.iffalse is not None:
            old = node.cond, node.iftrue, node.iffalse
            node.cond, node.iftrue, node.iffalse = negate(old[0]), old[2], old[1]
            yield "swap if/else arms"
            node.cond, node.iftrue, node.iffalse = old
        elif isinstance(node, A.TernaryOp):
            old = node.cond, node.iftrue, node.iffalse
            node.cond, node.iftrue, node.iffalse = negate(old[0]), old[2], old[1]
            yield "swap ?: arms"
            node.cond, node.iftrue, node.iffalse = old


def early_exit(unit):
    """early return against a nested body"""
    func = unit.func
    for owner, attr in list(blocks(func)):
        items = getattr(owner, attr)
        for i, s in enumerate(items):
            if not isinstance(s, A.If) or s.iffalse is not None:
                continue
            body, rest = block(s.iftrue), items[i + 1:]
            if len(body) == 1 and isinstance(body[0], A.Return) and body[0].expr is None and rest and owner is func.body:
                guarded = A.If(negate(s.cond), A.Compound(rest), None)
                for _ in replaced(owner, attr, items[:i] + [guarded]):
                    yield "early return -> nested if"
            elif owner is func.body and not rest:
                guard = A.If(negate(s.cond), A.Return(None), None)
                for _ in replaced(owner, attr, items[:i] + [guard] + body):
                    yield "nested if -> early return"
            if body and isinstance(body[-1], A.Return) and rest:
                for _ in replaced(owner, attr, items[:i] + [A.If(s.cond, s.iftrue, A.Compound(rest))]):
                    yield "code after return -> else"
        for i, s in enumerate(items):
            if isinstance(s, A.If) and s.iffalse is not None and block(s.iftrue) \
                    and isinstance(block(s.iftrue)[-1], A.Return):
                for _ in replaced(owner, attr, items[:i] + [A.If(s.cond, s.iftrue, None)] + block(s.iffalse)
                                  + items[i + 1:]):
                    yield "else after return -> fallthrough"


def loop_form(unit):
    """for, while, do-while and goto loops"""
    func = unit.func
    for node, parent, slot in list(walk(func.body)):
        if isinstance(node, A.While):
            guarded = A.If(node.cond, A.DoWhile(node.cond, node.stmt), None)
            yield from ("while -> if + do" for _ in swapped(parent, slot, node, guarded))
            yield from ("while -> for" for _ in swapped(parent, slot, node, A.For(None, node.cond, None, node.stmt)))
        elif isinstance(node, A.DoWhile):
            yield from ("do -> while" + MAY for _ in swapped(parent, slot, node, A.While(node.cond, node.stmt)))
        elif isinstance(node, A.If) and node.iffalse is None:
            body = block(node.iftrue)
            if len(body) == 1 and isinstance(body[0], A.DoWhile):
                same = unit.generator.visit(node.cond) == unit.generator.visit(body[0].cond)
                yield from ("if + do -> while" + ("" if same else MAY)
                            for _ in swapped(parent, slot, node, A.While(node.cond, body[0].stmt)))
        elif isinstance(node, A.For):
            body = block(node.stmt) + ([node.next] if node.next else [])
            loop = A.While(node.cond or A.Constant("int", "1"), A.Compound(body))
            init = node.init.decls if isinstance(node.init, A.DeclList) else [node.init] if node.init else []
            yield from ("for -> while" + (MAY if node.next and contains(node.stmt, A.Continue) else "")
                        for _ in swapped(parent, slot, node, A.Compound(init + [loop])))
    for owner, attr in list(blocks(func)):
        items = getattr(owner, attr)
        for i, s in enumerate(items):
            if not isinstance(s, A.Label):
                continue
            for j in range(i + 1, len(items)):
                end = items[j]
                if isinstance(end, A.If) and end.iffalse is None and len(block(end.iftrue)) == 1 \
                        and isinstance(block(end.iftrue)[0], A.Goto) and block(end.iftrue)[0].name == s.name:
                    loop = A.DoWhile(end.cond, A.Compound([s.stmt] + items[i + 1:j]))
                    for _ in replaced(owner, attr, items[:i] + [loop] + items[j + 1:]):
                        yield "goto loop -> do-while"
                    loop = A.While(end.cond, loop.stmt)
                    for _ in replaced(owner, attr, items[:i] + [loop] + items[j + 1:]):
                        yield "goto loop -> while" + MAY


def statement_order(unit):
    """order of neighbouring statements that don't depend on each other"""
    own = own_names(unit.func)
    for owner, attr in list(blocks(unit.func)):
        items = getattr(owner, attr)
        for i in range(len(items) - 1):
            a, b = items[i], items[i + 1]
            if isinstance(a, A.Decl) or isinstance(b, A.Decl) or not independent(a, b, own):
                continue
            for _ in replaced(owner, attr, items[:i] + [b, a] + items[i + 2:]):
                yield f"swap statements {i + 1} and {i + 2}"


def statement_move(unit):
    """a statement several places earlier or later, past only statements it
    does not depend on"""
    own = own_names(unit.func)
    for owner, attr in list(blocks(unit.func)):
        items = getattr(owner, attr)
        for i, moved in enumerate(items):
            if isinstance(moved, (A.Decl, A.Return, A.Break, A.Continue, A.Label)):
                continue
            rest = items[:i] + items[i + 1:]
            for j, at in enumerate(rest + [None]):
                # neighbours are statement_order's; declarations stay first
                if abs(j - i) <= 1 or isinstance(at, A.Decl):
                    continue
                crossed = items[i + 1:j + 1] if j > i else items[j:i]
                if not all(independent(moved, other, own) for other in crossed):
                    continue
                for _ in replaced(owner, attr, rest[:j] + [moved] + rest[j:]):
                    yield f"move statement {i + 1} to {j + 1}"


def call_arguments(unit):
    """an argument m2c missed (a register that already held it), or one too many"""
    calls = [n for n, _, _ in walk(unit.func.body) if isinstance(n, A.FuncCall)
             and getattr(n.name, "name", "") != "__asm__"]
    names = [p.name for p in params_of(unit.func)] + [d.name for d in locals_of(unit.func)]
    for call in calls:
        old, undo = call.args, unprototype(call, unit)
        given = list(old.exprs) if old else []
        for extra in [A.ID(n) for n in names] + [A.Constant("int", "0")]:
            call.args = A.ExprList(given + [extra])
            yield f"one more argument ({unit.generator.visit(extra)}) to {unit.generator.visit(call.name)}"
        if given:
            call.args = A.ExprList(given[:-1]) if len(given) > 1 else None
            yield f"one argument less to {unit.generator.visit(call.name)}"
        call.args = old
        undo()


def unprototype(call, unit):
    """Drop the parameter list of what `call` calls; returns the undo."""
    if isinstance(call.name, A.ID):
        for e in unit.ast.ext:
            if isinstance(e, A.Decl) and e.name == call.name.name and isinstance(e.type, A.FuncDecl):
                old = e.type.args
                e.type.args = None
                return lambda: setattr(e.type, "args", old)
        return lambda: None
    found = [n for n, _, _ in walk(call.name) if isinstance(n, A.FuncDecl)]
    if not found:
        return lambda: None
    old = found[0].args
    found[0].args = None
    return lambda: setattr(found[0], "args", old)


def inline_temp(unit):
    """drop a temporary: put its value where it is used"""
    func = unit.func
    for d in locals_of(func):
        sets = [(n, p, s) for n, p, s in walk(func.body) if isinstance(n, A.Assignment)
                and isinstance(n.lvalue, A.ID) and n.lvalue.name == d.name]
        if len(sets) != 1 or sets[0][0].op != "=":
            continue
        assignment, parent, slot = sets[0]
        m = re.fullmatch(r"(\w+)\[(\d+)\]", slot or "")
        # putting `x + 1` where x is read, inside itself, would make a loop of the tree
        if not m or d.name in names_in(assignment.rvalue):
            continue
        uses = [(n, p, s) for n, p, s in walk(func.body) if isinstance(n, A.ID) and n.name == d.name
                and n is not assignment.lvalue
                # a member can have the local's name
                and not (isinstance(p, A.StructRef) and s == "field")]
        if not uses:
            continue
        for group in [uses] + ([[u] for u in uses] if 1 < len(uses) <= 4 else []):
            for _, p, s in group:
                put(p, s, assignment.rvalue)
            every = len(group) == len(uses)
            if every:
                items = getattr(parent, m.group(1))
                declarations = func.body.block_items
                setattr(parent, m.group(1), [x for x in items if x is not assignment])
                func.body.block_items = [x for x in func.body.block_items if x is not d]
            yield f"inline {d.name}" + ("" if every else " at one use")
            if every:
                func.body.block_items = declarations
                setattr(parent, m.group(1), items)
            for n, p, s in group:
                put(p, s, n)


def advance_pointer(unit):
    """p = &D[i] (or D + i) as p = D; p += i;"""
    def split(value):
        if isinstance(value, A.UnaryOp) and value.op == "&" and isinstance(value.expr, A.ArrayRef):
            return value.expr.name, value.expr.subscript
        if isinstance(value, A.BinaryOp) and value.op == "+" and isinstance(value.left, (A.ID, A.StructRef)):
            return value.left, value.right
        return None

    func = unit.func
    for d in locals_of(func):
        parts = split(d.init) if isinstance(d.type, A.PtrDecl) and d.init is not None else None
        if not parts:
            continue
        items = func.body.block_items
        count = len(locals_of(func))
        old = d.init
        d.init = parts[0]
        step = A.Assignment("+=", A.ID(d.name), parts[1])
        for at in sorted({count, items.index(d) + 1}):
            func.body.block_items = items[:at] + [step] + items[at:]
            # the step goes after the later declarations: one of them may read the
            # pointer, or change what the step reads
            unsafe = d.name in names_in(parts[1]) or any(
                x.init is not None and (contains(x.init, A.FuncCall) or d.name in names_in(x.init)
                                        or x.name in names_in(parts[1])) for x in items[items.index(d) + 1:at])
            yield f"advance {d.name}" + (MAY if unsafe else "")
        func.body.block_items = items
        d.init = old
    for owner, attr in list(blocks(func)):
        items = getattr(owner, attr)
        for i, node in enumerate(items):
            if isinstance(node, A.Assignment) and node.op == "=" and isinstance(node.lvalue, A.ID) and split(node.rvalue):
                base, index = split(node.rvalue)
                setattr(owner, attr, items[:i] + [A.Assignment("=", node.lvalue, base),
                                                  A.Assignment("+=", node.lvalue, index)] + items[i + 1:])
                yield f"advance {node.lvalue.name}" + (MAY if node.lvalue.name in names_in(index) else "")
                setattr(owner, attr, items)


SIMPLE = (A.Assignment, A.FuncCall, A.UnaryOp)


def init_place(unit):
    """where a local gets its value: in its declaration, or in a statement among
    the first ones"""
    func = unit.func
    items = func.body.block_items or []
    count = len(locals_of(func))
    if not all(isinstance(d, A.Decl) for d in items[:count]):
        return
    decls, rest = items[:count], items[count:]
    body = list(itertools.takewhile(lambda x: isinstance(x, SIMPLE), rest[:8]))
    own = own_names(func)

    def crosses(assignment, crossed):
        """MAY if the value is not the same with `crossed` done first."""
        return "" if all(independent(assignment, other, own) for other in crossed) else MAY

    def as_statement(d):
        return A.Assignment("=", A.ID(d.name), d.init)

    for i, d in enumerate(decls):
        if d.init is None or isinstance(d.init, A.InitList) or isinstance(d.type, A.ArrayDecl) or "static" in d.storage \
                or "const" in d.quals:
            continue
        later = [x for x in decls[i + 1:] if x.init is not None]
        if any(d.name in names_in(x.init) for x in later):
            continue
        assignment = as_statement(d)
        value, d.init = d.init, None
        for p in range(len(body) + 1):
            if p and d.name in names_in(body[p - 1]):
                break
            func.body.block_items = decls + rest[:p] + [assignment] + rest[p:]
            yield f"give {d.name} its value in statement {p + 1}" + crosses(
                assignment, [as_statement(x) for x in later] + body[:p])
        func.body.block_items = items
        d.init = value
    by_name = {d.name: (i, d) for i, d in enumerate(decls)}
    for j, statement in enumerate(body):
        if not isinstance(statement, A.Assignment) or statement.op != "=" or not isinstance(statement.lvalue, A.ID):
            continue
        i, d = by_name.get(statement.lvalue.name, (0, None))
        if d is None or d.init is not None:
            continue
        later = [x for x in decls[i + 1:] if x.init is not None]
        if any(d.name in names_in(x) for x in body[:j] + [x.init for x in later]):
            continue
        d.init = statement.rvalue
        func.body.block_items = decls + rest[:j] + rest[j + 1:]
        yield f"give {d.name} its value in its declaration" + crosses(
            statement, [as_statement(x) for x in later] + body[:j])
        func.body.block_items = items
        d.init = None


def add_temp(unit):
    """a temporary for a repeated or nested expression"""
    func = unit.func
    seen = {}
    for owner, attr in blocks(func):
        for i, statement in enumerate(getattr(owner, attr)):
            if isinstance(statement, (A.Decl, A.Label)):
                continue
            targets = {id(n.lvalue) for n, _, _ in walk(statement) if isinstance(n, A.Assignment)}
            for node, parent, slot in walk(statement):
                memory = isinstance(node, A.UnaryOp) and node.op == "*" or isinstance(node, (A.ArrayRef, A.StructRef))
                pointer = isinstance(node, A.Cast) and isinstance(node.expr, A.BinaryOp)
                if parent is None or id(node) in targets or not (memory or pointer or isinstance(node, A.BinaryOp)):
                    continue
                if isinstance(node, A.BinaryOp) and node.op not in ("+", "-", "*", "&", "<<", ">>"):
                    continue
                text = unit.generator.visit(node)
                seen.setdefault(text, (node, owner, attr, i, []))[4].append((node, parent, slot))
    for text, (node, owner, attr, first, uses) in list(seen.items())[:40]:
        kinds = ["s32", "u16", "s16", "u8"]
        if isinstance(node, A.Cast):
            kinds = [None]
        for kind in kinds:
            name = "temp_new"
            if kind is None:
                t = copy.deepcopy(node.to_type.type)
                spot = t
                while not isinstance(spot, A.TypeDecl):
                    spot = spot.type
                spot.declname = name
            else:
                t = A.TypeDecl(name, [], None, A.IdentifierType([kind]))
            declaration = declare(name, t)
            items = getattr(owner, attr)
            body = func.body.block_items
            for n, p, s in uses:
                put(p, s, A.ID(name))
            setattr(owner, attr, getattr(owner, attr)[:first] + [A.Assignment("=", A.ID(name), node)]
                    + getattr(owner, attr)[first:])
            holder = func.body.block_items
            count = len(locals_of(func))
            func.body.block_items = holder[:count] + [declaration] + holder[count:]
            yield f"{kind or 'pointer'} temporary for {text}"
            func.body.block_items = body
            setattr(owner, attr, items)
            for n, p, s in uses:
                put(p, s, n)


def casts(unit):
    """drop or change an integer cast"""
    for node, parent, slot in list(walk(unit.func.body)):
        if not isinstance(node, A.Cast):
            continue
        t = node.to_type.type
        if isinstance(t, A.TypeDecl) and isinstance(t.type, A.IdentifierType) and t.type.names[0] in WIDE:
            old = t.type.names
            yield from (f"drop ({old[0]}) cast" for _ in swapped(parent, slot, node, node.expr))
            for new in INTS:
                if [new] != old:
                    t.type.names = [new]
                    yield f"cast ({old[0]}) -> ({new})"
            t.type.names = old
        elif isinstance(t, A.PtrDecl) and isinstance(t.type, A.TypeDecl) and isinstance(t.type.type, A.IdentifierType):
            old = t.type.type.names
            if old[0] in INTS:
                # the signedness of what is loaded
                other = {"s": "u", "u": "s"}[old[0][0]] + old[0][1:]
                t.type.type.names = [other]
                yield f"load as {other} instead of {old[0]}"
                t.type.type.names = old


def increments(unit):
    """x += 1, x++, x = x + 1"""
    for node, parent, slot in list(walk(unit.func.body)):
        if isinstance(node, A.Assignment) and node.op in ("+=", "-="):
            plain = A.Assignment("=", node.lvalue, A.BinaryOp(node.op[0], node.lvalue, node.rvalue))
            yield from (f"x {node.op} y -> x = x {node.op[0]} y" for _ in swapped(parent, slot, node, plain))
            if isinstance(node.rvalue, A.Constant) and node.rvalue.value == "1":
                op = "p" + node.op[0] * 2
                yield from ("x += 1 -> x++" for _ in swapped(parent, slot, node, A.UnaryOp(op, node.lvalue)))
        elif isinstance(node, A.Assignment) and node.op == "=" and isinstance(node.rvalue, A.BinaryOp) \
                and node.rvalue.op in ("+", "-", "|", "&") \
                and unit.generator.visit(node.rvalue.left) == unit.generator.visit(node.lvalue):
            short = A.Assignment(node.rvalue.op + "=", node.lvalue, node.rvalue.right)
            yield from (f"x = x {node.rvalue.op} y -> x {node.rvalue.op}= y" for _ in swapped(parent, slot, node, short))


def global_array(unit):
    """a global as an array: absolute instead of $gp-relative or folded"""
    for d in externs(unit):
        if not isinstance(d.type, (A.TypeDecl, A.PtrDecl)):
            continue
        old = d.type
        uses = [(n, p, s) for n, p, s in walk(unit.func.body) if isinstance(n, A.ID) and n.name == d.name]
        d.type = A.ArrayDecl(old, None, [])
        for n, p, s in uses:
            put(p, s, A.ArrayRef(n, A.Constant("int", "0")))
        yield f"{d.name} as an array"
        for n, p, s in uses:
            put(p, s, n)
        d.type = old


def volatile(unit):
    """volatile data: every access stays"""
    for d in externs(unit):
        if isinstance(d.type, A.TypeDecl):
            old = d.type.quals
            d.type.quals = old + ["volatile"]
            yield f"volatile {d.name}"
            d.type.quals = old


def words_of(unit):
    """(name, declaration) of every 4-byte field and scalar global the file declares."""
    for e in unit.ast.ext[:unit.index]:
        for node, _, _ in walk(e):
            if isinstance(node, (A.Struct, A.Union)):
                for d in node.decls or []:
                    if isinstance(d, A.Decl):
                        yield f"{node.name or getattr(e, 'name', None) or 'struct'}.{d.name}", d
    for d in externs(unit):
        yield d.name, d


def word_type(unit):
    """a field or global as a pointer, an integer or a float: which loads and stores may pass each other"""
    def word(d):
        t = d.type.type if isinstance(d.type, A.ArrayDecl) else d.type
        if isinstance(t, A.PtrDecl):
            return "pointer"
        if isinstance(t, A.TypeDecl) and isinstance(t.type, A.IdentifierType) and t.type.names[0] in ("s32", "u32", "f32"):
            return t.type.names[0]
        return None

    for name, d in words_of(unit):
        kind = word(d)
        if not kind:
            continue
        owner = d.type if isinstance(d.type, A.ArrayDecl) else d
        old = owner.type
        declname = d.name
        for new in ("s32", "pointer", "f32"):
            if new == kind or (kind == "u32" and new == "s32"):
                continue
            owner.type = A.TypeDecl(declname, [], None, A.IdentifierType(["void" if new == "pointer" else new]))
            if new == "pointer":
                owner.type = A.PtrDecl([], owner.type)
            yield f"{name}: {kind} -> {new}" + (MAY if "f32" in (new, kind) else "")
        owner.type = old


def const_data(unit):
    """extern const: a load from it does not wait for stores"""
    for d in externs(unit):
        t = d.type
        while isinstance(t, A.ArrayDecl):
            t = t.type
        old = t.quals
        if "const" in old:
            continue
        t.quals = old + ["const"]
        yield f"const {d.name}"
        t.quals = old


def switch_form(unit):
    """an if/else-if chain on one value as a switch"""
    for node, parent, slot in list(walk(unit.func.body)):
        cases, subject, rest = [], None, node
        while isinstance(rest, A.If) and isinstance(rest.cond, A.BinaryOp) and rest.cond.op == "==" \
                and isinstance(rest.cond.right, A.Constant):
            text = unit.generator.visit(rest.cond.left)
            if subject not in (None, text):
                break
            subject, value = text, rest.cond.left
            cases.append(A.Case(rest.cond.right, block(rest.iftrue) + [A.Break()]))
            rest = rest.iffalse
        if len(cases) >= 2:
            if rest is not None:
                cases.append(A.Default(block(rest) + [A.Break()]))
            # a break in an arm would now leave the switch, not the loop around it
            may = MAY if contains(node, A.Break) else ""
            yield from ("if chain -> switch" + may
                        for _ in swapped(parent, slot, node, A.Switch(value, A.Compound(cases))))


def empty_loop(unit):
    """do { } while (0): emits nothing, but moves where the compiler thinks a
    value is first and last used, which decides registers"""
    zero = A.Constant("int", "0")
    for owner, attr in list(blocks(unit.func)):
        items = getattr(owner, attr)
        for i, statement in enumerate(items):
            if isinstance(statement, A.Decl):
                continue
            for _ in replaced(owner, attr, items[:i] + [A.DoWhile(zero, A.Compound([]))] + items[i:]):
                yield "empty do-while before a statement"
            if isinstance(statement, (A.Assignment, A.FuncCall, A.UnaryOp, A.If)):
                loop = A.DoWhile(zero, A.Compound([statement]))
                for _ in replaced(owner, attr, items[:i] + [loop] + items[i + 1:]):
                    may = MAY if contains(statement, (A.Break, A.Continue)) else ""
                    yield "statement inside do-while" + may


# --- floats ----------------------------------------------------------------------
# Most of what resists has floats: which register gets which operand follows the
# order of the loads, and one double creeping in changes everything.

FLOAT = A.TypeDecl(None, [], None, A.IdentifierType(["f32"]))


def float_type(t):
    while isinstance(t, (A.PtrDecl, A.ArrayDecl)):
        t = t.type
    return isinstance(t, A.TypeDecl) and isinstance(t.type, A.IdentifierType) and t.type.names[0] == "f32"


def float_loads(unit, node, parent=None, slot=None):
    """(node, parent, slot) of the f32 reads of memory under `node`, in source
    order, leaving out what is stored to."""
    globals_ = {d.name for d in externs(unit) if isinstance(d.type, A.TypeDecl) and float_type(d.type)}
    stored = {id(n.lvalue) for n, _, _ in walk(node) if isinstance(n, A.Assignment) and n.op == "="}
    for n, p, s in walk(node, parent, slot):
        if id(n) in stored:
            continue
        if isinstance(n, A.UnaryOp) and n.op == "*" and isinstance(n.expr, A.Cast) \
                and isinstance(n.expr.to_type.type, A.PtrDecl) and float_type(n.expr.to_type.type) \
                or isinstance(n, A.ID) and n.name in globals_ and s != "name":
            yield n, p, s


def load_orders(count):
    """Orders to try the loads in: all of a few, the likely ones of many."""
    if count <= 4:
        return list(itertools.permutations(range(count)))
    every = list(range(count))
    return [tuple(x) for x in (every, every[::-1], every[0::2] + every[1::2], every[1::2] + every[0::2])]


def load_temps(unit):
    """float operands read into temporaries, in a chosen order"""
    func = unit.func
    for owner, attr in list(blocks(func)):
        items = getattr(owner, attr)
        for first in range(len(items)):
            for length in (1, 2, 3):
                run = items[first:first + length]
                if len(run) < length or not all(isinstance(x, (A.Assignment, A.FuncCall, A.Return)) for x in run):
                    break
                found = {}
                for i, statement in enumerate(run):
                    for n, p, s in float_loads(unit, statement, items, f"{attr}[{first + i}]"):
                        found.setdefault(unit.generator.visit(n), []).append((n, p, s))
                if not (1 if length == 1 else 2) <= len(found) <= 6:
                    continue
                loads = list(found.values())
                for order in load_orders(len(loads)):
                    names = [f"temp_f_{k}" for k in range(len(order))]
                    reads = [A.Assignment("=", A.ID(name), loads[k][0][0]) for name, k in zip(names, order)]
                    for name, k in zip(names, order):
                        for _, p, s in loads[k]:
                            if p is not items:
                                put(p, s, A.ID(name))
                    setattr(owner, attr, items[:first] + reads + items[first:])
                    body = func.body.block_items
                    holder = getattr(func.body, "block_items")
                    count = len(locals_of(func))
                    decls = [declare(n, A.TypeDecl(n, [], None, A.IdentifierType(["f32"]))) for n in names]
                    func.body.block_items = holder[:count] + decls + holder[count:]
                    yield f"load {len(order)} floats first, statements {first + 1}+{length}, order {order}"
                    func.body.block_items = body
                    setattr(owner, attr, items)
                    for load in loads:
                        for n, p, s in load:
                            if p is not items:
                                put(p, s, n)


def float_constants(unit):
    """1.0f against 1.0: a double constant makes the arithmetic double"""
    found = [n for n, _, _ in walk(unit.func.body) if isinstance(n, A.Constant) and n.type in ("float", "double")]
    for group in ([found] if len(found) > 1 else []) + [[n] for n in found]:
        old = [n.value for n in group]
        for n in group:
            n.value = n.value.rstrip("fF") if n.value[-1] in "fF" else n.value + "f"
        yield f"float constants {old[0]}" + ("" if len(group) == 1 else " and the rest") + ": f suffix flipped"
        for n, value in zip(group, old):
            n.value = value


def float_casts(unit):
    """(f32) casts m2c adds, and the double a value may really be"""
    for node, parent, slot in list(walk(unit.func.body)):
        if isinstance(node, A.Cast) and isinstance(node.to_type.type, A.TypeDecl) and float_type(node.to_type.type):
            yield from ("drop (f32) cast" for _ in swapped(parent, slot, node, node.expr))
    for d in locals_of(unit.func) + params_of(unit.func):
        kind = d.type.type if isinstance(d.type, A.TypeDecl) else None
        if isinstance(kind, A.IdentifierType) and kind.names in (["f32"], ["s32"]):
            old = kind.names
            kind.names = ["s32"] if old == ["f32"] else ["f32"]
            yield f"{d.name}: {old[0]} -> {kind.names[0]}"
            kind.names = old


# --- repairing constants from the difference ------------------------------------

def wrong_constants(ours, theirs):
    """{number in our code: the disc's in its place}, from the instructions that
    differ only in an offset, immediate or shift amount."""
    def key(w):
        if w >> 26:                                 # opcode and registers
            return w >> 16
        return w & 0xFFFFF83F if w & 0x3F in (0, 2, 3, 0x38, 0x3A, 0x3B, 0x3C, 0x3E, 0x3F) else w

    found = []
    matcher = difflib.SequenceMatcher(a=[key(w) for w in ours], b=[key(w) for w in theirs], autojunk=False)
    for i, j, n in matcher.get_matching_blocks():
        for a, b in zip(ours[i:i + n], theirs[j:j + n]):
            if a == b or a >> 26 in (1, 2, 3, 4, 5, 6, 7, 0x14, 0x15):
                continue                            # branches and jumps keep theirs
            if not a >> 26:
                x, y = (a >> 6) & 31, (b >> 6) & 31
            else:
                x, y = ((w & 0xFFFF) - 0x10000 if w & 0x8000 else w & 0xFFFF for w in (a, b))
            if (x, y) not in found:
                found.append((x, y))
    return found


def repair_constants(unit, wrong):
    """a number that the difference says is another one"""
    constants = [n for n, _, _ in walk(unit.func.body) if isinstance(n, A.Constant) and n.type == "int"]
    for x, y in wrong[:12]:
        # as written, negated after a minus sign, or counted in elements
        for scale in (1, -1, 2, 4):
            if x % scale or y % scale:
                continue
            sites = [n for n in constants if constant_value(n) == x // scale]
            for group in ([sites] if len(sites) > 1 else []) + [[n] for n in sites[:8]]:
                old = [n.value for n in group]
                for n in group:
                    n.value = hex(y // scale)
                yield f"constant {x // scale} -> {y // scale}" + ("" if len(group) == 1 else " everywhere")
                for n, value in zip(group, old):
                    n.value = value


def constant_value(node):
    try:
        return int(node.value.rstrip("uUlL"), 0)
    except ValueError:
        return None


LEVERS = [advance_pointer, call_through_word, tail_return, no_tail_call, byte_offsets, missing_params, fixed_address, deref_int, call_types, decl_order, register, local_type, param_type, global_type, pointer_param, return_type, operand_order,
          compare_form, if_else, early_exit, loop_form, statement_order, inline_temp, add_temp, casts, increments,
          global_array, word_type, const_data, switch_form, volatile, call_arguments, statement_move, init_place, empty_loop,
          float_constants, float_casts, load_temps]

UNSAFE = {byte_offsets, missing_params, deref_int, local_type, param_type, global_type, pointer_param, inline_temp,
          add_temp, casts, call_arguments, float_constants, float_casts, load_temps, repair_constants}


_reported = set()


def variants(unit, g):
    """(lever, description, source, g) for every single change."""
    yield "gp", f"-G{0 if g else 8}", unit.render(), 0 if g else 8
    for lever in LEVERS:
        try:
            for description in lever(unit):
                if SAFE and (lever in UNSAFE or description.endswith(MAY)):
                    continue
                yield lever.__name__, description + (MAY if lever in UNSAFE else ""), unit.render(), g
        except (AttributeError, AssertionError, TypeError, ValueError, KeyError, IndexError) as e:
            # a shape this lever didn't expect (the unit is parsed afresh for each base)
            if lever not in _reported:
                _reported.add(lever)
                print(f"lever {lever.__name__} failed on {unit.name}: {e!r}", file=sys.stderr)


class Search:
    """Beam search over single levers."""

    def __init__(self, engine, name, texts, g=None, rounds=3, keep=4, limit=4000, climb=12):
        self.engine, self.name, self.limit, self.climb = engine, name, limit, climb
        self.g = core.gp_limit(texts[0]) if g is None else g
        self.rounds, self.keep = rounds, keep
        self.tried = 0
        self.best = None        # (score, chain, source, g)
        self.seen = set()
        # (source, g) -> (our code, the disc's), to find numbers to repair in;
        # worked out only for what is taken further, as it is slow
        self.code = {}
        start = []
        for text in texts:
            result = engine.evaluate(text, [name], self.g)[name]
            self.code[text, self.g] = result.ours, result.theirs
            start.append((result.score, (), text, self.g))
        start.sort(key=lambda c: c[0])
        self.base = start[0][0]
        self.best = start[0]
        # a draft that doesn't compile may be one lever away from doing so
        self.start = [c for c in start if c[0] < core.FAILED][:keep] or start[:1]

    def jobs(self, beam):
        for score, chain, text, g in beam:
            try:
                unit = Unit(text, self.name)
            except Exception:       # noqa: B902 - pycparser can't read every draft
                continue
            ours, theirs = self.code.get((text, g), ((), ()))
            wrong = wrong_constants(ours, theirs) if ours else []
            repairs = (("repair_constants", d + MAY, unit.render(), g) for d in repair_constants(unit, wrong)
                       if not SAFE)
            for lever, description, new, new_g in itertools.chain(repairs, variants(unit, g)):
                if (new, new_g) in self.seen:
                    continue
                self.seen.add((new, new_g))
                if self.tried >= self.limit:
                    return
                self.tried += 1
                yield (chain + ((lever, description),), new, new_g), new, [self.name], new_g

    def run(self):
        beam = self.start
        for done in itertools.count():
            if done >= self.rounds:
                # a big function is wrong in several places at once: past the
                # beam's depth, keep climbing while each step still gains
                if not climbing or done >= self.climb:
                    break
                beam = [self.best]
            if not beam or self.best[0] == 0:
                break
            climbing = False
            found = []
            digests = {}
            # generated first, then compiled: the engine runs them side by side
            stream = self.engine.stream(self.jobs(beam))
            for (chain, text, g), result in stream:
                if result.score >= core.FAILED:
                    continue
                key = tuple(result.ours)
                entry = (result.score, chain, text, g)
                if result.score < beam[-1][0]:      # it may be taken further
                    self.code[text, g] = result.ours, result.theirs
                # one representative of each piece of code, the shortest chain
                if key not in digests or (len(chain), chain) < (len(digests[key][1]), digests[key][1]):
                    digests[key] = entry
            found = sorted(digests.values(), key=lambda c: (c[0], len(c[1]), c[1]))
            if not found:
                break
            if found[0][0] < self.best[0]:
                self.best = found[0]
                climbing = True
            beam = found[:self.keep]
        return self.best


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("binary", choices=list(core.BY_NAME))
    ap.add_argument("func")
    ap.add_argument("--source")
    ap.add_argument("--rounds", type=int, default=3)
    ap.add_argument("--keep", type=int, default=4)
    ap.add_argument("-j", type=int)
    ap.add_argument("--safe", action="store_true", help="only rewrites that cannot change what the C does")
    args = ap.parse_args()
    global SAFE
    SAFE = args.safe

    if not core.can_compile():
        path = Path(args.source) if args.source else core.source_of(args.binary, args.func)
        argv = [str(path.resolve().relative_to(core.ROOT)) if a == args.source else a for a in sys.argv[1:]]
        remote.forward("tools/fast/levers.py", argv, [path], fetch=[f"build/levers/{args.binary}/{args.func}.c"])

    import time
    start = time.time()
    path = Path(args.source) if args.source else core.source_of(args.binary, args.func)
    text = path.read_text()
    with core.Engine(core.Binary(args.binary), args.j) as engine:
        search = Search(engine, args.func, [text], rounds=args.rounds, keep=args.keep)
        score, chain, best, g = search.run()
        print(f"RESULT {'ZERO' if score == 0 else 'BETTER' if score < search.base else 'NONE'} {args.binary} "
              f"{args.func} base={search.base} best={score} tried={search.tried} "
              f"seconds={time.time() - start:.1f}")
        for lever, description in chain:
            print(f"  {lever}: {description}")
        if not chain:
            return
        unsafe = sum(description.endswith(MAY) for _, description in chain)
        if unsafe and score:
            print(f"WARNING: {unsafe} of these {len(chain)} rewrites may change behaviour, and the bytes do not "
                  "match yet: check them against the disassembly before keeping the C")
        out = core.ROOT / f"build/levers/{args.binary}/{args.func}.c"
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(csource.with_marker(csource.clean(best), g))
        print(f"--- {out.relative_to(core.ROOT)}")
        print("\n".join(difflib.unified_diff(csource.clean(Unit(text, args.func).render()).splitlines(),
                                             csource.clean(best).splitlines(), "before", "after", lineterm="")))
        if score:
            print("--- what still differs")
            core.show_diff(engine.evaluate(best, [args.func], g)[args.func])


if __name__ == "__main__":
    main()
