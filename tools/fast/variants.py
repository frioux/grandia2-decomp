#!/usr/bin/env python3
"""Search the alternatives you mark in the C: every spelling and statement order.

    variants.py <binary> <func> [--source file.c] [--limit N] [--minutes N] [-j N]

The C comes from parked/<binary>/<func>.c (or --source). Mark what you are
unsure of; the markers are comments on lines of their own:

    //{                 alternatives: one of these blocks is used
    x = p->a + 1;
    //|
    x = 1 + p->a;
    //|                 (an empty block is an alternative too)
    //}

    //P                 these statements, in whatever order matches
    a = 0;
    if (b) {
        c = 1;
    }
    d = 2;
    //E

There can be any number of each; they may not nest, except that //{ } groups
may stand inside a //P block (they then move as one statement). A statement is
one line, or several up to where its braces and parentheses close.

Every combination is compiled and scored if there are at most --limit of them;
otherwise a hill climb over single changes runs until --minutes. Prints the
score and the winning choices, and writes the resolved C to
build/variants/<binary>/<func>.c.
"""

import argparse
import itertools
import math
import random
import re
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import core  # noqa: E402
import remote  # noqa: E402

GROUP = re.compile(r"^[ \t]*//\{[^\n]*\n(.*?)^[ \t]*//\}[^\n]*\n", re.M | re.S)
ORDER = re.compile(r"^[ \t]*//P[^\n]*\n(.*?)^[ \t]*//E[^\n]*\n", re.M | re.S)
BAR = re.compile(r"^[ \t]*//\|[^\n]*\n", re.M)


def statements(block, groups):
    """The units of a //P block: lines joined until brackets close."""
    units, current, depth = [], "", 0
    lines = block.splitlines(True)
    for i, line in enumerate(lines):
        current += line
        code = re.sub(r"//.*|\"(\\.|[^\"])*\"|'(\\.|[^'])*'", "", line)
        depth += sum(code.count(c) for c in "({[") - sum(code.count(c) for c in ")}]")
        following = next((x.strip() for x in lines[i + 1:] if x.strip()), "")
        ends = code.strip().endswith((";", "}")) or "\0" in code
        if depth <= 0 and ends and not following.startswith("else"):
            units.append(current)
            current, depth = "", 0
    if current.strip():
        units.append(current)
    return units


class Template:
    def __init__(self, text):
        self.groups = []        # each a list of alternative texts

        def take(match):
            self.groups.append(BAR.split(match.group(1)))
            return f"\0{len(self.groups) - 1}\0;\n"

        text = GROUP.sub(take, text)
        self.blocks = []        # each a list of statements

        def cut(match):
            self.blocks.append(statements(match.group(1), self.groups))
            return f"\1{len(self.blocks) - 1}\1"

        self.text = ORDER.sub(cut, text)
        if re.search(r"^[ \t]*//([{}|PE])", self.text, re.M):
            sys.exit("unbalanced or nested //{ //| //} or //P //E markers")

    def size(self):
        return math.prod(len(g) for g in self.groups) * math.prod(math.factorial(len(b)) for b in self.blocks)

    def build(self, choice, orders):
        text = re.sub("\1(\\d+)\1", lambda m: "".join(
            self.blocks[int(m.group(1))][i] for i in orders[int(m.group(1))]), self.text)
        return re.sub("\0(\\d+)\0;\n", lambda m: self.groups[int(m.group(1))][choice[int(m.group(1))]], text)

    def start(self):
        return tuple(0 for _ in self.groups), tuple(tuple(range(len(b))) for b in self.blocks)

    def every(self):
        for choice in itertools.product(*[range(len(g)) for g in self.groups]):
            for orders in itertools.product(*[itertools.permutations(range(len(b))) for b in self.blocks]):
                yield choice, orders

    def neighbours(self, choice, orders):
        """One choice changed, one statement moved, or two swapped."""
        for g, group in enumerate(self.groups):
            for i in range(len(group)):
                if i != choice[g]:
                    yield choice[:g] + (i,) + choice[g + 1:], orders
        for b, order in enumerate(orders):
            n = len(order)
            for i, j in itertools.permutations(range(n), 2):
                moved = list(order)
                moved.insert(j, moved.pop(i))
                yield choice, orders[:b] + (tuple(moved),) + orders[b + 1:]
                if j > i + 1:
                    swapped = list(order)
                    swapped[i], swapped[j] = swapped[j], swapped[i]
                    yield choice, orders[:b] + (tuple(swapped),) + orders[b + 1:]

    def shuffled(self, state, rng):
        for _ in range(3):
            options = list(self.neighbours(*state))
            state = rng.choice(options)
        return state


def search(engine, template, func, limit, minutes):
    """(score, state, tried)."""
    g = core.gp_limit(template.text)
    seen = set()
    best = (core.FAILED + 1, template.start())
    deadline = time.time() + minutes * 60

    def score(states):
        def jobs():
            for state in states:
                if time.time() > deadline:
                    return
                if state not in seen:
                    seen.add(state)
                    yield state, template.build(*state), [func], g
        found = []
        for state, result in engine.stream(jobs()):
            found.append((result.score, state))
            if result.score == 0:
                break
        return sorted(found)

    if template.size() <= limit:
        found = score(template.every())
        return (*found[0], len(seen))
    rng = random.Random(0)
    current = score([template.start()])[0]
    best = current
    while best[0] and time.time() < deadline:
        found = score(template.neighbours(*current[1]))
        if found and found[0][0] <= current[0]:
            current = rng.choice([f for f in found if f[0] == found[0][0]])
        else:       # stuck: perturb the best so far
            state = template.shuffled(best[1], rng)
            seen.discard(state)
            found = score([state])
            if not found:       # out of time
                break
            current = found[0]
        best = min(best, current)
    return (*best, len(seen))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("binary", choices=list(core.BY_NAME))
    ap.add_argument("func")
    ap.add_argument("--source")
    ap.add_argument("--limit", type=int, default=20000)
    ap.add_argument("--minutes", type=float, default=3)
    ap.add_argument("-j", type=int)
    args = ap.parse_args()
    path = Path(args.source) if args.source else core.source_of(args.binary, args.func)

    if not core.can_compile():
        argv = [str(path.resolve().relative_to(core.ROOT)) if a == args.source else a for a in sys.argv[1:]]
        remote.forward("tools/fast/variants.py", argv, [path], fetch=[f"build/variants/{args.binary}/{args.func}.c"])

    template = Template(path.read_text())
    if not template.groups and not template.blocks:
        sys.exit(f"{path}: nothing marked (see --help)")
    start = time.time()
    with core.Engine(core.Binary(args.binary), args.j) as engine:
        score, state, tried = search(engine, template, args.func, args.limit, args.minutes)
        out = core.ROOT / f"build/variants/{args.binary}/{args.func}.c"
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(template.build(*state))
        seconds = time.time() - start
        print(f"RESULT {'ZERO' if score == 0 else 'BEST'} {args.binary} {args.func} score={score} "
              f"tried={tried} of {template.size()} in {seconds:.1f}s")
        for i, choice in enumerate(state[0]):
            print(f"--- alternative {i + 1}: {choice + 1} of {len(template.groups[i])}")
            print(template.groups[i][choice], end="")
        for i, order in enumerate(state[1]):
            print(f"--- order {i + 1}: {','.join(str(n + 1) for n in order)}")
        print(f"--- {out.relative_to(core.ROOT)}")
        if score:
            result = engine.evaluate(out.read_text(), [args.func])[args.func]
            for note in result.notes:
                print(note)
            if score < core.FAILED:
                core.show_diff(result)


if __name__ == "__main__":
    main()
