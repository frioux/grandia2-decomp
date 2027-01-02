# Levers: what closes a mismatch with this compiler

Measured with ee-gcc 2.9-ee-991111-01 `-O2` on this code base. `tools/fast/levers.py`
tries all of them; this is what to try by hand, and in which order.

Some of its rewrites are not behaviour-preserving (another argument, another
width, a hoisted load): each such step is printed with `[may change behaviour]`.
At score 0 the bytes are the proof. A better score short of that is not: read
those steps against the disassembly before keeping the C.

## Files built without the first scheduling pass

Part of the original was compiled with `-fno-schedule-insns`. A file says so
with `#pragma nosched` on a line of its own (`tools/fast/g2cc.c` and the fast
tools read it). Signs: struct or array stores come in source order ahead of the
`lui`/`lw` of a function pointer; a register argument is set "one step early";
in a loop `p = p->next` goes through a temporary; a value is loaded later than
your C loads it. Seen so far in `BATTLE.BIN`'s sound requests and tree walks.
`tools/fast/sweep.py <bin> --nosched --redo` retries everything this way.

## Files assembled with the 1999 assembler

Some library code was assembled with the older `as` (`#pragma oldas`). Signs:
an `mflo` in front of a `jal` with a `nop` in its slot, or the `dsll32` of a
`dli` in front of a `jal`, where the default assembler moves it into the slot.

## The compiler

Everything is compiled with ee-gcc 2.9-ee-991111-01. It writes the two `nop`s
in front of a divide itself. The earlier build, 2.9-ee-991111, was the default
once, with `#pragma cc 991111-01` on the files that needed the later one (most
of libm); every file turned out to match with the later build, and 57 functions
of the game do not with the earlier one. `#pragma cc 991111` still selects the
earlier build for a file. Where `fabsf` is a call, the file needs
`#pragma nobuiltin`.

## A function followed within its padding

gcc's functions start on 8 bytes and `ee-as` pads an object's `.text`. Some
hand-written library routines start 4 past such a boundary, straight after the
function before them. That function's file says `/* unpadded text */` on a line
of its own (`g2cc` cuts `.text` at the end of the last function), and the piece
that follows, named by its address, is linked 4-aligned (the Makefile drops
splat's `.align 3` lines from it, as they count from the piece's start).

## What is never in a delay slot

ee-gcc 2.96's `as` (and sometimes gcc) puts into a branch's delay slot things
the original never had there. `fixups()` (`tools/fast/g2fix.h`, shared by the
build and the engine) leaves a `nop` in the slot instead, so none of this needs anything
in the source:

| Kept out | Evidence |
| --- | --- |
| float divides and square roots, which also get two `nop`s in front | none of the 442 on the disc is in a slot |
| ... and where the instruction before the divide could go into a call's slot, it does | `func_0013D898`: `add.s`, divide, `jal`, `mul.s` in the slot |
| `cvt.s.w`, `cvt.w.s`, `trunc.w.s`, after `mtc1` or not | none of the 2770 conversions on the disc is in a slot |
| `ei` | game code needs it; the only 3 of 48 in a slot are in Sony's library code (`libkernl`), which this rule would not match |
| the store of what a `cvt.w.s` just converted (`p->count = (s32)x;`) | none of the 31 on the disc that stand next to a branch is in its slot, and in two places the slot is empty |
| volatile loads and stores | the files that match with it; a library file marked `/* volatile in delay slots */` lets the assembler move them, and `ei` |

The same file adds the `nop` the original assembler put between an `mtc1` or
`mfc1` and a branch that reads the register moved, where gcc had filled the
branch's delay slot (as it does after a `c.cond.s`).

An instruction reading the register an `mtc1` just wrote is not moved into the
slot of the return.

A float instruction that gcc itself put in a slot is moved back in front of its
branch (not for a branch-likely, which annuls the slot).

gcc marks a volatile access with a commented `.set volatile`, so a hardware
register written just before a call needs only its `volatile` type: no `asm`
barrier. If something else was set up before the store (an argument), the
compiler's own filling already chose it.

`cvt.w.s` in the disassembly (shown as a `.word`) is not hand-written code:
it is what `(s32)value` assembles to on this CPU.

The interrupt-disable retry loop is three separate `__asm__` statements (`di`,
`sync.p`, `mfc0`), not one: the compiler counts them when it pads a short loop.

## Shapes that have mattered

- A recursive walk over siblings: `node = node->next; goto top;`, or
  `other = p->next; p = other;` with the first statement in
  `do { } while (0)`; a plain loop gets other registers.
- A call through a slot table declared `void` or returning `s32` changes which
  register the next pointer load uses.
- After `for (i = 0; i < 12; i++)`, a later comparison with `i` rather than 12.
- `a = b = c = 0.0f` stores with `swc1`; separate assignments with `sw zero`.
- A struct of four `u8` passed by value stays in a register if it is declared
  `__attribute__((aligned(4)))`.
- A `u32` given 0xFFFFFFFF is built with `lui`/`ori`; an `s32` given -1 with `li`.
- Two registers swapped between a pointer and a count: a `p++; p--;` pair
  changes allocation priority without emitting code.
- A flag function whose result sits in other registers: the permuter may
  repeat the test inside `do { } while (0)` (battle func_001481E0).

## Read the diff first

| What differs | Try |
| --- | --- |
| the same instructions in another order (stores, loads, argument setup) | swap neighbouring statements; m2c writes them in the order of the scheduled code, delay slots included |
| a value loaded into another register, or earlier than in your C, near the top of the function | split `T x = e;` into the declaration and a statement among the first ones, or join them (`init_place`) |
| `sll` by too much, `addiu` offsets 2 or 4 times too big | m2c added a byte offset to a typed pointer: `(T *)((u8 *)p + n)` |
| every argument register is one or two too low (`a0` against `a2`) | parameters nothing reads are missing: m2c's `arg2` is the third parameter, declare the ones before it |
| `jal` and a return on the disc, `j` from your C | the source returns the value: `return f();` in a non-void function (give `f` a non-void type). A statement `f();` in last position becomes `j` |
| `lui v0` then `lw v1, N(v0)` against the same with `v1, v1` | a constant address cast (`*(s32 **)0x246D88`) against a variable (`extern s32 *D_00246D88;`) |
| `%gp_rel` or a folded address where the disc has `lui`/`addiu` | declare the global as an array and use `D_x[0]`; or `-G0`/`-G8` |
| `lhu`/`lh`, `lbu`/`lb`, `andi` present or missing | signedness or width of the local, parameter or `extern` |
| `dereference of non-pointer` from a draft | `*(u8 *)(expression)` |
| a call through the slot tables schedules differently | declare the pointer as returning `s32` |

## Yield

FIELD.BIN outside 0x191000-0x199200: 435 matches from the sweep, 393 by levers
and 42 by the permuter. A function can need several levers; "alone" counts those
where one kind sufficed. No draft matched as written: the ones that did had been
taken already.

| Lever | Wins using it | Alone |
| --- | --- | --- |
| swap neighbouring statements | 145 | 131 |
| one more (or one fewer) argument to a call | about 90 | about 85 |
| constant address as a variable | 55 | 47 |
| inline a temporary | 41 | 34 |
| byte offsets on typed pointers | 20 | 12 |
| add the unused leading parameters | 13 | 10 |
| return the value of the call at the end | 13 | 12 |
| add a temporary | 12 | 7 |
| move a statement further than one place | about 9 | 2 |
| global as an array | 10 | 3 |
| `extern` signedness or width, parameter or local type | about 17 | about 9 |

Permuter: 663k-1.5M candidates a round, 1070-1575/s over 8 processes at load
22-38. Its matches mostly came within seconds, hence the short budgets in
`sweep.py`.

### Second round of tool work (FIELD outside 0x191000-0x1B0000 and 0x1F0000-0x212000)

Where the matches came from, most first:

| Source | What it did |
| --- | --- |
| `twins.py` | about 500 functions (38 KB) that are copies of matched ones. Run it after every batch of matches; `round.sh` does |
| drafts that see `cvt.w.s` | splat writes it as a `.word`, which m2c skipped, so no draft converted a float to int. Matching drafts went from 1 to 46 |
| drafts with prototypes, stack slots, bit casts | FIELD drafts that compile nowhere fell from over 300 to about 140 |
| levers | 2-3 per 300 near misses: they have been through everything already |

New levers: f32 operands read into temporaries in a chosen order, float
constants with and without the `f`, dropping `(f32)` casts, repairing the
constants the difference names, and further rounds while each still gains.

Where the sweep's time goes: making a candidate costs 0.2 ms of Python, and
compiling and scoring it 19 ms of wall time with the machine at load 56, nearly
all of it in starting and running `cc1` and `ee-as`. Faster candidate
generation would gain nothing.

Spend hand time on what m2c gets wrong (arguments, addresses, offsets,
parameters) and on statement order first.

Three that matched functions parked as "the disc keeps the upper half of an
address" or "keeps its tests apart":

- A global the disassembly shows as a plain constant (`(0x2471C0 >> 16)`) is
  still a symbol: declare it `extern` rather than `*(T **) 0x2471C0`, and gcc
  keeps the upper half in a register across the function as the disc does.
- Read a global again at each use; a local copy of the pointer changes the
  loop.
- `(flags & a) && (flags & b)` is merged into one mask. With `a` in a variable
  it is not.
### By hand in 0x191000-0x1B0000

| Difference | What closed it |
| --- | --- |
| `lw` of a global pointer straight into a saved register, the index added to it | `p = D; p += i;`, not `&D[i]` |
| several words of one array loaded in another order | the order of the declarations that read them; try the one indexed by another declared last |
| float arguments set up before the integer ones | the callee's prototype: its `f32` parameters come first. The menu's text call is `(x, y, label, flags)` |
| a repeated `(i + N) * stride` kept in the wrong register | a `static inline` for the offset |
| two stores and a call use v0 and v1 the other way round | the stores inside `do { } while (0)`, the call inside another within it |
| `lui` in a register before an access, our code has `lui at` | the address is a symbol (`extern s32 D_00246748;`), not `*(s32 *)0x246748` |
| a global's `%hi` kept in a saved register across calls | a scalar `extern`, not an element of an array |
| a path jumps into the middle of another branch's block (past its first call) | `goto` a label there; a confirm that ends as cancel does, without the sound |
| a switch value or index reloaded into the register of a member pointer | assign the pointer again (`m = D;`) rather than reading through the global |
| a run of float stores of the same few constants in another order | chain the pairs across the two arrays: `to[0] = from[0] = 320.0f;` |
| a loop counter and an index into the same array in two registers | two variables, `for (i = 0, k = 0; ...; i++, k++)` |

### By hand in 0x1B0000-0x1C5698

| Difference | What closed it |
| --- | --- |
| `mov.s` of a float argument a slot or two from where the disc has it | move the `f32` among the integer parameters in the prototype; the registers are the same, the order of set-up is not |
| all of a record's fields loaded, then all stored | a `static inline` setter taking them as parameters |
| `sw`/`swc1` of a chain of equal values in the other order | `a = b = value;` stores `b` first |
| a `switch` function split by splat into one "function" per case | `name = 0x...; // type:func size:0x...` in the symbol file, then write it as one function |
| the scheduler picks which of two loads or stores comes first, wrongly | permute the *initialising assignments* too (`//P` around them), not only the declarations |
| three `sw zero` to the stack that nothing reads, the frame 16 bytes | a local record assigned field by field and never used (`= {0}` compiles to something longer) |
| a pointer argument in `a3` where the disc has `a2` | a missing parameter that is only passed on: look at the callers |
### By hand in 0x178000-0x191000 (the debug menu)

| Difference | What closed it |
| --- | --- |
| `lhu; dsrl n; andi 1` for a bit of a `u16`, ours merged into one `andi` | a `static __inline__ u64 F(u64 v, s32 n)` returning `(v >> n) & 1` (`DebugFlagBit`) |
| a global compare or load kept in another register | a `static __inline__` around the read or the compare (`Listed(i, n)`) |
| registers of three adjacent stores | try their other orders: two of the six usually match |
| a `case` that only repeats the default still has its own compare | give it a block of its own with the same body |
| a counter bumped one instruction early or late | move the `++` into the last use (`x \| line++`) |
| registers in a second loop | count it with the first loop's variable |
| `addu` with its operands swapped | write the sum in integers, in the disc's order: `(s32)base + (i << 4)` |
| compare constants left in `v0` as the result of a chain of `!=` | a non-`void` function that only returns in one arm; the last constant in a local |

| the sprite set-up stores before a first draw in another order | `//P` over all of them, `tanim` included, even when the loop sets it again |
| `p->alpha` stored through the wrong pointer first, or a soft-double chain merged with its twin | `local.alpha = p->alpha = value;` in each branch, not `p->alpha = local.alpha;` after it |
| the windows' colour structs written with the stores rotated | the source order is the disc's with its first store last |
| `%hi` kept in a register, or registers one off, in a function that only calls | a callee declared `void` that the original returned `s32` from |
| a system function's pointer loaded after its arguments | call it as `((void (*)(...))*(s32 *)0x1019A0)(...)` |
| a counter read several times in a row | the global is `volatile` |
| a pointer in a local struct (a polygon's colour array) reloaded after each store | store through a union type (`((Argb8 *)poly.col)[i].all`), which may alias the struct |
| a symbol's address formed where the disc has a field of it | `extern` a struct for the block and read the member, not `*(s32 *)&D[0x98]` |
| a table of records reached as `base + (n * size + header)` | `p = base; p += n * size + header;`, and a struct for the record so the index is `p[i]`, not `p[i * 4]` |

### Near misses closed by reading the compiler's dumps (0x178000-0x1AE000)

These were all left by the levers and the permuter. Look for the symptom, then
write the C that has the property; most of them are ordinary source.

| Difference | What closed it |
| --- | --- |
| a driver call's pointer loaded before the request's fields are stored | read the table as a word, `((s32 (*)(void *))*(s32 *)0x102238)(&r)`: an `s32` load may alias the `s32` stores, a pointer load may not. Try the return type `s32` as well as `void` (the macros in `include/field_msg.h`) |
| a load moved across a store or the `addiu sp`, or a table read a slot early or late (score about 120) | the table is `extern const`: a load from it does not depend on stores. Cheap to try on every `extern` in the file |
| the opposite: a store of a colour kept behind float stores | the type is a union with byte members (`NJS_COLOR`), which may alias everything |
| `and` with -2, then -3, then -0x41 where ours has one `andi` | the clearing is a `static inline` with the mask as a parameter (`ActorClearFlags(actor, 1);`) |
| two registers swapped all through one block, nothing else (score 40) | a local the source uses for two things in turn (set twice): it is then allocated after the block's own values. Or the reverse: split it |
| a value in a saved register that nothing after the call reads | something later did read it and was removed after allocation: an `if` whose two arms are the same (`TextRenderString`, `func_001A8070`) |
| `lbu` repeated where ours keeps the value, or `sh` then `lhu` of the same field | store the field in every arm of the `if`, not a temporary after it: the arms' stores are merged after allocation |
| one store at a join where ours has one in each arm | `x = c ? a : b;` |
| a test in front of a loop as well as the loop's own | `if (n > 0) { do { } while (i < n); }` |
| saved registers one off, the float arguments right | the place of the `f32` among the integer parameters of the function itself: it decides the order they are copied in |
| a constant step in a saved register, base pointers copied to saved registers | `i * step` with `step` a variable, and `points[i]`; for a pointer that walks with negative offsets, `points++` after each use |
| two `lui` in the other order | neighbouring "scalars" that are elements of one array |
| an argument's sum added in another order | the grouping: `width + (32 - rest)` against `width + 32 - rest` |
| a string or small table among the file's strings that ours lacks | a `const char name[] = STR_XXXXXXXX;` at file scope, or a local array with an initialiser; then `decomp.py rodata` |

The same, from the battle overlay (0x108000-0x136000):

| Difference | What closed it |
| --- | --- |
| `sw $zero` stores of a clearing in another order | the fields' true types: a pointer cleared with `NULL`, a float with `0.0f`. All are `sw $zero`, but each type orders differently. The function that reads the block has the types (`func_00125CE0`) |
| `sh` stores (texture coordinates) that wait for the float stores before them, or a pointer reloaded after each | the element is a union, `union { s32 all; struct { s16 u, v; } s; }` (`func_00115F20`). Remove the `do { } while (0)` the permuter put there |
| copies of three floats, each load after the last store | one of the two vectors is in a union |
| `lbu`/`addiu` of `*p++` on both ways out of a loop's end, entered by a jump into the middle | nothing special: `if (*p++ != 0)` at the top of the loop. The load is moved to the edges by gcse; do not write it at the bottom (`func_00116770`) |
| a loop that ours lays out without the disc's alignment `nop`, the parameter and the count in each other's register | `for (;;) { if (end) { return size; } ... }`, the return inside the loop (`func_00117B18`) |
| two loops over a table: ours keeps the table's address over the first, or a pointer 8 past the element | a pointer variable of its own for each loop, or the table by index in one and by pointer in the other: `check.py` all of them (`func_00123488`, `func_0012CA30`) |
| the same in an `if` and its `else` | a pointer variable for each branch (`func_001182E8`) |
| constants loaded early and in another order than they are stored | arguments of a `static inline` (`func_00114D80`) |
| constants of a clearing loop loaded after its pointers | the pointers are locals that walk: `*b++ = 16; *d++ = 1.0f;` (`func_00123278`) |
| a value kept over the last call that nothing reads | a last `if` like the ones before it, updating a local that is then dead (`func_0012DDF0`) |
| the test after a failed call jumping back into the middle of the first test's branch | the early return written out both times, not nested `if`s (`func_001085E0`) |
| registers of three or more `lui` for globals exchanged, all else the same | the globals' *names*: gcse hashes them, and the order of its table is the order of the registers. Give them other names to see (`func_00110F20` matches with the right ones); a name in place of `D_XXXXXXXX` may close it or open it |
| a float stored through a chain, the first field last | which values share a chain: `a.x = d.x = x;` before the sums, not each corner in turn (`func_0012CA30`) |
| our own temporaries for values the compiler could have kept itself (a level byte, a base, a count), and no match | take them all out: `member->level++`, `next->experience` read from memory each time. gcse makes the temporaries (`func_0010A8F0`, `func_0010A540`) |
| all of a file's registers off in each of several loops | one variable for each loop, not one for the function: a variable used in one block is allocated before the global ones (`func_00130658`, `func_0012F938`). It works the other way too, see "used for two things" above (`BtlUnitMoveToward`: `rel` holds an angle, then a constant) |
| three floats read or written with an `addiu 4` between, then offsets 0 and 4 | `*to++ += *from++;` for each axis, a pointer variable for each walk (`func_00130658`, `PointTrailsUpdate`, `func_0011B338`, `func_0012FF00`) |
| a call's pointer in `v1` where ours has `v0`, or the reverse, and what follows shifted | the return type of the call *before*: `s32` where nothing uses it, or `void` (`njPopMatrixEx` in `func_00130658`, `njUnitVector` in `func_0012A910`) |
| two spill slots exchanged, nothing else (score 7) | the slots follow the numbers gcse gave its registers, by a hash whose table grows with the function. The source has a few instructions more or fewer before optimising: here pointers for both sides of a sum. Add dummy assignments to see that this is it, then look for the real ones (`func_00130658`) |
| `addiu` of a symbol and then of the field's offset, where ours has the sum in one | `do { } while (0)` in front of the statement, so probably a macro of that form (`func_0010A540`) |
| a table's pointer loaded before a branch and used on both sides, the index scaled on each | the table in a local: `samples = trail->samples;` and then `i >= 0 ? &samples[i] : &samples[i + n]` (`func_00130658`) |
| an exit test at the top of the body, not rotated to the bottom with the others | the body is inside `if (going) { ... } else { break; }` (`func_0011A558`) |
| tests' constants loaded inside a loop that is entered at its test | `goto next;` into the middle of `for (;;)` (`func_00117D18`) |
| the tail of two `case`s merged on the disc and not in ours, or merged too early | the same statements in both, but the scale a variable of its own in each (`func_001342B8`) |
| the arms of an `if` chain that pick from a table share too much | look the element up in each arm, `lamp = &lamps[index[1]];` (`func_00121D60`) |
| `lbu` with a register holding -15 where ours has `andi 0xf1` | the bytes are `s8` (`func_0010A540`) |
| a plain register copy where ours has `andi 0xff` | a cast on a value already known to fit, `(u8)` or `(s16)` (`func_0010B408`). `(u16)x` and `x & 0xFFFF` differ as well: equal-looking tails with one of each are not merged |
| the base of a loop's stores at the second of two elements | a pointer for each, `c = out[0].color; c2 = out[1].color;` (`func_0012FF00`) |
| two products stored in the wrong order, the registers of their factors exchanged | `sum_z` before `sum_x`: the order of the sums, not only of the loads (`BtlCamCalcUnitsCentre`) |
| registers of string addresses exchanged | the numbers of the string literals, which gcse hashes: write the strings `STR_XXXXXXXX`, and if the file is the middle of an original one, count the strings before it with `NUMBER_STRINGS(STRINGS_10("a") STRINGS_2("b"))` (`include/common.h`, `SoundTest`). Nothing of it reaches the object |

The menu's and the debug menu's large functions (0x178000-0x1AE000). When a
function is all but right and hundreds of registers differ, the cause is one
of these more often than anything near the first difference:

| Difference | What closed it |
| --- | --- |
| saved registers and spilled addresses all through a function with many early exits | the ending written out at every exit (`gFieldPad->pressed = pressed; gFieldPad->held = held; return;`), not a `goto` to one. The copies are merged after allocation, but each counts as a use (`MenuUpdate`, 7125 to 0; `FieldDebugMenu`) |
| from some point on, every register that holds an address is a few steps off | reload takes its registers in turn (v0, v1, a0, a2 ...), so a reload is missing before that point: an arm written twice, `if (!a) { X } else if (b) { Y } else { X }` for `if (a && b) { Y } else { X }` (`MenuCardPageUpdate`, 965 to 165). Count the `lui`s in the order of the source to see how many |
| the same, in a function of blocks that each have a counter | one `i` and `j` for the whole function (`MenuItemDrawPage`, 1075 to 120); one set of scratch variables for all blocks (`DebugFlagsTestPage`, 785 to 0) |
| a copy and `movn` on the copy where ours changes the first register, `x = a; if (x < b) x = b;` | an initialiser at the declaration, `s32 x = 0;`, even if dead: the variable's first use is then before the block, and cse prefers it to `a` (`MsgBuildFromString`, 830 to 0) |
| two pointers or saved globals exchanged | the order of the statements that load globals at the head of the function: declare first, assign after, and try every order (`MenuSkillPageInput`, `MenuSetSkillPageInput`, `MenuUpgradePageInput`) |
| v0 and v1 exchanged after a call, and much that follows | the callee's return type again: `s32` for `MenuWindowSlide`, `SaveStatusDraw`, `SaveMessageDraw`, whose results nobody reads |
| a page's tail of small differences | one wrong slot: `njPrintC(pos, text)` and `njPrint(pos, text, 0)` set up the same registers (`DebugCameraPage`, 2565 to 145) |
| `addu` operands exchanged in an index of two dimensions | the grouping: `(bank << 8) + (top + j + 2 * i)` against the other sums and `t[bank][...]`. For a table of structs, `m = gMembers; m += id;` puts the base first and `&gMembers[id]` the index |
| `lui`s that ours moves in front of a loop, or keeps in it | the loop's guard: `for (i = n; i < count; i++)` lets gcse put code between the loop's start and its label, and loop.c then leaves the loop alone. `if (n < count) { for (...) }` gives it a real head (`MenuLoadFaceTextures`) |
| a constant used twice in a loop is hoisted | `one = 1;` as a variable stops it |
| a block of the disc is behind the code that follows it | macro style, `do { ... break; ... } while (0)`: a block that ends in `break` is moved out behind the next barrier (`DebugMapJumpPage`) |
| extra `nop`s before a label, in a draft of m2c or the permuter | a leftover `do { } while (0)`. Take them all out before anything else |
| ours joins a test with the one that set the flag | a statement between: `more = ++i < total; bits <<= 1; if (!more) { break; }` |
| a loop's fields through two pointers in odd pairs (x and w at -12 and 0 of one, y and z at 0 and 4 of the other) | a walk with a step for each field, `*q++ = x; *q++ = y; *q++ = z; *q++ = w;`. Indexing in any spelling, and one `v->` with one `v++`, give a single pointer (`DebugSoundEmittersDraw`, 3320 to 45 with a walk in each loop) |
| `nop`s missing before a branch back over a short distance, nothing else | `#pragma oldas`: the 1999 assembler pads it (`DebugObjectPage`, 445 to 0). Try it before looking for a loop |
| `nor; andi 1; andi 0xFE; or` | a toggle of one bit of an `s8`: `x = (x & ~1) \| (~x & 1);` |
| `lui; ori` of a mask where ours has `addiu -3` | the global is `u32`, not `s32` |

`%hi` hoisted by gcse to every way into a test, where the disc has it at the
test: gcse does this when any path to the test has a loop in it. loop.c leaves
every loop alone that contains a `switch` with a table, so nothing is hoisted
out of an interpreter's main loop by it.

A parked draft can also be wrong in what it does: an argument left out
(`&at` in `SePlay`), a count or an index off by one, rows of a table paired
with the wrong result. Compare what it does with the disc before how.

The same from the field program (0x1D8F40-0x204A00), mostly a shape of source
the drafts do not suggest:

| Difference | What closed it |
| --- | --- |
| a tag or state in a register at the top of a loop, copied there on both ways in, and loaded again wherever the pointer moved | no variable: the source reads `c->tag` at every test, and the compiler keeps the value itself. A `tag` variable adds a copy |
| stores and loads that keep the order of the source, a field loaded again after an unrelated store | the member is a union's (a vector that is also `x, y, z`, a box that is also corners): it may alias everything. Loads that move above such stores belong to a store through a plain `f32 *` |
| pairs copied as load, load, store, store | source and destination fields have different pointer types (`u8 *` and `void *`), so the second load may pass the first store |
| the whole loop's constants in other saved registers, a constant hoisted or not (score in the thousands) | how the loop is left: `break` against `return` in the middle of it. Then the number of uses: `kind == 3 \|\| kind == 2 \|\| kind == 4` folds into a range test, a chain of `if (kind == 3) break;` does not |
| an epilogue's `ld ra` missing from the slots of the branches to it | the function is declared with a result it never returns. The caller's side of it: a value right after the call is in v1, not v0 |
| `addu` of index and base in the other order (`index * size + base`) | no pointer to the element: `table->items[index].state` at each use |
| stores that stay in front of a statement they could be mixed with | they are written at the end of both arms of the `if` before it; the arms' ends are merged only after scheduling. The same for `*name = digit + 'A' - 10; else *name = digit + '0';` |
| nothing left but a dead `andi`, or a value allocated too late | a whole block written in both arms of an `if`: the copies are merged after allocation and leave the test, and they count twice for the allocator |
| `daddu v0,s5` and then `0(v0)`, `addiu v0,4`, `0(v0)`, `4(v0)` | a vector copy through two scratch pointers shared by the whole function: `q = v; p = &at.x; *p++ = *q++; *p++ = *q++; *p = *q;`. An unused component is still stepped over |
| float registers that agree in block after block | one `x, y, z` for the whole function, loaded first, then changed (`x = p->x; x -= cx;`) |
| an argument register set that the callee does not seem to read, or a value left in a3 | look the callee up: a parameter is missing from the prototype, or a3 is only the next free register |
| the address of a global loaded before the call whose result goes there | the call's type is not the global's: the conversion evaluates the left side first |
| a clamp or an early result with the registers swapped | assign the parameter (`if (n > 0x20) { n = 0x20; }`), return early, and give counters their zero at the declaration even when a loop sets them again |
| `addiu` and a store at 0 where ours folds the offset; everything in v0 | a running value: `work = base; work += SIZE; global = work;` and `return work;` |
| `sw zero` where a load is scheduled too early | the field is an `f32` cleared with `0.0f`: another alias set |
| a sum's loads in a strange tree | the flat sum: the compiler rebalances long ones itself |
| the same expression computed twice, one float register for all | a macro with a shared variable, not an inline function |
| scores that no rewrite moves | the pragmas (`oldas`, `nosched`), tried again after each real improvement: one that helped a bad draft can be what keeps a good one from matching |

### The small overlays' last functions (title, movie, ending, copylogo)

| Difference | What closed it |
| --- | --- |
| `mov.s fA,fB; add.s fA,fA,fC` for the corners of a quad | a corner just stored is read back: `p[0].x = p[2].x = x; p[0].y = p[1].y = y; p[1].x = p[3].x = p[0].x + w; p[2].y = p[3].y = p[0].y + h;`. Reload turns the load into the move |
| a constant loaded once at the top of a function and used in some of its branches only | a variable (`s32 rows = 6;`): where an immediate will do the compiler puts the number back, and it keeps the register where one is needed |
| a table address's `lui` kept in a saved register all through the function | the slot is a constant address, `**(s32 **)0x104010`, not an `extern` pointer |
| a statement one instruction early, just before a call, with the argument after it | it comes after the call in the source: `Beep(1); no = 0;`. The delay slot is filled from below the call |
| `(i - 3) - x` folded into `i + (3 - x)` | the inner part in a local of the block |
| the parts of an integer sum added in another order | each part in a local, `a + b + 0xA0` |
| a `case` whose value equals another's, and registers that are off by priority | give each its own assignment and `break`; they are merged after allocation but count until then |
| a compare's result used again after the loop | a variable for it (`more = n < size; if (more == 0) break;`) inside a loop with its own condition |
| a loop whose constants are hoisted too early, or not at all | the loop pass has a size limit and runs twice: more, smaller statements in the body (`p++; p++;`, a local for a field) put it over |
| registers one off around a call | an argument too many or too few in the callee's prototype; look at what the callee uses |
| `jal; nop` followed by `dsll32`/`dsra32` | `#pragma oldas` |
| a flag in a register that never changes, tested all the same | keep the variable (`near = 0;` ... `if (near)`) |
| `lui`/`ori` for a mask such as 0xFFFFFF03 where ours has `li -0xFD` | the field is `u32` |
| `jal` and a return where ours has `j`, in a `void` function with a frame 16 bytes larger | an unused local struct. It stops the tail calls by itself: `NO_TAIL_CALL()` as well moves the instructions before the call |
| loads of an argument struct moved over the stores of a colour | the struct is passed by value as `const` |
| two float registers swapped inside one block, the same code right in its other copies | the variable is shared with another part of the function (`y = w.y + 4; sprite.p.y = y; ... y = w.y + 48; f(x, y + 12);`), so it is allocated after the block's own values |

### Library near misses, by hand (0x250000-0x2AC000)

Most parked drafts scored worse than a plain rewrite from the disc's code: drop
the permuter's constructs first, write what a person would have written, and
only then look at what is left.

| Difference | What closed it |
| --- | --- |
| an address formed just before its two uses, with only its `lui` hoisted to the prologue | a local initialised with it at the top and assigned something else before it is read: `s8 *end = njPrintPacket;` (`njPrintFlush`) |
| two loads or stores one apart, in library code that talks to interrupts | one of them is volatile: `s = *(Sys *volatile *) &mp->sys;`, `*(volatile s32 *) cmd = 2;` (`_sceMpegCsc`) |
| a load of a float kept behind a store of an integer, or the reverse | one side is a union (`{f32 f[4]; s32 i[4];}`), which may alias everything (`thDrawFade`, `thTexReadCodebook`) |
| a store to a packet not kept in order with its neighbours | `u64 *p; p[0] = ..; p[1] = ..; p += 2;`, not a struct: only member and array accesses count as "in a struct" for the alias check |
| `sw zero` where the order against other zero stores is wrong | the fields are floats: `= 0.0f` is `sw zero` too, but of another type (`thModifierVolumeGenerate`, `SndDriverInit`) |
| two instructions swapped within a cycle (60) | the scheduler breaks ties by priority, then register weight, then number of dependents, then source order: change the type of a field, or whether the call's result has a type |
| the next temporary after a call in `v1`, ours in `v0` | the callee returns a value nobody uses: declare it `s32` |
| `move v0, a0` first, then the argument's register from `v0` | the parameter copied to a local after the first call, `image = font; image += f();`, not `font += f()` (`sysDrawFontChar`) |
| a loop copying records, its pointers in the wrong registers | both pointers set just before the loop, the destination's before the source's, and stepped in it (`pvrSwizzle4Page`) |
| a product or shift by a constant not folded (`li 64; mult`) | the constant is in a variable: `s32 stride = 0x40;` |
| a shared `return x;` tail reached from the middle of a loop | the common case is the `if` arm and the exit the `else`: `if (spare == 0) { ... } else { ...; return spare; }` (`entry_strip_header`) |
| a value computed at the top of an outer loop's body, ours in front of the loop | compute it in the body where it is used, the compiler hoists it one level (`movSetImageTag`) |
| `lui v0,0x1001; lw v0,-4096(v0)` for a hardware register | `volatile u32 *status = (volatile u32 *) 0x1000F000;` used for every access |
| `di; sync.p; mfc0` loop | `DIntr` was inline: a `static inline` with the three `asm`s; `EIntr` is `asm volatile("ei")` |
| a GS register value whose terms are OR'd in another order | one macro expression in the store (`GS_SET_TEX0`, `include/gs.h`); for your own, the order of the terms is the order of the code |
| `movz` and `movn` pair sharing a constant 1 | `bad = 0; if (..) bad = 1; if (..) bad = 1;` |
| an address used in and after a loop hoisted by us | the loop is a `goto again`, which the loop pass does not see (`vifPacketBegin`) |
| a register live as far as a `printf` | an extra argument its format does not use, or fewer than it does |
| `mov.s f2, f0` or `f12, f0` with no use | the function returns that value, or a parameter is reused for it |
| a temporary shared by both arms of an `if` | a local of the function, set in each arm, not one per arm |
| `return` value set up in each branch | written out there; no `goto fail` and no `if` around the whole body |
| one of two identical shifts done twice | bit-field stores beside a plain `s32` temporary (`sceGsSetDefDBuff`) |
| all of a GS/VIF packet's stores before a later reload of a flag, its constants loaded early | the packet's entry is a union, `union { u64 d[2]; u32 w[4]; }`, stored through member access (`thEntrySendGsState`, `thSprite3DEntry`) |
| a value from outside loaded in the delay slot of a loop's first test | a local set just before the `while` (`thTexLoadImage`) |
| a loop tested at the top with a jump back, ours rotated | `if (more) { ... } else { break; }`, not `if (!more) break;` (`thTransDraw`, `thHeapFree`) |
| the reverse, a call and a two-armed test at a loop's bottom | the comma form in the condition: `while (n = f(), big ? n < 8 : n < 2)` (`sdPrepare`) |
| `sll 6; addiu 64` beside a separate `sll 6` | `(col * 4 + 4) << 4` (`dbgFontPutChar`) |
| the address of a table's record copied to a register per field | `table[i].field` in every statement, and the block written out in both arms of an `if` (`__th_get_multilight1_pt`, `mcGetDiskInfo`) |
| a loop that starts again from a pointer kept, although the code before it stepped a copy | the loop indexes: `buf[n + k].z = z;` (`thScrollMapVertices`) |
| `mov.s` copies at a loop's top | read and write memory, not a local: `(v - 1)->y -= 5.12f; d = (v - 1)->y - v->y;` (`njCnkWrapTexCoord`) |
| spill slots from 16 where the disc has 8 | two scalars passed by address, `f32 x, y;`, not a struct: a struct's slot is rounded up to 16. Slots are handed out in the order of the declarations (`thScrollMapVertices`) |
| locals passed by address, loaded again after a store or kept over it | separate scalars or a struct on the stack: only the struct's fields may be changed by a store through a pointer (`mcGetDiskInfo`) |
| two address constants hoisted, one computed from the other (`addiu a0,v0,-16`) | both are offsets of one symbol, not two externs: `sndBankHdr + 0x10`, `sndBankHdr + 0x800` (`sdPrepare`, `sdPumpBankLoad`) |
| a value in the wrong saved register although all else matches | one variable used for two things: a sector number and later a loop's counter (`sdPrepare`), the title's row and later the indent (`dbgMenuDraw`) |
| `move s0, v0` after a call and then only `s0` used | the result goes into a variable the function already used for something else (`fsReadTree`, parked) |
| a block that leaves a loop placed after the last `case` | `goto label;`, and `label: f(); return 0;` there; written inside the loop it goes after an earlier barrier (`sdPrepare`) |
| an initial value set in the delay slot of the test that skips the block | not set beforehand but in each `else` (`mcGetDiskInfo`) |
| one of two loop counters zeroed after the loop's entry test | `i = 0; if (i < n) { for (row = 0; i < n; i++, row++) ...` (`dbgMenuDraw`) |
| the block for the last item of a list stands behind the loop | the usual case first: `if (i != count - 1) { ... } else { last }` (`__th_getkeypt_main`) |
| `movz` with a value on a copy of the default | `line = stride; if (rect->width) line = rect->width;`, not `?:` (`njReLoadRectangleTexturePartNum`) |
| values and additions of a set of corners in another order | two passes: every value into its local, then `x0 += pos->x` for each (`thSpriteCalcCorners`) |
| the constant of a GIF tag loaded once and shared, the disc makes it again | each half of the tag in a `u64` local of its own (`thPolygon3DAdd`) |
| pointers walked and registers shared over the parts of a long function | one scratch pointer for all, `*p++` (`thStripEmitCulled`); or the reverse, a block with its own `i` and `out` for every loop (`thMotionGetValue`): the disc shows which by using the same or another register |
| the registers of a macro's temporaries differ from one expansion to the next | declare them at the function's scope: a variable of one block is given its register by the local allocator, one that lives in several by the global one, after it (`njRotate`, `dbgWidgetDraw`) |
| `sll` of the index before the `lui` of the table, or the operands of the `addu` exchanged | the index first: `index * sizeof(T) + (u32)table` (`thCnkVlistDraw`) |
| a counter in a saved register that the disc has in `v1` | clear it after the call, not before (`thCnkVlistDraw`) |
| the same stores at the end of two arms, merged on the disc | write them out in both arms; the compiler merges them and gives the pointers one register (`thStripGenerate`) |
| a call in a state machine with its result unused, kept as `jal` and `return` | callbacks that return `s32`; the paths' `return -1` written out in each (`mcOnSyncResult`) |
| code for a format that tests a masked field again and again | no local for the masked value, the expression each time (`pvrConvTexture`) |
| a rounding done three times | a macro whose argument is evaluated each time (`dbgWidgetDraw`) |
| only the slots of spilled variables differ | declaration order; `f32 fr1; ... u32 r7; f32 fr12;` gives them in that order (`func_002714B0`, parked) |
| tables near each other all addressed from one register | offsets from one symbol, negative ones too: `(s32)D_002E8320 - 0x8C` (`func_002714B0`, parked) |
| `sltu` against a 1 kept in a register | `full = 1; if (format == A \|\| format == A + 1) full = 0;` (`thEntryDraw`, parked) |
| hand-translated assembly (`fr0`..`fr15`, `r0`..`r7` with `goto`) will not settle | no blocks with locals of their own: temporaries at the function's scope, labels and `goto` in place of `do`/`while` in the disc's order (`func_002714B0`, 6680 to 710) |

### The map's collision code, by hand (0x1DBFD8-0x1E0400)

| Difference | What closed it |
| --- | --- |
| everything a little off in a function that leaves early with 0: the branch delay slots taken from the wrong side, two extra instructions, the arguments' saved registers swapped | the body is in `do { ... } while (0);`, left by `break`, with `hit = 0;` in front and one `return hit;` behind (`MapPolyWallSlide`, 1290 to 225 from this alone) |
| a constant hoisted out of the loops on the disc, loaded in place by ours; a parameter's priority too low | the code that uses it is written out in both arms (store, test, `return`, fill in); the compiler merges the copies afterwards, but they count when it hoists and allocates (`MapPolyGridAddModel`) |
| the first instruction of both arms (`cmd += step`) in the delay slot of the branch over them, and a copy before a load in each arm | the statement is written in both arms, not before the `if` (`MapCollFigureGather`) |
| a stack variable reloaded, its copy in another register | one variable, changed in place: `step = skip + 1; ... step += extra;`, not a second one for the sum (`MapCollFigureGather`) |
| bounds kept in registers here and on the stack on the disc | the centre is a variable of its own: `x0 = cx - cr; x1 = cx + cr;`, not `x0 -= cr` (`MapPolyGridAddModel`); then the order, all lower bounds before the upper ones |
| a parameter read once gets the first saved register, which the disc gives to a loop's variable | it is read through a pointer that is used again later (`p2 = pos;`): that one is allocated with the rest of the function, after the busier variables |
| a scratch pointer (`p = w; *p++ ...`) folded into offsets of the parameter | one `p` for the whole function, first used in an early block and last used after the last use of what it copies |
| a compare and the loads before it interleaved, one side only | a `do { ... } while (0)` (a macro) around a part: nothing is scheduled across it, and what is inside weighs more in the allocation |
| two float registers swapped, one a temporary in a block | reuse a variable of the function for a later intermediate value (`px = bd - h; s = px / bv;`): it changes the allocation order |
| an address computed first and kept, `daddu` copies of a pointer missing | both vertices are read through one scratch pointer set again for each (`p = t->v0; a[0] = e1x + *p++; ... p = t->v0; ...`) (`MapPolyHitTest`, 1235 to 170) |
| a difference negated in a copy (`mov`, `neg`) with the operands' registers crossed | the plain difference goes in a variable that is overwritten by the next statement: `inv = e2x - e1x; tz = -inv; inv = InvSqrt(...)` (`MapPolyHitTest`) |
| a variable's priority too low, no code to show for it | a test whose two arms are the same (`if (a != 0 \|\| turned) { hit = 0; break; } else { hit = 0; break; }`): it disappears after allocation, but its uses counted (`EvtAreaHitBox`) |
| the operands of `t - fabs(p)` evaluated in the other order, a pointer to an array element computed too early | no inline `fabs`: the steps are statements on two variables (`a = t; b = p; if (b < 0.0) b = 0.0 - b; a = a - b; ...`), and the element is written out with its index each time (`MapPathSplineResample`, 1850 to 0) |
| two instructions swapped far from the end of the function | `NO_TAIL_CALL()` at the end can cause it: drop it if the last call is not turned into a jump anyway (`func_001F8DF8`) |
| an `else` block, or the last arm of a chain of tests, placed after the function's `return` or after the loop | the block left a loop: put the chain in `do { ... } while (0);`, with the test the way round that makes that block the first arm; and for the arm after a loop, end it with its own copy of the tail and `break` (`FieldMonsterContact`, 1950 to 60) |
| `lbu $a3; daddu $v0, $a3` on the disc, the load straight into `$v0` and the copy the other way round in ours | the compiler turns a copy round when it directly follows the set of its source; another statement between them (`c = *text; lines = 0; ch = c;`) keeps it (`SaveTextLinesDraw`, 120 to 0) |
| a loaded value takes one register further than on the disc (`a0` for `v1`) in two separate places | one variable, declared outside, set in both: a variable of one block is given a register away from those just freed, one set in several blocks is not (`count` in `FieldStateBattle`) |
| `li v0, 16; mult`, `li v0, 6; mtc1; cvt.s.w` where ours has a shift or a float constant | the amount is a local set at the top of the function, before the `switch`; its constant is loaded again at each use (`func_001D9200`, 2040 to 1155) |
| the arguments of a call through a slot table prepared before the stores that fill the request it is given | read the table as words, `((s32 (*)(T *))*(s32 *)slot)(&request)` (the macros of `sd_client.h` and `field_msg.h`): the load then stays after stores of the same type (`SndUpdateEmitters`) |
| two `lui` for globals kept in registers through the function, emitted in the other order (the registers agree, and no name helps) | gcse inserts them in the order in which the globals are first mentioned: a use further up, even one whose value is never used (`member = gMembers;` among the function's first assignments) (`MenuBuildOwnedSetSkills`) |
| `lh; beqz; lhu` of one field and a `sll 16; sra 16` of it inside the loop | no local at all: the source names the field each time and the compiler keeps the load (`MenuBuildOwnedSetSkills`, 260 to 20) |
| the same loop variable has different registers in different loops | several variables: split them by the registers (`k` and `n`) |
| a signed loop counter that counts up on the disc (`slti`) and down here | `for (j = 0;; j++) { if (j >= 5) break; ... }`: the loop is not reversed (`ChrTenantSetupRecord`, 295 to 180) |
| the address of a result copied in the delay slot of the branch between two arms | write the final stores in each arm (`p = position; ... *p++ = x;`); the compiler joins them (`SndEmitterCylinderPosition`, 355 to 30) |
| a loop's constant hoisted by ours, loaded at each use on the disc | write an expression that does not change in the loop where it is used (`if (lock & 1)`, not `off = lock & 1` in front): gcse puts it between the loop's note and its first jump, and the loop pass then leaves the loop alone ("phony" in the `.loop` dump) (`FldTreasureSwitchTick`) |
| only the registers of a value read, changed in memory and tested later (a0 for v1) | a copy made after the store, in `do { was = state; } while (0);`, and one variable for both arms of the `if` (`FldTreasureSwitchTick`, 200 to 0) |
| two saved registers exchanged, one of them an inner loop's counter | `do { } while (0)` around the block with that loop: everything in it weighs more (`FldTreasureSwitchTick`) |
| copies of two pointers of one record, the loads in the other order or an extra address copy | the pointers' types: `void *`, `u8 *` and `const u8 *` each alias only themselves, so the types decide which load must stay before which store. Try the combinations for source and destination (`FieldBattleParamsFill`, 185 to 20 to 0) |
| two stores of constants to different places exchanged | the scheduler puts first the store that a later one must follow: a field of the same type as the global. Give the later field its real type (`f32`, cleared with the same `sw $zero`) (`func_001D9200`, the last 125) |
| `mov.s $f12` before `daddu $a0, $sp` or the other way round | the order of the parameters in the prototype: floats and integers go in registers of their own, so `f(out, dist)` and `f(dist, out)` differ in nothing else |
| `lui`, `li` or a small temporary in `v1` for `v0` (or the other way) just after a call | the callee's return type: `s32` keeps `v0` busy. Try each prototype of the function alone (`FieldStateBattle`: six of them) |
| short by a multiple of 8, `nop`s missing before labels | a `do { } while (0)` around the statements of the block before the label (`FieldStateBattle`) |
| `li a1, 1; jal f; andi a0, a0, 0xffff` where ours has the `andi` first | two calls, one in each arm, `f((u16) (flag + N), 1)`, joined by the compiler (`FieldStateBattle`, `ChrTenantOpHide`) |
| an init `x = 0.0f` copied through registers (`mtc1 $f3; mov $f22, $f3; mov $f21, $f22`) | a variable the loop sets again starts the chain, with other statements between: `x = 0.0f; hits = 0; lastx = x; lastz = lastx;` (`MapBorderSlide`) |

The string routines that work on quadwords (`memcpy`, `memset`, `strlen`,
`strcmp` and the rest, 13 of them) never came from C: they are Cygnus's
assembly, `newlib/libc/machine/r5900/*.S` ("Assembler version of strlen that
uses quadword instructions", Jeff Johnston, 1999). No newlib release has that
directory; the PS2 patch for newlib 1.10.0 in the ps2dev toolchain's history
does. The files here are that text in a top-level `__asm__`, assembled with
`#pragma oldas` (it writes the `nop`s that pad short loops; the 2.96 one
refuses such loops). The game's `strcat` and `strchr` differ from the published
ones in a few registers, which repair two bugs. Before spending time on library code
that ends on 4-aligned addresses, look for its published assembly.

### The menus, the shop and the figures, by hand (FIELD 0x1AE000-0x1D8F40)

The largest gains came from throwing a searched draft away: no `do { } while
(0)`, no borrowed parameters, no locals that only hold a field, and then the
plainest C for what the function does. Several drafts of 2000 to 4000 points
matched at the first try after that.

| Difference | What closed it |
| --- | --- |
| totals worked out in other registers and copied back | no locals at all: `m->hp += gear->hp;` and `if (m->hp >= 1000)` on the field itself (`MemberEquip`, 4190 to 0) |
| `lbu; sll; sra; move` of a field the draft reads once | read the field where it is used, every time, through an `s8`; separate `if`s that each `return -1` (`SetSkillBookLevelUp`) |
| `lui` of two or three table pointers at the top, though they are used only later | `Item *item = gItemTable;` at the declaration, then `item += id;`. The order of the declarations is the order of the `lui`s |
| the table's base read again after the pointer was stepped | `(u8 *)gItemTable + item->data`: the global again, not a copy of it |
| `&G[i]` with the wrong operand order or register | `p = G; p += i;` (also `ops; ops += pc * 3;`), or the reverse, `G[i].field` written out everywhere |
| a sum in a saved register that ours keeps in another one, or saved float registers one off | no variable for it: write `y + halfHeight` at each use and leave the sharing to the compiler (`DrawSpotlightQuad`) |
| `sx` and `sy` stored the other way round | `sprite.sy = sprite.sx = 1.0f;`, and try the other chain too |
| a constant loaded again for each call | a local `f32 pri = -16.0f;`, or the reverse |
| float and integer arguments loaded in another order | the callee's prototype has its floats first |
| `move v0,1` hoisted or turned into `movn` in a chain of returns | `break` out of the `switch` to one `return 0` after it, and `return 1` last in the case (`ItemEffectCanApply`) |
| the tails of a `switch`'s cases merged into another case than on the disc | the order of the cases: the shared tail is in the last one |
| `li -1` where the disc has `lui; ori` | the field is `u32` and is compared with `0xFFFFFFFF` |
| `bne; b; move` round a random pick | a `static inline` that returns from both arms |
| an aligned label with nothing jumping to it from above | an outer `while (1)` that always returns or breaks (`ChrTenantAiUpdate`) |
| a hoisted constant that lands after the others | the loop pass has a budget: two more small statements in the body, or two fewer |
| a store kept in front of a loop that ours drops, or a pointer hoisted though the disc sets it in the loop | a pointer that walks over two things in turn, or is set twice in the loop, has no known base |
| two `lui` or two globals swapped, all else right | the order in which the symbols are hashed: a label, `extern T x[] __asm__("x");`, moves one. The name itself matters, so a rename can break or make such a match |
| a body moved out of line, just past an earlier jump, with its test at the bottom | an `if (...) break;` out of a `while (cond) { ...; break; }` or a `do { } while (0)`; or one `for (;;)` round a `switch` where the draft has two nested loops (`ChrTenantStepMove`) |
| a `nop` before a label in the middle of the code | the start of a loop, a `do { } while (0)` included, 8-aligns the next label after it, whichever that is. So the `nop` says where a loop starts, and a label at 4 mod 8 rules a wrapper out just before it |
| a saved register given to another variable, all else right | one variable used for unrelated things: a counter also as a length, the same pointer set again in several cases (`AreaTriggerUpdate`, `ChrTenantMoveUpdate`) |
| the registers of two long-lived values swapped in a big `switch` | pointers set at their declaration and set again or stepped in the cases: `Member *member = gMembers;` at the top, `member = gMembers; member += id;` in a case. The first load is dead and disappears, but the variable counts as longer lived. All the globals as initialisers, in the order of the loads, took `MenuUpgradeDrawPage` from 3486 to 5 |
| two spill slots swapped | the slots follow the order in which the variables are declared: declare one earlier and leave its assignment where it is |
| `counter++` in every arm of a `switch` | written once after it (the `for`'s step); the compiler copies it into the arms (`PartyUpdate`) |
| a global's address in a saved register though it is used once or twice | the tail that uses it is written out in every branch and merged after allocation, so its uses count several times (`AreaTriggerUpdate`) |
| a constant that will not stay below a point where the disc has no label | both arms end in the same sum, written twice: the last jump pass merges them, but the scheduler still saw the block boundary (`PartyMemberUpdateModel`) |
| a default loaded after the compare and not before it | both arms set the variable, and through a copy: `if (v >= 20.0f) { a = b = 150.0f; } else { a = b = 100.0f; }` (`PartyUpdate`) |
| `row + field offset + index` where ours adds the index first | the row is a struct with the array in it (`book->magic[i].need`), not a pointer to an array |
| `i * 2 + 4 + j` with the operands or registers off | every order of the sum: `j + 4 + i * 2` is not `j + (i * 2 + 4)` |
| `lh; li -65; and; sh` on a flag | through an `s32`: `s32 flags = m->flags; flags &= ~0x40; m->flags = flags;` |

### By reading the disc's code, FIELD from 0x204A00 up

What closed most of these was to throw the parked draft away. A draft shaped by
m2c or the permuter carries temporaries and orders the source never had. Write
the plain source from the disassembly instead (globals read each time, stores
in their natural order, real structs), then let `variants.py` try the two or
three orders you doubt.

| Difference | What closed it |
| --- | --- |
| two loads or stores exchanged, everything else right | the types of the fields: `s32`, `f32`, pointers and `u16` may pass each other, two of one type may not. The levers `word_type` and `const_data` try it |
| stores in reverse, or scattered, in one block | write them in field order; the value whose last use comes last in the source comes out first |
| the temporary after a call is `v1`, ours is `v0` | the callee returns a value that is ignored: declare it `s32` (0x20C108, 0x20EA40, 0x225C00, 0x229518, 0x22C0E8). It also stops two tails from merging |
| a 1.0 or a sum kept in a second register across several loops | the same expression with a constant operand in each loop (`t0 + 1.0f`, `t0` being 0): partial redundancy elimination joins them, and only later are they folded (the backdrops, 0x21FDE8-0x220EA0) |
| all of a function's address arguments computed at the top | plain calls: the compiler hoists them itself (0x204EA8). The order of the spill slots depends on the number of instructions, so close the length first |
| a value computed in both arms of an `if` | write it once after the `if` (0x219428) |
| float registers permuted through a long function | one variable used for several things in turn. Enumerate which are shared: 8 candidates are 256 files, a second's work (0x228A68, 0x22CC78, 0x2290D8) |
| an exit test in the middle of a loop, with the top part copied below | `for (j = 0; j < n;) { ...; j++; if (j >= n) break; ...; }` (0x21F990, 0x22A298) |
| a block that leaves the function sits after the loop, or before the last arm | `do { if (...) { ...; break; } ... } while (0);`, or a `goto` out of one (0x216848, 0x217190, 0x21A5E8) |
| tails joined where ours has one copy or another number of them | write the tail out in each arm; the compiler joins what it can (0x227B20, 0x228A68, 0x230180) |
| `and` with -0x41 in a register for two objects, ours has `andi` | the mask in an `s32` variable (0x22C0E8) |
| `addu` of an index and a base the other way round | compute both values into locals first and then store them through `pair = &array[i]` (0x2230B0); or add to the base as an integer (0x223D48) |
| three indices tested, in one block of loads | read all of them into locals before the first test (0x2230B0) |
| a word read twice, or a load that stays between two stores | the global is read through a union, or is the only member of a struct: a member conflicts with stores through struct pointers, a lone scalar does not (0x222538, 0x22D960) |
| absolute value of an integer with `movz` | `n = -*p; if (*p >= 0) n = *p;` (0x21B090) |
| 0xFFFFFF00 built with `lui`/`ori` | the function returns `u32` (0x206218) |
| `lhu` of a field that is elsewhere read as a word | store the `s32` field in the `u16` (0x204EA8): the load is in the word's alias set |
| vertices written through a pointer that moves | `*p++ = x;`, with the colour as `*(s32 *)p = color; p++;` (0x2212E0, 0x221550) |
| `mov.s` copies of a value just loaded, and the same difference computed again later | no locals at all: `line->from.x` written out at each use. Redundancy elimination keeps the loads, but not what was computed from them (0x224570) |
| one store, load or compare a place too early or late, among stores of zero | the type of every field, enumerated: `s32`, `f32`, `void *` and each kind of struct pointer are alias sets of their own, even for `sw zero` (0x209740, 0x209EE0) |
| loads hoisted out of a loop that stores something else, where the disc leaves them below it | the store is through a union (`NJS_COLOR`), which conflicts with every type (0x232880) |
| a store keeps its place among struct copies of another type | the same: a union member (0x232880) |
| a bit written with `lw`, `and`, `or`, `sw` in another order than a bit field gives | a word read, changed and written: `*p = (*p & ~1) \| (on != 0);` (0x205468) |
| a register that seems to be a fourth argument | the constant of a store that merely sits in `a3`: count the callee's arguments first (0x206218) |
| the same address computed twice, base first, for two members of an array's last entry | the array is a member of a struct: `list->entries[n].id`, not `list[n].id` (0x209950, 0x216C98) |
| a loop constant (0x400) hoisted where ours hoists another | the constant goes through a variable: `large = 0x400; scale = large;` (0x21AE98). The compiler's `.loop` dump lists which constants it moves and how long each lives |
| the high half of an address kept in a saved register from before it is needed | a value read there and never used: `f32 lastX = D_0023AF00;`. The load goes, the address stays (0x213360) |
| `mov.s` after the constant it is compared with, ours before | the variable is one that a later part of the function uses too, so it is allocated across blocks (0x213360: the distance and the length are one variable) |
| one temporary in `a1`, ours in `a2`, nothing else | a variable of a later loop used for the count of the first (0x209950) |
| the third of three components read straight from the stack, the first two through a pointer | walk one pointer all the way, `*p++`, `*p++`, `*p`; for `at[0]`, `at[1]` after a step the compiler makes a new address (0x219428) |
| a counter allocated too late | the same ending written out in each arm (`node = node->next; i++;`): the copies count as uses, and are merged only after allocation (0x21C850) |

Nothing of the field program from 0x204A00 up is still in assembly.

### Large functions of the battle

Most of these had drafts with the right operations and thousands of points of
moved registers and stores. What closed them was hardly ever a trick: it was
giving each variable its real scope and each field its real type. Go through
the first group before anything else.

| Difference | What closed it |
| --- | --- |
| **Scopes** | |
| registers differ everywhere, the operations are right | give each block its own locals. One `next`, `unit` or `value` at the top of the function that several `case`s or loops use is one register for all of them; declared in the block it is a new one each time. Worth thousands of points (`func_0013A110`, `func_00139648`, `func_00145708`) |
| the opposite: a loop without calls keeps its counter in a saved register | it shares the variable with loops that do call. Write down which register each loop's counter and pointer has on the disc: loops with the same one share the variable (`func_0014B890`: three counters and one pointer over ten loops) |
| a pointer to a member copied to a second saved register (`addiu s3,s5,76`, later `daddu s2,s3,zero`) | each block takes the address itself (`Box *box = &menu->box;` in both), no variable of the whole function: the compiler finds the repeated sum (`func_00143D80`) |
| buffers at other places in the frame | locals of sibling blocks may reuse each other's space, those of the function do not: `func_00145708` has them all at the top |
| two locals share one stack slot | one variable used for both |
| saved registers of counter and pointer exchanged between similar loops | variables of their own for each loop |
| two arms of an `if` share the same stack on the disc, ours gives each its own | the locals sit in a second block inside the arm, `if (c) { { Vec d; ... } } else { { ... } }`: one level is not enough (`EnvShadowDraw`) |
| `$f0` and `$f1` exchanged in block after block, no order moves them | one scratch variable of the function takes both values in turn (`t = dir.y; ... t = dir.x;`): it gets its register after the blocks' own (`EnvShadowDraw`) |
| the `end` of a loop copied once more (`addu a1,i,n`, then `daddu t1,a1,zero`) | there is no `end`: the header has `i < left + width` (`TextGlyphDecode`) |
| the object that the function works for is in `s1`, everything else one register off | something else is kept over a call: often a global's `lui`. Compute the call's part into a local first, then `global += gain;` (`BtlHitCalc`) |
| chains of load, shift, convert, store done strictly one after the other | one variable takes every step: `c = colors[i]; c = Fade(c, alpha); vertex[i].color = c;` |
| **Types** | |
| a load from a table comes before float stores (or a structure copy) that ours keeps it behind; a store or a constant next to it is early or late too | **the table is `const`**: `extern const Glyph D_X[];`. A load from it depends on no store. Try it on every glyph, `Uv` and rate table of a drawing function before looking at orders (`func_0013B598` 360 to 0, `BtlResultDraw` 375 to 0, `BtlUnitInfoDraw` 5535 to 4890) |
| one of two stores of arguments, side by side, is later | one is a pointer (a unit), not an `s32`: look at what the callers pass (`BtlCaptionShow`, 190 to 0) |
| a run of pointers copied from record to unit: the loads' order or two registers are off by one place | the fields' pointer types differ: copy them directly, no locals, and give each pair its own type (`BtlEnemiesCreate`: two `void *`, then `Motion *`) |
| pointers of calls alternate `v0`, `v1` out of step | a call was made to return `s32` to hide another difference: set all of them back to `void` first (`func_0013B598`) |
| loads of a run of copies in another order, in groups | the scheduler groups them by type. The field and the global it is copied to have the same type, or a load moves away from the others (`BattleLoad`); numbers that are copied between structs are often pointers (`func_0014C290`) |
| stores of colours among floats in another order | the colour is `NJS_COLOR` (`include/ninja.h`), a union: stores to it stay where they are written. `include/btl_panel.h` has the windows' struct |
| a zero stored among floats in another place | the field is an `f32` or a pointer, not an `s32` (or the reverse) |
| a state's store stays before the stores of zeros after it | the state is a union member (`StateWord` in `func_0013F218`) |
| the next call's pointer, or a value kept over a call, in `v1` instead of `v0` | the callee returns something: declare it `s32` even if nothing uses it |
| `lui` of a global kept in a saved register over the call whose result it gets | the callee's return type is not the global's (`void *` to `Item *`): the address is formed first. With equal types it is formed after the call |
| a constant argument in the wrong register, and stored to a struct as well | it is not an argument: count the arguments in functions that are matched (`njSetPaletteMode` takes one) |
| two registers of a motion and its event list exchanged | the list is a pointer; `include/btl_motion.h` has the macros |
| a load waits for a store, or passes it, that ours does not | the types tell: an `s32` slot read as `*(s32 *)Slot` waits for `s32` stores, `*(void (**)())Slot` does not; two pointers of one type wait for each other, of different types do not (`EnvShadowDraw`, `BtlUnitApplyDamage` 205 to 85) |
| `v0` and `v1` exchanged where a structure in a table is read (`table[index]`) | a pointer to the entry, `span = &table[index];`, then its fields (`TextGlyphDecode`) |
| `&= ~1` gives `li -2`, the disc `lui`/`ori` | `&= 0xFFFFFFFE` |
| a global record's load a slot late | the global is a pointer to its own struct type |
| `addu v0,base,index` against `index,base` for a small array through a pointer | an array that is a struct's member gives base first, a plain pointer index first |
| a table at a negative offset from its neighbour, one `lui` for both | one table: `sprites[9]` and `sprites[0]`, not two symbols |
| **Loops** | |
| counting down where ours counts up, or `blez` before and `bnez` after | the source counts up and only the count matters: `for (i = 0; i < n; unit++) { if (...) { list[i] = ...; i++; } }`. The compiler turns it round only if `i` is in nothing but the test and what it can step |
| the decrement above the test at the loop's top | the source counts down, with `*list++` |
| pointers compared at the end where the disc counts | `for (i = 0, unit = units; i < 4; i++, unit++)`, not `&units[i]` |
| the index not stepped (`addu` in the loop from `i`) | the loop has a `continue`, which keeps `i + 1` in a register of its own |
| increments in another order at the end | the order in the `for` header |
| jump into the test after an inlined search loop | write the loop in place and test `i >= 8` after it |
| a `while` test not copied in front of the loop | `do { while (...) { } } while (0);`, or a macro with it (`func_0013E100`) |
| a loop not optimised at all, its set-up apart from its body | the loop is in a `case` whose set-up is shared (`func_0013E8F8`) |
| consecutive loops 0..5, 6..11, 12..18 with no reset | one counter carried on: `for (; i < 12; i++)` |
| a list pointer set up after the loop's first test | `list[n]` with `n++` under the condition |
| the address of an array taken out of the outer loop too far | a pointer set by its own statement before the inner loop |
| a pointer into an array spilled at the function's start | a pointer that walks: `chance = weight` in the `for` header (`func_0014C290`) |
| a short loop three times in a row on the disc, ours has a loop round it | it is written three times, as a macro for instance (`BtlSetupLoad`) |
| a search loop starts from a register that already has the array's address | the pointer is set before the test that precedes the loop: `other = units; if (units[x].on) ... else for (i = 0; i < 4; i++, other++)` (`BtlUnitApplyDamage`) |
| **Statements** | |
| a constant loaded early, an `and` with it that has no effect | the steps are written out: `color = 0xFFFFFF; color &= 0xFFFFFF; color \|= alpha << 24;` |
| a constant's store after later loads of its type | it is written last in the source |
| a constant loaded after a multiplication, or tails that are merged on the disc only | the whole expression in each branch, with its own local |
| width and height, or a scale, set in both arms | the full assignment in each arm |
| a product made in `$f12` in place | repeat the expression as the argument instead of a local |
| `sub` where the disc adds a negative constant | `+= -65536.0f / 384.0f` |
| `mul` before the constant of the following `add` in a comparison | the arithmetic is on the other side: `timer >= 12.0f * x + 4.0f` |
| the result of an allocation stored and the pointer used from another register | `actor->work = Alloc(); work = actor->work;` |
| the item's record indexed again for every field | the expression repeated, no local |
| `movz` with the comparison the other way round | exchange the arms of the `?:` |
| both `x - 0x5D` and `x - 0x5E` computed, then `movz` | `n = x - 0x5E; if (x >= 0x68) n++;` |
| `addiu -1` apart from the row's multiplication | a flat table: `D + (id - 1) * 99` |
| byte reads just behind a moved script pointer | `*(p - 2) + (*(p - 1) << 8)` |
| the branch to the end leaves the test's value in `v0` | a bare `return;` in a function that is not `void` |
| a pointer read again and again (`unit->owner`), copied to two registers at the top and loaded again after calls | no local: the source says `hit->attacker->id` each time (`BtlHitCalc`, 5851 to 4855) |
| loads for a formula come before stores that are above it in ours | the formula is written first, the stores after it (`BtlHitCalc`, 3415 to 270) |
| the tests of a `switch` in another order, one of them behind a body | the order of the bodies in the source is that of the disc: `case 1: case 2: case 3:` first, then 5, 6 (`BtlHitCalc`) |
| constants shared along one path but loaded again in the last arm | the code is written out in both arms and the compiler merged the tails, no `goto` (`IpTurnBarDraw`, 3605 to 767) |
| a scale taken out of `a * k * b` too early, and both arms alike | the whole statement in each arm: `if (n < 2) push += p * 0.0001f * s; else push += p * 0.0002f * s;` (`BtlUnitApplyDamage`) |
| a float constant is not moved out of the loop | the local is set inside the expression, `Draw(x, (height = 300.0f - y))` (`EnvShadowDraw`) |
| a single zero store doubled into delay slots | one `if (a && b) { } else { x = 0; }` |
| the statements' order in a state machine is a guess | many have an unoptimised copy in `src/modules/`: read it there |
| `.rodata` differs, the code matches | `case` order, a listed case that is missing, or a double constant with other digits (6.283184) |
| **Conversions and calls** | |
| `__fixunssfsi` called before a loop, its result kept on the stack or in a register | the source is a cast, `(u32)(glow * 160.0f)`: only the compiler's own call can be moved out of a loop, `__fixunssfsi(...)` written out stays (`func_0013C110`, 6092 to 678) |
| `or` of two masked parts where the disc has `addu` | one part is a cast, `(u8)(u32)x + ((u32)y & 0xFF00)`: with two `&` the compiler sees that the bits are apart |
| a colour's calls and masks interleaved another way | a statement for each step: `color = a & 0xFF000000; color \|= b & 0xFF0000; low = c & 0xFF; low += d & 0xFF00; color += low;` (`func_0013CB10`) |
| products of a sine and a cosine in the wrong registers | a variable for each, not one `c` for both |
| `v0` and `v1` exchanged after calls, all through a function | a callee declared `s32` that is `void` (or the reverse): compare with its declaration in matched files (`func_00148CB8`) |
| the `lui` of a global kept in a register over a loop with two exits | `for (i = 0; i < 4; i++) { if (list[i].count == 0) { break; } ... }`, not `i < 4 && list[i].count != 0` in the header (`func_00148CB8`, 1295 to 445) |
| only the stack slots of spilled variables differ | the slots go by the order of declaration: a counter declared in a block round its loop comes after the compiler's own (`func_0014A520`) |
| the frame is larger than the disc's by one structure, and late structures lie where early ones did | two sibling blocks: what the second half uses is declared in the second (`BtlUnitInfoDraw`: a box, then two tints and a scale) |
| `li 5`, `slt`, `addu`, `addiu 6`, `movz` for the end of a list's rows | one `?:` with the count written out twice, `end = LEFT <= 5 ? LEFT + i : i + 6;`, after the index and the pointer to the first row; the index starts at the first row itself, without a `first` (`BtlUnitInfoDraw`, 4890 to 0 with the same three statements in its three lists) |
| `sw zero` where the disc stores `0.0f` from a float register | the stores are chained: `a = b = 0.0f;` |
| many per-unit tables cleared with the stores in another order | write them in address order, each with its real type (`func_0014A520`) |
| twenty vertices' stores in another order | chains in ascending order, `v[0].x = v[2].x = v[4].x = ...`; heights stepped in a `switch` first and copied to the others after it (`func_0013CB10`) |

### The battle's first half, second pass (0x108000-0x136000)

| Difference | What closed it |
| --- | --- |
| a parked file only comes near with `#pragma nosched` | doubt the pragma first. Three of three that had it were ordinary files with a wrong type: a colour written as `u32` where it is a union, a slot's pointer read as the wrong type (`FxHitSpawn`, `FxTraceStripAlloc`, `func_00117270`) |
| stores of `s32` fields that will not move past a call through a slot | the slot is read as an `s32`, `((s32 (*)(void))*(s32 *)syRandSlot)()`: its load then depends on the stores before it (`FxHitSpawn`) |
| the same call matches in one function and is a few registers off in the next | the slot's macro in `slots.h`: whether it returns `s32` or nothing decides `v0` or `v1` for the `jalr`. Try both over every file before writing a local cast (`njPopMatrixEx` returns `s32`; `njRotateY` and `njCnkMotionTransformXYZ` nothing) |
| one call through a slot has its pointer in `v1`, those around it in `v0` | that call alone is `void`, the ones around it return `s32` (`func_0010E3F0`) |
| the same, for a function's last call, and no tail call | the function is declared `s32` and has no `return`: its last statement is the `void` call (`DebugEncountPage`) |
| the high halves of two globals exchanged at the end of a function | the order of the two stores in the source, not only the names. gcse hashes names, but `asm("name")` on a declaration also changes the order, which avoids a new name (`BtlAreaTargetMask`) |
| registers of string addresses exchanged, in a file whose neighbour has strings too | join the two functions and write the neighbour's last strings as `STR_`: the literals are numbered through the file (`DebugEncountPage` needs two to five before its own; the piece of `.rodata` stays in one part) |
| a group of zero stores in an odd order, the same one in several places | one chain, `a = b = c = d[0] = d[1] = ... = 0;`, in an inline function that resets the state (`func_0010E3F0`) |
| `lw -8(base)` for a global that seems to be separate | both are members of one struct: the compiler reaches the first from the address of the second (`btlStageSetup`) |
| `out` and `frame`, or two other pointer parameters, exchanged | one of them has more uses in the source: write the values to `out[]` at once and work on them there (`out[1].x = (out[1].x - out[0].x) * stretch + out[0].x`). The dead stores go, their uses still count (`func_00135F80`) |
| `daddu a1,v1` after the load of the next chunk's header, or `andi` of the word the loop tested where ours loads it again | no variable for the header: read `*part` at every test, in `for (;;) { if ((*part & 0xFFFF) == 0xFF) { break; } ... part += (*part >> 16) + 1; }` (`ModelVlistJitter`, `EnvStageZoneInit`, `ModelCalcBounds`) |
| a plain copy where ours has `andi 0xff` | the byte is in an `s16`, copied from an `s32` that holds it (`TextLineFit`) |
| a constant offset folded into a load that the disc adds first | the whole index is a variable: `glyph = (*text - ' ') * 2 + 1;` (`TextWidth`) |
| a product computed in both arms of a `?:` | the `?:` is a factor: `(speed * 9.6f) * (cond ? a : b)` (`BtlUnitMoveToTarget`) |
| the same `unit << 7` computed twice | a variable in the first part, `walk->unit` read again in the later one (`UnitHiddenNodeSet`) |
| `sw zero` ahead of a group of float stores | the field is an `f32` cleared with `0.0f`; the struct copied from is `const` (`func_001215C0`) |
| a scheduling barrier where there is no code, registers of the values used there exchanged | an `if` whose two arms are the same (`if (flags & X) { A } else { A }`, a slip in the source): they are merged, but the block's edge and the doubled use counts stay (`func_001198A0`) |
| one extra register copy of a pointer just returned | a chain: `spark = group->sparks[i] = Alloc();` (`PtclBtlDustSpawn`) |
| all of a function's stores of `s32` before the loads of the slots called next | every slot read as an `s32`, also `njSin`, `njSqrt`, `acosf` and `atan2f`; each `case` and loop its own locals (`PtclBtlDustSpawn`, `BtlCamProcMotion`) |
| only one slot's pointer in `v1` instead of `v0`, and its own return type does not matter | the call *after* it: one of the plain ones around it reads its slot as `s32` or returns one (`BtlCamProcMotion`) |
| a pointer set before the call that comes ahead of the loop using it | set by a statement of its own there (`unit = btlUnits; n = 16; Free(&wall);`), not in the `for` (`BtlPathDebugDraw`) |
| a list's pointer loaded again in every turn | its items are written through a union, such as `NJS_COLOR` (`BtlPathDebugDraw`) |
| a cursor stored before the item it gave | `value = *cursor; cursor++; list[i].x = value;` (`EnvStageLoad`) |
| the constants, loads and stores of a drawn rectangle in another order | the natural orders first: `u0, u1, v0, v1` for the texture and `x0, y0, x1, y1` for the place, in every rectangle (`IpStatusPanelsDraw`, 3226 to 1279 with little else) |
| the arguments of a call set up in another order | the parameter order may mix floats and integers: `(out, time, frame, stretch)` compiles to the same callee as `(out, frame, time, stretch)` but not to the same caller (`IpStatusPanelsDraw`) |
| a store that waits behind the next call's arguments, after an `if`/`else` that computes the value | store in both arms rather than through a variable: the merged tail stays in its own block (`IpStatusPanelsDraw`) |
| two spilled counters in each other's stack slot | the order of their declarations (`IpStatusPanelsDraw`) |
| a copy of a base register ahead of one of two equal wait loops, hoisted by the loop pass | the loop counts its turns in a variable nothing reads: `s32 spins = 0; while (btlElapsedVblanks <= 0) { spins++; }`, in an inline function used in both arms. The dead count leaves no code (`BtlMainLoop`, 125 to 0). An empty wait loop has the same instructions otherwise |
| two constants stored side by side have each other's registers, and swapping the stores does not help | one of them is a variable set at the top of the block, ahead of a call: `s32 step = 1; SePlay(...); ... unit->next_step = step;`. The constant is loaded again after the call, but its place in the allocation order is the variable's (`BtlUnitApplyDamage`) |
| the same with three float constants in a block, in `$f0` to `$f2` | count the values that live only in that block. For exactly three, local-alloc sorts them with a hand-written exchange that gets some orders wrong; for four or more it calls `qsort`. A pointer variable of the block's own, where ours reuses the function's `p`, is the fourth (`FrameEffectSlideDraw`; "Register N used ... in block B" in the `-da` dump `.lreg` lists them) |

### FIELD's parked near misses

| Sign | Lever |
| --- | --- |
| a constant hoisted out of a loop ranks below the loop's other registers, only registers differ | the store of it is written twice in the loop (`v[3] = 1.0f;` before and after filling `v[0]` to `v[2]`): the first is dead and dropped, but its use counted (`AreaBoxCornersHit`, `AreaTriggerBoxTestSphere`) |
| float products in the wrong registers in a function that ends in a call through a slot | the call does not pass the function's own float parameter on: it is still in its register, and passing it adds an instruction that lengthens the lives (`DrawQuadTexture`) |
| a loaded byte and the pointer it is stored through swap registers, under `#pragma nosched` | the order of the statements decides whose life is longer: compute the entry's address in parts (base, offset, sum), and store the byte a statement later (`MdlFileLoadTables`) |
| a loop's registers for the high half of a global's address differ, and a plain `for` has them right but for a test ahead of the loop | the loop is a `do`-`while`, and a statement in it stands in two equal arms (`if (gSaveData != 0) { place++; } else { place++; }`); a counter cleared in the delay slot of the test around the loop is cleared before that test (`FieldCompassDraw`, 275 to 0; the permuter found the arms) |
| zeros stored to float fields leave in another order than the disc's | store them as integers (`MenuWindowsSetup`, 230 to 60 with a dropped double store) |
| an inner loop's counter is cleared before the test around the loop, the disc clears it just before the first call in it, next to the outer counter's `i + 1` | the `i + 1` is a variable: `next = i + 1;` at the top of that block, the counter cleared two statements later, and the body using `next - 1` for `i` (`ShopDrawBuyEquipPage`, 125 to 35) |
| two long-lived registers swapped whose priorities in the global allocation differ in the third digit | a constant used once in the loop, held in an `s64` set at the top of the body (`s64 lower = 2;`): the wider set is still there when the lives are counted (`ShopDrawBuyEquipPage`, 35 to 0; the permuter's, an `s32` does nothing) |
| a loop counter that needs more counted uses | tests on it with equal arms (`if (j < 0) { n = v; } else { n = v; }`): the test counts and leaves no code when the arms copy a variable that is used afterwards. Arms with stores, or that set something unused, are gone before the count. Tests against other constants than 0 leave the constant behind. Where the arms stand bounds what the first scheduling pass can move (`ChrTenantSetupRecord`, 60 to 10, not kept) |
| `extern const` on a table changes nothing, and stores before the table's loads hold them back | the loads are arguments of a `static inline`: there the load loses its "unchanging" mark. Assign the fields directly, or read the table into locals (`MenuWindowsSetup`, 60 to 0) |
| a copy loop's pointers are biased to the wrong field, or the induction variables' registers are exchanged | the `D_` symbol indexed is the folded address of element -1 of a real array: index the real array `[i - 1]` with `i` from 1 (`njCnkSetGaMultiLightMatrices`, 155 to 0; its sibling uses `[n - 2]`) |
| two constants loaded side by side exchange registers, with values computed ahead of a loop | write the loop's invariant values inside the loop, in the order a matched sibling has them: the loop pass hoists them to the same place, but the first scheduling pass saw other instructions (`thDrawFade`, 20 to 0) |
| stores to a structure after a call leave in another order and the scheduler will not move them | the buffer read beside them is a union, whose members alias everything: read it through a plain struct, and give the fields the pointer types that make the right stores alias (`scePadPortOpen`, 220 to 0) |
| a value stays in an argument register where the disc frees it | a message printed on that path takes the value as an argument (`__th_PolygonEntry`, 220 to 0) |
| hand-translated assembly: a pointer's register priority is too low and a tail is scheduled another way | write every load and pointer step of the original sequence, dead ones included, as a matching sibling block has them; the compiler drops them but the scheduler and allocator have counted them (`func_002714B0`, 375 to 0) |
| a zero (or other constant) holder is in an unexpected float register, or saved registers are one off | an unused float test before the initialisation (`if (x < 0.0f) { x = -x; }` on a value nothing reads): it leaves no code, but its constant lives in several blocks until `jump2`, so the global allocation places it (`MapBorderSlide`, 10 to 0) |
| saved registers and spills all differ, and a `lui` of a global used once is in another temporary (a1, a2, a3: the reload sequence) | the pointer is also set from that global at its declaration, and set again where it is used: the dead first load still makes gcse share the address. Drop any explicit `next` pointer first; spill slots follow the declaration order (`ShopDrawMemberCards`, 405 to 0) |
| a constant stored to an integer field before a slot call is scheduled too late, or exchanges registers with a neighbouring `lui` | read the slot as `*(s32 *)Slot` (the `slots.h` macro), not `*(void (**)())Slot`: the integer store may alias the first and not the second, which changes its priority in the first scheduling pass; the reverse when the constant is too early (`MenuDrawMemberPanels`, 466 to 0) |
| a test below its body, reached by a jump, that ours moves up or copies to the front | the test needs two ways in, or `cygnus_merge_blocks` moves it to the jump: an inline that sets one variable on both paths (`flag = a; if (flag) flag = b; return flag;`) as the `while` condition (`MapCollSlideChrs`, 815 to 0) |
| the `%hi` of a global tested at the bottom of a big loop is rebuilt in an odd register, with copies in delay slots, where the disc has a plain `lui v0; lbu v1` | gcse's PRE moved it because an inner loop always reaches the test (the `.gcse` dump has "copying expression" lines for that `high`). An exit test ahead of it that is constant but only folds after gcse stops the move: a local that is never set, `if (stop \|\| gDone) break;` (`MsgRunCommands`, 1495 to 0) |
| a value loaded right after a call is in v1 where ours has v0 | the call returns a value that is not used: correct its prototype (`MsgRunCommands`, `SndPlay`) |
| hoisted addresses get each other's saved registers, or the wrong ones are spilled | the pseudos are numbered in the order of gcse's hash table, whose size is `(insns / 4) * 2 + 1`, counting what cse left. Pad the function with pairs of `da = db + 1; db = da + 1;` and watch the score cycle: if some pad gives 0 the source is right but for its instruction count, so look for a form that changes the count, such as a field read once into a local (`DebugMapJumpPage`, 555 to 0) |
| a function's literals and hoisted string addresses are off, and a literal it uses is emitted by an earlier function | they are one original file: put the functions together and the numbering is right without `NUMBER_STRINGS` (`debug_pages.c`) |
| too few saved registers, `%hi`s that should be live together are not, and stores of parameters to globals come out in another order | store the parameters before the code that computes from them: a store that is a value's last use is scheduled earlier, because it frees a register. The `.sched` table and the lengths in the `.lreg` dump show which stores moved (`thSetScissor`, 1375 to 0) |
| statements around a call are scheduled on its other side, and a value the disc has in an argument register is elsewhere | the callee takes one more argument than the extern says: check every extern against the matched definition (`thTexBind` and `thTexRowsByteSize`; `MsgRunCommands` and `ChrTenantFindByMessage`) |
| a chain of ORs is grouped another way than the disc's | combine regroups the earlier terms when the last one collapses: end the chain in the term that folds, a masked shift (`(th & 3) << 30`) or a variable just set to 0 (`csa << 24`) (`thTexBind`) |
| an early `return` has the epilogue's `ld ra` in its delay slot where the disc has a store | the store is written before the test (`thTexBind`) |
| the frame is larger by unused 4-byte spill slots in the middle of the others | an `if`/`else` that sets a variable to the same value in both arms: the conditional move made of it is dropped by combine, and a bare `(use (reg` is left in the `.combine` dump for each register of the condition, which then gets a stack slot and no hard register (`pvrConvTextureFullSize`; `_strtod_r` has the same gap from 64-bit masks that cancel out) |
| the spill slots gcse makes are in another order | they follow the hash value printed in the `.gcse` dump's "Expression hash table", which depends on the register numbers (declaration order) and the table's size (the instruction count before gcse): add N dead assignments to learn how many instructions the source is short, then look for what the original had there (`pvrConvTextureFullSize`, 298 to 0) |
| in several loops of a long function two temporaries exchange registers, and no statement order moves them | the part holding the loops is one loop level deeper: a `do { ... } while (0)` round it, left by `break` where the code gives up, which weighs the loops' registers higher (`thEntryDraw`, 165 to 0) |
| a constant offset folds into a packet's address where the disc keeps it in the store, or the address is formed after a constant the disc loads later | an inline helper for each slot (`d[4]`, `d[2]`), taking the packet through a pointer set just before; setting the pointer again in a branch makes the address in that branch's loop a copy (`thEntryDraw`) |
| saved registers that the function never uses, or a load that is there at the first scheduling pass and gone from the code | a test in front of code whose result nothing uses, with two instructions or more in the dead arm (one becomes a conditional move and goes early): it is still a branch when registers are given out and is deleted afterwards, so the tested value has had its register (`movDrawFrame`, 1630 to 0 with stand-in tests, parked: what the original tested is not known) |

`tools/fast/check.py` takes many files at once (thousands a run, about 600 a second without `--diff`):
write every combination to a file of its own in `build/` and sort the scores when `variants.py`, which
prints only the best, hides the ones that get one thing right.

`tools/permute.py` loses the body of a `static inline` in some files (`MenuWindowsSetup`): score its best
with `check.py` before believing it.

`cc1` is not stripped: a gdb breakpoint on `allocate_reload_reg` printing `last_spill_reg` and `spill_regs`
shows every reload choice in order, and the "Spilling for insn" and "Spilling reg" lines of the `.greg`
dump show which registers were freed (`MsgRunCommands`).
