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

## Proposal: adding them to the matching build and the progress page

Not built.

1. **Config by generation, not by hand.** A tool writes, for each module, its
   function boundaries and symbols from the ELF (`R_MIPS_26` targets and
   `HI16`/`LO16` pairs give every internal reference), under
   `config/modules/`: addresses and sizes only.
2. **Match by shape, once.** Group functions whose code is equal apart from
   relocated fields (1616 groups against 5800 functions). A group is one C
   source, compiled into every module that has it; `tools/fast/twins.py`
   already does this across the seven files.
3. **Check by linking at 0.** Since the file holds the module linked at 0, the
   test is that our objects linked at 0 give the same `.text`, `.rodata` and
   `.data` bytes. No relocation table needs to be rebuilt for the check. To put
   a rebuilt module on a disc, `ld -r` output would have to be turned back into
   this ELF form; that is a separate, later step.
4. **Progress:** one more row, `BTL modules`, counting different bytes (a group
   counts once), with the all-copies figure beside it, so that the totals of
   the seven files stay comparable with earlier reports.
5. **First targets:** the functions that appear in most modules, since each
   match there counts everywhere, then the seven party modules.
