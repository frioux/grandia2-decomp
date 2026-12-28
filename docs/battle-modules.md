# The battle modules (`BTL/BIN.AFS`)

Code on the disc that is in none of the seven code files: one relocatable MIPS
module per party member, enemy and effect, which `BATTLE.BIN` loads and
relocates as it needs them. Everything here is read from the loader's code and
the files' headers.

`tools/btl_modules.py` lists them, disassembles one (naming what it reaches in
the other programs), finds the modules that use a given slot and prints the
export table. It needs the disc and `rabbitizer`, so run it in the build
container: `tools/remote.sh python3 tools/btl_modules.py list`.

## Size

| | |
| --- | --- |
| Modules | 160 (`BIN.AFS` has 166 entries, some empty) |
| `.text` | 2.77 MB in about 5800 functions |
| Different functions, relocated fields ignored | about 1600, 1.63 MB |

That is several times the code of `BATTLE.BIN` (361 KB). The function counts
come from the tool's boundary heuristic, so take them as close, not exact.

## Format

Each entry is a little-endian ELF32 file of Sony's IOP-module style
(`e_type` 0xFF80) used for EE code, with a `.iopmod` section, one loadable
segment and no symbols.

| Part | What |
| --- | --- |
| program header of type 1 | `.text`, `.rodata`, `.data`, `.bss`, linked at 0; in the file from offset 0x90 |
| `.rel.text`, `.rel.rodata`, `.rel.data` | `Elf32_Rel` entries, all against symbol 0, that is, the load address |
| `e_entry` | the entry point, an offset into the segment (0 in the ones looked at) |

Relocation types present: `R_MIPS_32`, `R_MIPS_26`, `R_MIPS_HI16`,
`R_MIPS_LO16` (the loader also handles `R_MIPS_16`). The addends are in place,
so **the file's bytes are the module linked at address 0**.

## The loader

| Function | What it does |
| --- | --- |
| `ModuleEntry(file)` (0x15FD18) | calls the relocator and returns the entry point |
| `func_0015FAC8(file)` (not yet matched) | relocates the file where it lies and returns `segment + e_entry`. It takes the segment from the program header of type 1 with a non-zero file size, then applies every section whose name starts `.rel.`. |
| `func_0015F970(segment, rel, low)` (not yet matched) | one relocation. `low` is the signed low half that completes a `R_MIPS_HI16`: the relocator takes it from the next `R_MIPS_LO16` of the same section. |
| `func_0015F8C8`, `func_0015F908`, `func_0015F938`, `func_0015F960` | unaligned read and write of a word, sign extension, the carry of a high half |

The module runs inside the buffer `ArchiveRead` returned; nothing is copied,
and `.bss` is not cleared (it lies over the unloaded tail of the file, so
likely the modules do not rely on it). The caller flushes the caches
(`(*0x103E64)(0)` and `(2)`) before calling in.

## Who loads what, and how it links back

A module is linked against `BATTLE.BIN` only through fixed addresses: the
export table `ExportTableInit` writes at 0x108050 to 0x1083AC (functions and
pointers to variables; `btl_modules.py exports`) and the main executable's
tables from 0x100000 (`docs/binaries.md`). `BATTLE.BIN` in turn knows nothing
of a module but its entry point and the function pointers the module stores in
the record it is given.

| `BIN.AFS` entry | Loaded by | Called as |
| --- | --- | --- |
| `c - 1`, `c` = character 1-7 | `BattleLoad`, for each of the four party records (0xE0 bytes each, 0x163708) | `entry(record)`; then `record+0x18`, if the module set it |
| from the enemy number `e` (below) | `BattleLoad`, for each enemy record (0x163A88) | the same |
| `n + 0x42` for effect `n` below 0x3D, else `n + 6` | `EffectLoad(n, ...)` and `func_0015E070` | `entry(&effect)` returns the function called every frame until `effect.active` is 0 |

Effect records are at 0x170910. Since `n + 6` for `n` from 61 to 120 gives 67 to
126 again, effect `n` and `n + 60` share a module.

The enemy's entry is `e` plus an offset chosen by range (the code is at
0x145410-0x145504):

| `e` below | 51 | 100 | 111 | 121 | 131 | 141 | 151 | 161 | 171 | 181 | 191 | 201 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| entry is `e` + | 6 | -14 | 33 | 28 | 22 | 16 | 9 | 2 | -5 | -12 | -20 | -26 |

For `e` from 111 up this also sets `gSpecialBattle` to 1 to 9 by range (a
second table, for `e` from 11 to 105, sets 10 to 13).

## In the matching build

`tools/modules.py` puts the modules into the build as an eighth program,
`modules`, which the tools (`check.py`, `levers.py`, `sweep.py`, `permute.py`,
`twins.py`, `add_wins.py`, `decomp.py list/status/asm/draft`) take like the
others.

- `make split` places module *n* at its own base (from 0x01000000, each a
  multiple of 0x10000, so relocating changes only upper halves) and writes
  them as one image, `build/modules/modules.rom`, with their assembly in
  `asm/modules/`. Function boundaries and jump tables come from the
  relocations and the control flow. Nothing of this is in the repository.
- Functions equal apart from relocated fields, and referring to things in the
  same pattern, are one group (1616 groups for 5819 functions). A group is one
  file, `src/modules/<address>.c`, named after the address of its first copy.
  Calls and data in it are named by that copy's addresses.
- `make check` compiles those files and holds each to every module that has a
  copy: the same bytes with that copy's addresses in the relocated fields,
  relocations exactly where the module's table has them, and the same jump
  table. A module with these functions replaced by the compiled ones and
  linked at 0 is therefore the disc's. Putting a rebuilt module on a disc
  would further need the ELF container written again; that is not done.
- `make progress` counts the different functions, and every copy, in a row of
  its own that is not part of the seven files' totals.

## How they were built: `-O0 -g`

Nearly all of the modules' own code was compiled without optimisation and
assembled for debugging (frame pointer in `$fp`, every variable on the stack,
empty delay slots). Files under `src/modules/` are built that way
(`compile.optimisation`); the compiler's libgcc routines that each module
carries, and a few others, were not, and their files say `#pragma O2`.

Such code is close to a transcription of its source, which
`tools/fast/o0.py modules` uses: it runs the instructions symbolically, reads
each statement's expression off the registers where it ends (a store, a call, a
branch) and the `if`, `while`, `switch` and `&&`/`||` off the branches' shapes,
then compiles and scores the result. Its first run matched 289 of the 1616
functions in 11 s.

`o0.py modules --cluster` groups the near misses by how they first differ; add
a rule for the biggest group, behind a name in `FLAGS` if it isn't always
right (the flags are tried singly and then together, and the best score wins).
Source shapes that show in `-O0` code, all of which `o0.py` writes:

- Operands are loaded in the order they were written, so `a < b` with `b`'s
  load first was written `b > a`; the same goes for `==`, `!=` and float `+`
  and `*`.
- `v4->e[i].a = 0` on a member array of structures loads the base, then the
  index; `++` and `--` on it compute the address once less than `x = x + 1`.
- `((Elem *)p)[4].v` through a global pointer keeps an `addiu` that a single
  member chain would have folded into the load's offset.
- `a->x = a->y = 0` loads both addresses before the first store.
- A user label costs a `nop`: cases that reach shared code after a `switch`
  `break` to it and the others `return`, rather than `goto default`.
- A float cleared in a local array is `v[i] = 0`, not an integer store.

Levers (`tools/fast/sweep.py modules`) then fix most of what only differs in
operand order.

A module's function can't have data of its own (`.data`, `.sdata`, `.bss`),
like any other C file here; strings are declared `extern`.
