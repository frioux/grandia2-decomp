# Levers: what closes a mismatch with this compiler

Measured with ee-gcc 2.9-ee-991111 `-O2` on this code base. `tools/fast/levers.py`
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

## Files compiled with the later compiler

Most of libm comes from `#pragma cc 991111-01`, a later build of the same
ee-gcc 2.9. Where `fabsf` is a call, the file also needs `#pragma nobuiltin`. This
compiler writes the two `nop`s in front of a divide itself, so the fix-ups do
not add them.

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
| `cvt.s.w`, `cvt.w.s`, `trunc.w.s`, after `mtc1` or not | none of the 2770 conversions on the disc is in a slot |
| `ei` | game code needs it; the only 3 of 48 in a slot are in Sony's library code (`libkernl`), which this rule would not match |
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
| three floats read or written with an `addiu 4` between, then offsets 0 and 4 | `*to++ += *from++;` for each axis, a pointer variable for each walk (`func_00130658`, `FxTraceSparkUpdate`, `func_0011B338`, `func_0012FF00`) |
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

A parked draft can also be wrong in what it does: an argument left out
(`&at` in `SePlay`), a count or an index off by one, rows of a table paired
with the wrong result. Compare what it does with the disc before how.
