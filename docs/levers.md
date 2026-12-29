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

### Large functions of the battle (0x136000 to the end)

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
| chains of load, shift, convert, store done strictly one after the other | one variable takes every step: `c = colors[i]; c = Fade(c, alpha); vertex[i].color = c;` |
| **Types** | |
| loads of a run of copies in another order, in groups | the scheduler groups them by type. The field and the global it is copied to have the same type, or a load moves away from the others (`BattleLoad`); numbers that are copied between structs are often pointers (`func_0014C290`) |
| stores of colours among floats in another order | the colour is `NJS_COLOR` (`include/ninja.h`), a union: stores to it stay where they are written. `include/btl_panel.h` has the windows' struct |
| a zero stored among floats in another place | the field is an `f32` or a pointer, not an `s32` (or the reverse) |
| a state's store stays before the stores of zeros after it | the state is a union member (`StateWord` in `func_0013F218`) |
| the next call's pointer, or a value kept over a call, in `v1` instead of `v0` | the callee returns something: declare it `s32` even if nothing uses it |
| `lui` of a global kept in a saved register over the call whose result it gets | the callee's return type is not the global's (`void *` to `Item *`): the address is formed first. With equal types it is formed after the call |
| a constant argument in the wrong register, and stored to a struct as well | it is not an argument: count the arguments in functions that are matched (`njSetPaletteMode` takes one) |
| two registers of a motion and its event list exchanged | the list is a pointer; `include/btl_motion.h` has the macros |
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
| many per-unit tables cleared with the stores in another order | write them in address order, each with its real type (`func_0014A520`) |
| twenty vertices' stores in another order | chains in ascending order, `v[0].x = v[2].x = v[4].x = ...`; heights stepped in a `switch` first and copied to the others after it (`func_0013CB10`) |
