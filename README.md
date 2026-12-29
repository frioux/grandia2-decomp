# Grandia II decompilation

A work-in-progress decompilation of Grandia II (USA) for the PlayStation 2 (`SLUS_201.94`).

No game data is included, and none may be added: you need your own disc.

Progress: https://frioux.github.io/grandia2-decomp/

The decompilation is **matching**: the C and the assembly in this repository
build the game's seven code files back byte for byte.

| File | What |
| --- | --- |
| `SLUS_201.94` | main executable |
| `BIN/FIELD.BIN` | field, dialogue, menus |
| `BIN/BATTLE.BIN` | battles |
| `BIN/GR2TITLE.BIN` | title screen |
| `BIN/GR2MOVIE.BIN` | movie player |
| `BIN/ENDING.BIN` | ending |
| `BIN/COPYLOGO.BIN` | logos |

## Building

You need a Linux machine (or VM) with Docker or Podman, and your disc's files
extracted to a directory. Only the seven files above are read.

```sh
tools/docker.sh true                              # build the image once
DISC=/path/to/disc tools/docker.sh make setup     # copy, verify, get compilers
tools/docker.sh make -j16 check                   # split, build, compare
```

`make check` ends with one line per file:

```
OK       SLUS_201.94
OK       FIELD.BIN
...
```

From a machine that only edits (such as a Mac), `tools/remote.sh` copies the
sources to a build machine and runs the same commands there:

```sh
tools/remote.sh make setup
tools/remote.sh make -j16 check
```

It defaults to the host `nobara-pc`, the directory `~/grandia2/work/repo` and
the disc in `~/grandia2/disc`; set `REMOTE`, `REMOTE_DIR` and `REMOTE_DISC`
for others.

## Playing a build

```sh
make iso                               # iso/grandia2.iso, from build/
```

builds a disc image from your original one and the built files; with a
matching build it is identical to the original. `tools/boot_test.sh` boots an
image unattended in PCSX2, and `make mod` builds modified code
([AGENTS.md](AGENTS.md)).

## Compiler

| | |
| --- | --- |
| Compiler | Sony ee-gcc 2.9-ee-991111-01 |
| Flags | `-O2 -G0` |
| Assembler | `ee-as` from ee-gcc 2.96 (`-EL -mcpu=r5900 -mabi=eabi -G0`) |

`make setup` downloads both from
[decomp.me's compiler archive](https://github.com/decompme/compilers).
`tools/fast/g2cc.c` is the recipe. Quirks:

- The compiler's assembly must go through that old `ee-as`: current GNU `as`
  rejects some of it, and fills delay slots and float hazards differently.
- `ee-as` writes a symbol table that current `ld` rejects; a pass through
  `objcopy` fixes it.
- Functions are 8-byte aligned, so objects get their `.text` alignment set to
  8 (the assemblers would say 16).
- The disassembly is assembled with current GNU `as` (`-march=r5900`).

## Layout

| Path | What |
| --- | --- |
| `config/` | splat configs (one per file), symbol names, milestones |
| `src/`, `include/` | decompiled C; `src/mod/` changes to the game, off by default |
| `tools/` | build, checking and decompilation tools |
| `docs/` | notes on the binaries |
| `asm/`, `assets/`, `disc/`, `build/` | made from your disc; never committed |

[docs/binaries.md](docs/binaries.md) describes the files, how they load and
what they are built with. [AGENTS.md](AGENTS.md) describes how to decompile a
function.

