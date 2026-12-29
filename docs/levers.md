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
| scores that no rewrite moves | the pragmas (`#pragma cc 991111-01`, `oldas`, `nosched`), tried again after each real improvement: one that helped a bad draft can be what keeps a good one from matching |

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
| an address formed just before its two uses, with only its `lui` hoisted to the prologue | a local initialised with it at the top and assigned something else before it is read: `s8 *end = D_0040C250;` (`njPrintFlush`) |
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
| an init `x = 0.0f` copied through registers (`mtc1 $f3; mov $f22, $f3; mov $f21, $f22`) | a variable the loop sets again starts the chain, with other statements between: `x = 0.0f; hits = 0; lastx = x; lastz = lastx;` (`MapBorderSlide`) |

The word-at-a-time string routines (`strlen`, `strcpy`, `memchr`, `memcpy`,
`memset`, `strcmp` and the rest) are probably not output of this compiler: they start on
4-aligned addresses, keep an extra copy of the incoming argument and fill delay
slots that ours leaves empty. newlib's own source with every pragma we have
stays at 700 to 2700.
