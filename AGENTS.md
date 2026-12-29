# Working on this decompilation

A matching decompilation of Grandia II (USA, PS2, `SLUS_201.94`). Read
`README.md` for the build and `docs/binaries.md` for the files.

## Rules

- **No game data in the repository, ever**: no disc bytes, extracted assembly,
  or text and tables taken from the game. The repository is public. Before any
  push, check `git diff --stat origin/main` lists only source, configs
  (addresses, names, sizes), docs and tools.
- `make check` stays green. Commit only when all seven files say `OK`.
- Stage your own paths explicitly (`git add <paths>`, never `git add -A`).
- Finish what you start: no `TODO` stubs.

## Running things

Everything that needs the disc or the compilers runs in the build container:
`tools/docker.sh <command>` on Linux, `tools/remote.sh <command>` from
elsewhere. `remote.sh` copies the sources over first and copies `config/` and
`src/` back afterwards, so tools that write there work through it. Don't edit
those two while a remote command runs.

Each checkout has its own directory on the build machine: `REMOTE_DIR` if set,
else `grandia2/work/repo` for the checkout named `grandia2-decomp` and
`grandia2/work/<checkout name>` for any other (set it up with
`tools/remote.sh make setup check`).

| Command | Does |
| --- | --- |
| `make split` | disassemble the files into `asm/` |
| `make -j16 check` | split if needed, build, compare with the disc |
| `make mod MOD=MOD_...` | build with mods switched on, into `build/mod/` |
| `make iso` | disc image from the original plus `build/` (outside the container) |
| `make progress` | functions and bytes matched per file |
| `make progress-publish` | publish the status page (run outside the container, on a machine that can push) |
| `tools/decomp.py list <bin>` | functions still in assembly, smallest first |
| `tools/decomp.py asm <bin> <func>` | a function's assembly |
| `tools/decomp.py draft <bin> <func>` | m2c's first draft |
| `tools/decomp.py add <bin> <func>...` | cut the functions out into C files |
| `tools/decomp.py diff <bin> <func\|file>...` | compile just those files and compare with the disc |
| `tools/decomp.py rodata <bin> [<func\|file>...]` | place matching files' `.rodata` in the config |
| `tools/decomp.py remove <bin> <func\|file>...` | give functions back to the assembly (a file's last ones, or all of it) |
| `tools/decomp.py status <bin> [--asm] [--range FROM:TO]` | every function in address order, with size and state |
| `tools/trivial.py <bin>...` | write every function whose shape is trivial |
| `tools/m2c_batch.py <bin>...` | keep every m2c draft that already matches |

`<bin>` is `main`, `field`, `battle`, `title`, `movie`, `ending`, `copylogo`
or `modules`, the battle modules (`docs/battle-modules.md`): there a function
is a file of its own, `src/modules/<address>.c`, so `decomp.py add`, `diff`,
`rodata` and `remove` are not used; write the file and `check.py` it. It
defines `func_<address>`, or the name `config/symbol_addrs.modules.txt` gives
that address (`rename.py modules func_<address> Name ...`; the file keeps its
name).

## Decompiling a function

1. `make split`, pick one with `decomp.py status` (address order, so you can
   take a contiguous module) or `decomp.py list` (smallest first).
2. `decomp.py draft` for a starting point; read `decomp.py asm` beside it.
3. `decomp.py add`. It edits `config/<bin>.yaml` and names the C file under
   `src/<bin>/`. A new file is named after its first function's address; see
   "Modules" for what it is called once its module is known.
4. Write the function there. Functions in a file must be in address order.
5. `decomp.py diff` until it says 100%. It prints the disc's code beside yours
   with relocations applied (` ` same, `~` same operation with other operands,
   `|` different, `<`/`>` only on one side); `--full` shows every line.
6. If the file has jump tables or strings, `decomp.py rodata <bin> <func>`.
7. `make check`, which also proves the addresses of everything referred to.
8. If it won't match, `decomp.py remove` it (or trim the C file). Don't leave
   non-matching C in the tree.

## Fast loop

Compile-and-score without a build. All of these run from your checkout (they
send your sources to `$REMOTE_DIR` over ssh; set it up once with
`tools/remote.sh make setup check`) or on the build machine itself. A score of
0 is identical bytes; 5 per wrong operand, 60 per moved and 100 per missing or
extra instruction. `make check` stays the judge.

| Command | Does | Time |
| --- | --- | --- |
| `tools/fast/check.py <bin> <func\|file.c>... [--diff]` | score C against the disc; `--diff` says which source line each differing instruction is from | 0.05 s on the build machine, 0.4 s from elsewhere |
| `tools/fast/check.py <bin> --all` | every function in `src/<bin>/` (all must be 0) | 1-2 s |
| `tools/fast/levers.py <bin> <func>` | the systematic rewrites, beam search (`docs/levers.md`) | 0.1-2 s |
| `tools/fast/variants.py <bin> <func>` | every combination of the alternatives and statement orders you mark in the C (below) | seconds |
| `tools/permute.py <bin> <func> [--minutes N]` | decomp-permuter, random search | see below |
| `tools/fast/sweep.py <bin> --minutes N` | m2c draft, levers, permuter for everything still in assembly | thousands of functions per run |
| `tools/remote.sh --host make fast-test` | the engine against the build's compiler (`g2cc`) on every C file | 5 s |
| `tools/fast/o0.py modules` | decompile code built without optimisation (the battle modules) and keep what matches; `--show <func>` prints one, `--cluster` groups the near misses by their first differing operations (take the biggest group and teach it the shape) | 5 s |
| `tools/fast/round.sh modules [minutes] --no-permute` | the modules' round: `o0.py`'s readings, levers on the near ones, `make check`, twins | about 15 min |
| `tools/fast/lines.py --verify` | check that line info (used by `check.py --diff`) leaves the code alone | 30 s |
| `tools/fast/twins.py <bin>...` | reuse matched C for copies of a function, and near-copies (other constants and offsets), from any program (then `add_wins.py <bin> --dir build/twins/<bin>`) | 10 s |
| `tools/fast/donors.py <bin>... --from TREE` | take C from another tree of matched code that links the same libraries (never into the repository): exact, near and similar matches to `build/donors/`, with its names (then `add_wins.py <bin> --dir build/donors/<bin>`) | 1 min |
| `tools/remote.sh python3 tools/fast/add_wins.py <bin>` | put the sweep's matches in `src/`; then `make check` | |
| `tools/fast/round.sh <bin> [minutes]` | all of a round in one: sweep, add the matches, `make check` | the minutes plus about 2 |

The sweep's drafts (`tools/fast/drafts.py`) give m2c a context of the
prototypes and externs already in `src/` (`tools/fast/context.py`), so a call to
a matched function gets its real arguments. `sweep.py --only FILE` tries the
functions named in a file, `--game` leaves out the library ranges, `--nosched`
builds the drafts without the first scheduling pass, `--retry` goes over the
unmatched again.

Work in progress goes in `parked/<bin>/<func>.c` (never linked); the tools use
it in place of `src/` when you name the function. Order of effort on a near
miss: `check.py --diff`, `levers.py`, then `permute.py`, then think.

To let `variants.py` try what you are unsure of, mark it with comment lines:

```c
//{             one of these blocks
x = p->a + 1;
//|
x = 1 + p->a;
//}
//P             these statements in any order
a = 0;
d = 2;
//E
```

The engine is `tools/fast/g2score.c` (`make fast`; built on first use): it
runs cc1 and `ee-as` directly, reads the object and scores it in C. The build
compiles with `tools/fast/g2cc.c` (`tools/compile.py` is a wrapper around it),
which shares the engine's assembly fix-ups (`tools/fast/g2fix.h`);
`tools/remote.sh --host make fast-test` compiles every C file both ways and
fails if they differ (run it after touching any of the three). Jobs
default to half the cores (`-j`, or `FAST_JOBS`).

## Jump tables and strings (`.rodata`)

The original objects keep, per function and in function order, the strings the
function uses and then its jump tables (16-aligned). A C file can own its
piece of that:

- **How a file declares it:** an entry `- [0xOFFSET, .rodata, <file name>]` in
  the rodata part of `config/<bin>.yaml`, written by `decomp.py rodata`. The
  C file itself says nothing. The entries between are `rodata` pieces that
  still come from the disc; `decomp.py rodata` regenerates them.
- **Strings** the file owns are written `STR_XXXXXXXX` (the address of the
  string on the disc). `tools/fast/g2cc.c` defines them from the disc at build
  time. **Never write the text itself**: it is game data.
- **Jump tables** need nothing: a `switch` compiles to one. The draft includes
  it. A file whose piece starts 8 past a 16-byte boundary has its tables padded
  by `g2cc`, which reads the config entry.
- A string that other code elsewhere also uses (or that is far from the rest
  of the function's) is not the file's: `extern char D_XXXXXXXX[];`. `diff`
  shows this as "references disagree".
- A file that begins in the middle of an original one numbers its strings from 0
  where the original went on counting, which can exchange registers.
  `NUMBER_STRINGS` (`include/common.h`) moves the numbers; see `SoundTest`.
- If `diff` says `.rodata` matches but it is not in the config, run
  `decomp.py rodata`. With no function it redoes every C file of the binary,
  which is also how to resolve a merge conflict in those lines.
- Tools that compile C themselves: `compile_c(source, out, skew=None,
  binary=None)`. `binary` (for `STR_`) defaults to the source's directory
  name. `skew` is the `.rodata` offset modulo 16; `None` reads the config
  entry of `src/<binary>/<name>.c` and is 0 for any other path, so pass it
  when compiling a copy. `decomp.Comparison(binary, source, workdir)` does all
  of this and finds the address the code implies.

## Things that matter for matching

- Every file is compiled with ee-gcc 2.9-ee-991111-01; no file needs a pragma
  for it (`docs/levers.md`).
- Data is referred to by name (`D_XXXXXXXX`); declare it `extern`. Names with
  an address in them are resolved even if no object defines them
  (`tools/c_syms.py`).
- `const` tables belonging to the file aren't placeable yet: declare them
  `extern`. So is anything that would land in `.data`, `.sdata` or `.bss`.
- A call in last position becomes `j` when it is a statement (`f();`). Where
  the disc has `jal` and a return there, either the source returns the value
  (`return f();` in a function with a non-void return type; give the callee one
  too) or put `NO_TAIL_CALL();` (an empty `asm`, `include/common.h`) after the
  call. Prefer the first where it fits.
- Sony's libraries were assembled with volatile loads and stores allowed in
  delay slots: a library file that needs it has `/* volatile in delay slots */`
  on a line of its own.
- A `switch` gets a table only when its cases are dense enough; a table that
  covers values with no code of their own means those cases are listed in the
  source (`case 3: case 4: break;`).
- Calls through the overlay slot tables often only match with the pointer
  declared as returning `s32`, even when nothing uses the result.
- `j other` at the end of a function is a tail call: just call `other` last.
- `lw $v0, 0x100xxx; jalr $v0` in an overlay is a call through the main
  executable's tables (`docs/binaries.md`). `include/slots.h` names every slot:
  write `njSin(x)`, or `((void (*)(s32))*(s32 *)njSinSlot)(x)` where the file needs
  another type than the header's. `include/btl_slots.h` is the same for the
  battle modules, with the battle's own table. `tools/slots.py` converts files
  written with the addresses; run it after `tools/rename.py`.
- A frame larger than the code needs usually means unused locals.
- Post-increment (`*d++ = *s++`) and indexing compile differently; try both.
- Some files were built without the first scheduling pass: `#pragma nosched`
  (`docs/levers.md`).
- Hand-written library code (`memchr`, the cache routines) is only 4-aligned:
  a function followed inside its padding by the next one goes in a file with
  `/* unpadded text */` on a line of its own, which ends its `.text` at the
  last function's end (`decomp.py add` sees this and writes the line). A C file
  that starts on an address ending in 4 or C is 4-aligned (`g2cc` reads its
  config entry); so is an assembly piece, whose name is its address (the
  Makefile).
- A jump table that is the last thing in its program is not padded on the
  disc: the file has `/* unpadded rodata */` on a line of its own, which ends
  its `.rodata` with the table.
- A function needing small data gets `/* G: 8 */` on a line of its own in its
  file.

## Names

Put names in `config/symbol_addrs.txt` (main) or
`config/symbol_addrs.<bin>.txt` as `name = 0xADDRESS;`, with a comment saying
what the evidence is unless it is obvious. Name only what you have evidence
for.

Rename with `tools/rename.py <scope> <old> <new> <evidence...>` (or `-f FILE`
with such lines) rather than by hand: it rewrites `src/`, `parked/`, `include/`
and `docs/`, adds the symbol file's line and keeps the record in
`config/renames.txt`. `scope` is `all` for the main executable and the tables at
0x100000, `modules` for the battle modules' own functions, else the overlay. `-n` shows what a file of lines
would do, and lines that cannot apply are reported and left out. Lanes working
in parallel propose renames and leave applying them to whoever merges. **After merging or rebasing, run `tools/rename.py`
with no arguments**, then `tools/slots.py`: files written under the old
names (`D_XXXXXXXX`, `func_XXXXXXXX`, slot addresses) get the new ones. A name need not carry its address:
`tools/c_syms.py` gives the linker the address of any name in the symbol files
that C uses and nothing defines. A parked file keeps its file name (someone may
be matching it). A name of data carries `type:u32` in its symbol file line, or
splat counts it as a function when it lies in a code segment.

To merge a lane written under older names, run `tools/merge_lane.py <rev>` on a
clean tree instead of `git merge`: it applies the recorded names to the base and
the lane first, merges configs and symbol files by address, lists the functions
lost (again with `--lost`) and leaves the merge uncommitted.

## Shared types

A struct that several files use goes in a header, not in each file:
`include/battle.h` (units, cameras, sparks), `field_occ.h` (occasion actions),
`field_chr.h`, `field_gph.h`, `field_mappath.h`, `field_pad.h`,
`field_party.h` (party members on the field), `field_node.h` and `field_model.h` (model trees
and placed models), `field_light.h`, `field_map.h`, `field_heap.h`,
`field_read.h`, `field_tex.h`, `field_*_funcs.h` (helpers that several files
hold a copy of, with a suffix), `field_matrix.h`, `field_camera.h` (the camera and
the display), `field_entrance.h`, `field_screen.h` (fog and fades), `field_rain.h`,
`field_particle.h`, `field_wipe.h`, `field_quad.h`, `ninja.h`, `field_member.h` (saved member
records), `field_save.h`, `field_item.h`, `field_skill.h`, `field_card.h`
(memory card list), `field_partypick.h`, `field_menu_state.h` (menu cursors),
`snd_manager.h`, `sd_client.h`, `gdfs.h`, `text.h`, `sys_vars.h`, `card.h`,
`programs.h` and `fade.h` (title, movie, ending and logo) and `sce_*.h`
(Sony's library structures). Look there before
declaring one, and keep a local variant only when a file does not match with
the shared one.

## Modules

Source files are named after modules, not addresses. A file holds one module's
functions, a contiguous run in address order, and has a `snake_case` name that
says what the module is (`src/title/card_screen.c`); `docs/overlays.md` lists
those of the small programs. That is the convention for the whole project;
files still named by an address are those not yet grouped.

- The name is the one in `config/<bin>.yaml`: the `c` entry, and the file's
  `.rodata` entry if it has one. Renaming or merging files means changing those
  with them, then `make check`; `decomp.py rodata <bin>` rewrites the `.rodata`
  entries. A name is used once per binary.
- `decomp.py add` appends to the file that ends where the function starts, and
  otherwise makes an address-named one. Move it into its module when you know
  which that is.
- `decomp.py diff`, `remove` and `rodata` take a function, a file's name or its
  path; `tools/fast/check.py` a function or a path.
- Parked files are named after their function, and the battle modules'
  functions stay a file each, `src/modules/<address>.c`.

For a program not grouped yet, `docs/translation-units.md` proposes where the
original source files begin (`tools/tu_boundaries.py`, after `make check`). The
evidence is thin, so treat it as a hint for picking and naming modules.

## Disc images and boot tests

These run on the build machine itself, not in the container:
`tools/remote.sh --host <command>`.

```sh
tools/remote.sh make -j16 check
tools/remote.sh --host make iso                      # iso/grandia2.iso
tools/remote.sh --host tools/boot_test.sh iso/grandia2.iso
tools/remote.sh --host make shift-test               # moved code still runs
tools/remote.sh --host make mod-test                 # the voice hook works
```

`make iso` takes `ISO=` (the original image, default `~/Grandia II (USA).iso`,
only read), `BUILDDIR=` (default `build`), `FILES=` (a tree of further files to
replace or add) and `ISO_OUT=`. With a byte-identical build the image is
byte-identical to the original (`ISOFLAGS=--identical` checks that).

`tools/boot_test.sh` runs RetroArch with the PCSX2 (LRPS2) core inside
`gamescope --backend headless`: nothing appears on the desktop, and it has its
own configuration and blank memory cards under `~/grandia2/work/isotest/`, so
the user's saves are never touched. One run at a time (it takes a lock), and
it always ends (`--timeout`, default 300 s). It needs `~/retroarch` with
`pcsx2_libretro.so` and `scph39001.bin`, and the Cg libraries of Steam's
runtime. The default test waits for the title screen: about 15 s.

The screen is compared with screenshots of the original disc in
`~/grandia2/work/isotest/refs/` (`title.png`, `field.png`, `field-closed.png`).
They are game data and stay on that machine. To make one, take `shot` steps on
the original disc and copy the right one there; `--help` lists the steps and
buttons. To get to places quickly:

| Where | How |
| --- | --- |
| title screen | shows about 15 s after boot, for 3 s, before the intro movie |
| title menu | `title; press start` (Load Game is selected; `press up` for New Game) |
| the field, with a message box open | `tools/debug_disc.py iso/field && make iso FILES=iso/field`, then `expect field` (6 s) |

`tools/debug_disc.py` changes the disc's `BIN/SYSTEM.INI` and `BIN/FIELD.INI`
(first program, start map, flags, debug mode).

## Mods

Code that changes the game lives in `src/mod/<overlay>/`, behind `MOD_`
switches, and is built only by `make mod`; `make check` never sees it.
`tools/mod_build.py` puts it above the overlay's `.bss` and points calls at it
(`/* hook: Original = replacement */`), so no original code or data moves. See
`src/mod/field/voice_hook.c`. A file with `/* needs: MOD_X */` is only built
(and only hooks) with that mod. The voice acting mod is `MOD_VOICE`
(`docs/voice-mod.md`).

Room: field has 25 KB, battle 30 KB, the others much more. Larger data belongs
in files on the disc. Put many sounds in one archive: the game keeps its file
list in a fixed table and read buffer (`docs/binaries.md`), which
`tools/iso_build.py` checks.

## Status page

https://frioux.github.io/grandia2-decomp/ is the `gh-pages` branch, written by
`make progress-publish`. Publish after each batch of functions. Milestones are
in `config/milestones.json`.

It reports game code and all code. `config/libraries.txt` lists the address
ranges of library code (`binary from to label`); add a range when you have
evidence for it.
