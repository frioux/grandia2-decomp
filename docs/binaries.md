# The game's code files

Grandia II (USA), `SLUS_201.94`, disc VER 1.01. Addresses are virtual.

## Main executable (`SLUS_201.94`)

A stripped ELF with one `PT_LOAD` segment (file offset 0x1000, address
0x250000, 0x1B1984 bytes in the file, 0xEFCBCC in memory). Entry 0x250008.

| Section | Address | Size |
| --- | --- | --- |
| `.text` | 0x250000 | 0x5B91C |
| `.vutext` (VU microcode) | 0x2AB920 | 0x38B0 |
| `.reginfo` | 0x2AF1D0 | 0x18 |
| `.data` | 0x2AF200 | 0x14B55C |
| `.rodata` | 0x3FA780 | 0x6F80 |
| `.lit4` | 0x401700 | 0x14 |
| `.sdata` | 0x401780 | 0x204 |
| `.sbss` | 0x401A00 | 0xDC |
| `.bss` | 0x401B00 | 0xD4B0CC |

`$gp` is 0x4096F0. Only part of the code (from about 0x274C00) addresses
data through `$gp`. The eight `.DVP.overlay` sections after the load segment
are copies of VU microcode for Sony's debugger; they are not loaded.

## What is where in `.text`

The linker kept each object together, so library code and game code are
separate ranges. Evidence: the messages the functions print, the SDK version
tags, the calls between them, VU0 instructions and use of `$gp`. Boundaries
are to the nearest function that shows which side it is on.

### Libraries (about 176 KB)

| Range | Library |
| --- | --- |
| 0x27C218-0x27CD38 | `libdma` |
| 0x27CD38-0x27E0E0 | `libpad` |
| 0x27E0E0-0x285600 | `libm` (newlib: `sin`, `cos`, then the float functions) |
| 0x285600-0x287138 | `libgraph` |
| 0x287138-0x28F188 | `libmpeg` and `libipu` |
| 0x28F188-0x28FE98 | VU0 and VIF helpers (`libvu0`, likely) |
| 0x294618-0x297388 | `libcdvd` |
| 0x297388-0x298570 | `libmc` |
| 0x298570-0x298698 | `libgcc` startup (`__do_global_ctors`, `__do_global_dtors`, `__main`) |
| 0x298698-0x29ADF0 | `libgcc` soft double arithmetic |
| 0x29ADF0-0x2A4EE0 | `libc` (newlib: `memcpy`, `printf`, `dtoa`, multiple precision) |
| 0x2A4EE0-0x2A9E30 | `libkernl`: system calls, SIF commands and RPC, file I/O, IOP reset |
| 0x2A9E30-0x2AB920 | `libgcc` 64-bit integer arithmetic |

The crt0 at 0x250008 is Sony's too. No CRI library is linked.

These ranges are listed in `config/libraries.txt`, so the progress report leaves
them out of its game-code figure.

### Game code (about 195 KB)

| Range | What | Built with |
| --- | --- | --- |
| 0x250008-0x256BF0 | start-up, program loading, memory card screens | |
| 0x256BF0-0x25E170 | Ninja API (`nj_ps2.c`) | |
| 0x25E170-0x262000 | PS2 system layer: `syMalloc`, threads, VIF packets | |
| 0x262000-0x26FA68 | Ninja drawing (`nj_th_ps2.c`) | |
| 0x26FA68-0x272000 | PowerVR textures and palettes (`pvr_ps2.c`) | |
| 0x272000-0x274B18 | texture manager (`th_tex.c`) | |
| 0x274B18-0x276540 | sound start-up, the IOP command queue, disc file access | small data |
| 0x276540-0x2771C8 | GS packet helpers: GIF tags, register writes, DMA chains (`include/gs.h`) | |
| 0x2771C8-0x279E30 | movie player (around `libmpeg`) | small data |
| 0x279E30-0x27C218 | sound driver interface (`sd*`), `docs/stream-audio.md` | small data |
| 0x28FE98-0x294618 | debug console and menu system: its own font, z-ordered windows, widgets, menus, pad and pointer input | small data |

Inside the texture code, 0x270850-0x270E80 is the GS memory allocator: a
doubly linked list of blocks counted in units of 64 words (the heap starts at
unit 0x2BC0 and ends at 0x4000, the end of the 4 MB of GS memory).

"Small data" code addresses globals through `$gp`, so its C files need
`/* G: 8 */`.

## Overlays (`BIN/*.BIN`)

Headerless images loaded at a fixed address: `.text`, `.data`, `.rodata`,
with `.bss` after the end of the file. Each starts with two `nop` words and a
small crt0 at +8 that clears `.bss` and jumps to the overlay's main function.

| File | Load address | End of file | `.data` | `.rodata` | End of `.bss` |
| --- | --- | --- | --- | --- | --- |
| `FIELD.BIN` | 0x178000 | 0x2456B0 | 0x236380 | 0x23BD00 | 0x249A40 |
| `BATTLE.BIN` | 0x108000 | 0x16C24E | 0x1617A0 | 0x166200 | 0x1709A0 |
| `GR2TITLE.BIN` | 0x178000 | 0x18EECC | 0x187A00 | 0x18CA80 | 0x18F150 |
| `GR2MOVIE.BIN` | 0x108000 | 0x10C984 | 0x10B240 | 0x10C500 | 0x10D228 |
| `ENDING.BIN` | 0x178000 | 0x1830E0 | 0x17F9D0 | 0x182F00 | 0x183260 |
| `COPYLOGO.BIN` | 0x108000 | 0x10AD54 | 0x108880 | 0x10AD00 | 0x10AE20 |

Two slots exist, 0x108000 and 0x178000, so one overlay of each can be resident
(for example `BATTLE.BIN` below `FIELD.BIN`).

## Library code linked into the overlays

`BATTLE.BIN`, `GR2TITLE.BIN`, `GR2MOVIE.BIN` and `ENDING.BIN` each carry a
copy of libgcc's software floating point (GCC's `fp-bit.c`, double and single
precision, built without denormal support). `src/lib/fp-bit.c` is the shared
source; one C file per precision in each `src/<binary>/` includes it.

`src/lib/muldi3.c` is the 64-bit multiply (`__muldi3`), which follows them.

`docs/overlays.md` describes the modules of the title, movie, ending and logo
programs and how they hand over to one another.

## Loading

`LoadProgram(number, argument)` at 0x250228 reads the table at 0x2AF204: one
`{ char *name; u32 load_address; u32 entry; }` per program, in the order
FIELD, BATTLE, COPYLOGO, GR2TITLE, GR2MOVIE, ENDING (the numbers 0 to 5; the
later `program06.bin` to `program15.bin` entries have no files). It reads the
file to the load address and calls the entry (the load address itself) with
the argument and a pointer to 0x2AF4F8. `BIN/SYSTEM.INI` picks the first
program.

## Files on the disc

The disc is a DVD with both ISO9660 and UDF. The game uses ISO9660 only and
has no sector numbers of its own: at boot, `0x2751C8` reads the volume
descriptor and walks the whole directory tree (taking the big-endian copies of
each record's sector and size), and afterwards files are found by name
(`0x2754C8`). `SYSTEM.CNF` and the IOP modules are opened by name too. So
files can move, grow and be added.

The walk has fixed buffers:

- the table holds 1408 entries of 32 bytes: every directory record, `.` and
  `..` included, and one terminator per directory (408 are in use);
- directory sectors are read into 0xC000 bytes of stack, each directory 0x100
  plus its size further on than the one before, which leaves about 16 KB of
  directory records, some 300 files, for additions;
- the table keeps 13 characters of a name, so new names should be 8.3.

`tools/iso_build.py` keeps a file where it is while it fits, else appends it,
and refuses an image that would overflow the walk.

## FIELD.BIN: the main loop and the debug menu

The entry at 0x178008 clears `.bss` (0x245700 up to 0x249A40) and jumps to
`FieldMain` 0x1F80E0 (matched). It keeps the argument of `LoadProgram` in 0x23A3A4 and the pointer to
0x2AF4F8 in 0x23A3A0, runs the one-time set-up (`func_001F91E8`, which also
enters state 0), then loops: reads pad 1 into `gFieldPad` (0x239834), runs
`FieldFrameTick`, waits for the vertical blank through the main program's
tables. It leaves the loop when the tick returns below 0 (never does), or when
`gFieldExit` (0x239805) is 1; it then releases what it holds
(`func_001F94E8`) and returns the next program's number (`gFieldNextProgram`,
0x239ECD) with bit 16 set.

### The frame tick and the field's state

`FieldFrameTick` 0x1FA3D8 (matched), in order:

1. a call through the table at 0x102230;
2. 0x222188, then 0x1A8CB0;
3. `FieldGetState` 0x207568 gives the field's state, `gFieldState` 0x247400;
4. pad 2 is read into `gFieldPad2` (0x239838), and 0x1FA330 toggles the debug
   flag (0x2397FD);
5. 0x207778: if set, the tick ends here with a message;
6. with the debug flag set, the debug menu (`FieldDebugMenu`, 0x179458);
7. by state:
8. 0x19C3A8, 0x221FF0, 0x207E90.

| state | what the field is doing | calls | set by |
|---|---|---|---|
| 0 | starting up, then asking for the first map | `FieldStateBoot` 0x1F92F8, 0x1FAAF8 | `func_001F91E8` |
| 1 | changing map | `FieldStateMapChange` 0x1F9E48, then 0x1FAAF8 if 0x239440 is 0 | `FieldMapRequest` |
| 2 | walking about, with the field menu and the shop on top | 0x1FABC0 (first time only), `FieldStatePlay` 0x1FA600 | end of 1, end of 3 |
| 3 | a battle | `FieldStateBattle` 0x1FB380, then 0x1F7510 | `func_001FB0E8` 0x1FB0E8 |
| 4 | nothing: no call of `FieldSetState` passes 4 | | |
| 5 | changing to a map numbered 0x1000 to 0x1FFF | `FieldStateMapChange1000` 0x1FA178 | `FieldMapRequest` |
| 6 | on such a map | `FieldStateMap1000` 0x1FA588 | end of 5 |

`FieldMain` and these are matched, except `FieldStateBattle` and 0x1FAAF8, which
are parked (`parked/field/`). 0x1FAAF8 draws texture 0x1002, a 256 by 32 picture,
in the lower right corner while the field starts and changes map (inferred: the
loading sign); 0x1FABC0 frees that texture at the first frame of play.

A cutscene or a conversation is not a state of its own: it is a message script
running in state 2 (`gMsg.id` 0x236CC0 is not 0xFFFF). While one runs that is
not an 0xExxx message, `func_002074E8` returns 1, and the walking frame stops
the leader. Buttons for the menu are ignored then.

**State 0** (step `D_002393F8`): sound, then font and variable set-up, then
waits for two loads (`func_0020C5F0`, `func_0020E8B8`), initialises the
subsystems and calls `FieldMapRequest`: map 0xD000 entry 1 when the program
argument has bit 0x10, the map at `*D_00236E40` with no entry (the saved place)
when it has bit 0x1, else the map and entry of `func_00206850` /
`func_00206860`.

**State 2**, `FieldStatePlay`: opens the field menu on the button with bit 0x8
(not while a non-0xExxx message runs, not with game flag 0x8F0, 0x8F3 or 0x8C5,
and only when the leader is not moving vertically; with flag 0x8F9 it only
beeps). `gFieldMenuOpen` (0x2397E9) then makes it run the menu
(`func_001AAC68`); otherwise, with 0x2397EA set, the shop (`func_001C27C8`).
The world itself is one function, 0x1F9C38 (matched), skipped while the menu is
open: actors, camera, talking (`FieldTalk`), meeting monsters
(`FieldMonsterContact`), and `MsgTick(2)`. With the debug flag set it is stepped from
pad 1 instead (0x1F9DC0). `FieldStatePlay` also times these parts
(0x239E94, 0x239E98, 0x239E9C).

**State 6** runs 0x1F7510, 0x1C60A0, 0x1F2BE8, 0x1E3B18, 0x19D180, the message
tick and a frame counter (0x239424): no walking party, no menu button. The
maps numbered 0x1xxx are run by the module at 0x1C5698 to 0x1C6B00 (inferred:
a point-and-go map screen).

### Into a battle and back

A battle is state 3 of the field: `FIELD.BIN` stays in memory and `BATTLE.BIN`
is loaded below it at 0x108000.

`func_001FB0E8(encounter)` 0x1FB0E8 (matched) is called when the party
touches a monster (`FieldMonsterContact`), by script code 0x07 sub 5, and from
0x1EEB98. It enters state 3, fills the parameter block for the battle
(`FieldBattleParamsFill`, parked: party members, monster groups, pointers to the
save data and to shared tables) and keeps the encounter record in 0x239448.

**Meeting a monster.** The walking frame calls `FieldMonsterContact` 0x1F5CB0
(parked, `parked/field/`). It does nothing while 0x239358 is 0, bit 0 of
script variable 0x19 or game flag 0x8F0 is set, or a message is running. Otherwise it goes through
the map's monsters; each leads a group of up to four. A member of the party
touches a monster (`FieldModelTouchesParty` 0x1F5B10, parked) when the
horizontal distance is under the member's radius plus 40 and the height
difference is within that radius plus half the monster's (that half held to 40
to 100). Which monster was touched and by which party member sets bits 0x10 and
0x20 of the script variable 0x1A before the battle starts (inferred: who is
taken by surprise).

`FieldStateBattle` 0x1FB380 (parked), step `D_00239450`:

| step | what |
|---|---|
| 0 | fades the sound, opens the battle program's file (0x1FB120), counts the battle in the save data (word at +0x10), frees field blocks, takes a 2 MB buffer |
| 1 | runs the transition effect (`FieldBattleTransitionTick`, until it returns 1) while `FieldBattleLoadTick` reads `BATTLE.BIN` and a data file in the background |
| 2 | waits for that reading to finish (`D_0023944C` 3) and 30 frames |
| 3 | runs the battle: calls 0x108000 with 1 and the parameter block (`FieldBattleRun`). The call returns when the battle is over. Then reloads the area's sound bank (`SndLoadGroupBank`). A result (+0x1E0 of the block) of 1 or 2 ends the field: `gFieldExit` 1, next program 3, the title. Otherwise places the camera and fades in |
| 4 | writes each monster group's survivors back to the encounter record; when none are left, sets the group's game flag and counts the win (word at +0x14) |
| 5 to 8 | wait for the field's own data to be read back, then state 2 |

So a battle is entered and left inside one call, made from the field's own
frame tick: no map is unloaded or loaded, and the map's messages stay bound.

### 0x178000–0x191000: the debug menu

This whole stretch is the developers' debug menu, left in the retail game. It is
not on the path of normal play apart from the call in step 6, which every frame
toggles the menu from pad 2. `FieldDebugMenu` points `gFieldPad` at pad 2 while
the menu runs, and `gDebugPage` (0x236464) holds the category in its high byte
and the page in its low byte. Each page is one function that reads the pad and
prints through the table at 0x100810 (`include/field_debug.h`).

| pages | what they show or edit |
|---|---|
| 0x101–0x110 | camera, light, performance, program call, map jump, display, party, objects, effects, motion, border, characters, backgrounds, particles, icons, sound objects |
| 0x201–0x212 | sound, memory, display mode, files, disc status, pads, occlusion, errors, textures, camera script, encounter effects, windows, character movement, rain, flare |
| 0x400, 0x500, 0x600, 0x700 | test mode, light test, windows, scenario select |

## FIELD.BIN from 0x191000 to 0x1B0000

What the matched functions of each stretch do. The boundaries are
approximate: no file boundaries of the original are known here.

| addresses | module | seen by |
|---|---|---|
| 0x191000–0x199200 | message window: scripts of text, portraits, choices | `include/field_msg.h` |
| 0x199200–0x19A630 | position and angles of a model's parts | `ObjSetRotation`, `ObjOrbit` and twins; `include/field_obj.h` |
| 0x19A630–0x19C260 | model motion: the frame of a motion, the sounds on its timeline, gestures of several steps | 0x19A790, 0x19BB28, 0x19B7E8 |
| 0x19C260–0x19E880 | field sound manager: banks loaded by group, handles, play and release | `SndAlloc`, `SndPlay`, 0x19CB00; `SndManager` in `include/field_msg.h` |
| 0x19E880–0x1A0900 | text drawing: working memory, glyph widths, Shift-JIS lines, boxes | 0x19E888, 0x19EBC8, 0x19F878; `include/field_text.h` |
| 0x1A0900–0x1AB000 | the field menu: windows, party and skill lists, their pages | 0x1A2810, 0x1A4540, 0x1ABEF0 |
| 0x1AB000–0x1B0000 | further menu pages and their panels | 0x1AD3F0 |

## FIELD.BIN from 0x1B0000 to 0x1C5698

The rest of the menu, the drawing helpers the menu screens share, and the
shop. The stretches follow who calls what; no file boundaries of the original
are known.

| addresses | module | seen by |
|---|---|---|
| 0x1B0000–0x1B6FB0 | menu screens: large update and draw functions, chosen by the screen number `D_002397EC` | 0x1B6A58 (update) and 0x1B6778 (draw), both called from 0x1AAC68; 0x1B0548 |
| 0x1B6FB0–0x1B7F98 | numbers as strings of digits; a tile sheet | 0x1B6FB0, 0x1B7058, 0x1B7E90 |
| 0x1B7F98–0x1B89F8 | a window background as a grid of 40 tiles a row (`D_002378B4`) | 0x1B8098, 0x1B8838 |
| 0x1B8AF0–0x1BB458 | menu windows and item panels: rows with an icon and a count, a character's status icons | 0x1BA118, 0x1BA210, 0x1B9CB8; items are 0x50 bytes at `D_0023A368` |
| 0x1BB458–0x1BD460 | page arrow, menu sprites, a gradient quad, loading and freeing the menu's data | 0x1BB458, 0x1BBBC8, 0x1BC3B0, 0x1BEE50 |
| 0x1BD460–0x1BEE50 | drawing scaled to the screen, numbers, a colour from a hue, elapsed time | 0x1BE4E0, 0x1BE708, 0x1BE838, 0x1BEC90 |
| 0x1BEE50–0x1C0248 | window frames, and windows that slide in and fade | 0x1BF0A0, 0x1BF728; `MenuWindow`, `MovingWindow` in `include/field_draw.h` |
| 0x1C0248–0x1C13A8 | the menu's wheel of choices: its input, its easing round, its drawing | 0x1C0248, 0x1C0690 (matched), 0x1C0A18; `include/field_menu.h` |
| 0x1C13A8–0x1C5698 | the shop: items sorted into five lists, a scrolling list with prices (half price for the list marked 0x80) and the number held, a line of choices | 0x1C2A88, 0x1C4630, 0x1C4A28, 0x1C5308; called from 0x1FA600 |

The screen is scaled through `gScreenScale[gScreenScaleIndex]`: a 2D sprite or
polygon goes to the main program's Ninja functions with its positions and
sizes multiplied by it.

## BATTLE.BIN

What each stretch does, from the calls between the functions (the export
table, and the matched modules that call through it), the debug menu's labels
and the matched code. Boundaries are approximate; no file boundaries of the
original are known. Names are in `config/symbol_addrs.battle.txt`, structs in
`include/battle.h`.

| addresses | module | seen by |
|---|---|---|
| 0x108000–0x108AB8 | crt0, the program's entry, battle start and end | 0x108450, 0x1085E0 |
| 0x108AB8–0x10AC08 | battle set-up, the frame loop, teardown, the configuration text file, state resets | 0x108AF0, 0x109038, 0x108FA8, 0x109A80, 0x10A3D8, 0x10A498 |
| 0x10AC08–0x10E3F0 | helpers shared by actions and effects: offsets and shakes, tagged records, key lists, a flag helper, model joints | 0x10C078, 0x10C0E0, 0x10C130, 0x10D790, 0x10D8F0 |
| 0x10E3F0–0x10E890 | root of the debug menu | 0x10E3F0 |
| 0x10E890–0x10F378 | the export table loaded programs call through | `ExportTableInit` |
| 0x10F378–0x10FA90 | the battle's block pool and packed files | 0x10F410, 0x10F570, `PackEntry` |
| 0x10FA90–0x110590 | sound requests: banks, samples, streams, voice | `SePlay`, `SoundUpdate` |
| 0x110590–0x1158A0 | debug menu pages: sound test, scene, characters, damage, system, effects | `SoundTest`, 0x112348 |
| 0x1159E0–0x1166F0 | per-frame pass over a set of drawn objects (not studied) | 0x1159E0 |
| 0x1166F0–0x117828 | text drawn into textures | `TextRender`, `TextWidth` |
| 0x117828–0x118B08 | tutorial hooks, and positions of a unit's model parts | `UnitPartPosition`, 0x118688 |
| 0x118B08–0x119F30 | polygon drawing shared by the panels | 0x118B08, 0x1191E8 |
| 0x119F30–0x11A2C8 | loading units' models | `PackEntry`, `BattleLoad` |
| 0x11A2C8–0x11F588 | units: state changes, per-unit update, hit resolution, knockback, hit points and damage calculation | 0x11A2C8, 0x11AA18, 0x11BD68, 0x11CE28, 0x11E278, 0x11E488 |
| 0x11F588–0x121B68 | effect slots and sparks, updated once a frame | 0x1203A0, 0x1217A0 |
| 0x121B68–0x123750 | the view set-up for drawing, and world to screen work | 0x121B90, 0x122150 |
| 0x123750–0x124B28 | lights, with their debug page | 0x123770 |
| 0x124B28–0x1259E8 | per-frame work over the units' surroundings (not studied) | 0x124C80, 0x125100 |
| 0x1259E8–0x128FB0 | camera: the director and its shots, with its debug page | `CameraStart`, 0x125A78, `include/battle.h` |
| 0x128FB0–0x12A790 | actor movement against the map's hit areas | 0x129168 (debug page), 0x129A08, 0x12A0C8 |
| 0x12A790–0x12C918 | battle map and texture loading and animation, and movement's collision work | 0x12AFA0, 0x12BA08, 0x12C2D8 |
| 0x12C918–0x1330D0 | field effects: shapes, trails and marks, with their sounds | 0x12CA30, 0x12EB70, 0x131F40 |
| 0x1330D0–0x139318 | the battle's on-screen panels, among them the action gauge, the party's status and the radar | 0x1361E8, 0x136210, 0x134C80, 0x1342B8 |
| 0x139318–0x13D840 | turns and commands: the order of action, the command menus and their input | 0x13A110, 0x13ADF8, 0x13B598 |
| 0x13D840–0x144860 | windows and the message box | `MessageShow`, `MessageUpdate`, `MessageDraw`, 0x13FC50 |
| 0x144860–0x146D88 | reading the disc's archives and loading a battle's data | `ArchiveRead`, `BattleLoad` |
| 0x146D88–0x1474A0 | scripted events | 0x146F30 |
| 0x1474A0–0x147FB0 | camera shots started by name | 0x1474A0, 0x147BB0 |
| 0x147FB0–0x14A140 | the results after a battle | 0x147FB0, 0x148470, 0x148CB8 |
| 0x14A140–0x14CD00 | a further set of screens drawn from packed data (not studied) | 0x14CBC8 |
| 0x14CD00–0x14DEA8 | tutorial: loads its script and interprets it | `TutorialStep` |
| 0x14DEA8–0x150AA8 | pop-up panels and short sequences with voice and music | 0x14DEA8, 0x14F208 |
| 0x150AA8–0x159610 | the programs of the actions, one handler per action number | 0x1567C8, 0x153898 |
| 0x159610–0x15DEA8 | choosing what a unit does next, among it the computer's decisions (likely) | 0x159610, 0x15A8C0 |
| 0x15DEA8–0x15F8C8 | effect programs loaded by number | `EffectLoad`, 0x15E500 |
| 0x15F8C8–0x15FD90 | relocating a loaded program | `ModuleEntry`, 0x15FAC8 |
| 0x15FE60–0x161798 | libgcc's software floating point and 64-bit multiply | `src/lib/` |

## Free memory, and moving code

Each crt0 clears `.bss` up to and including the 16 bytes at its end address.
Above that, up to the next program's load address (0x178000 or 0x250000),
nothing is used: mod code goes there.

Overlay code can move; overlay data cannot yet. `tools/shift_test.py` relinks
an overlay and lists what keeps its old address:

- Moving only code (`--code-from`) works: title and logo programs run with all
  their code above `.bss`, and field with its message window code there
  (`make shift-test`).
- Moving data and `.bss` along with the code does not: splat left many
  addresses as numbers (hundreds of `lui` pairs in field and battle, mostly
  into `.bss`, some indexed, so their halves are far apart) and pointers in
  data as words. Title and logo builds moved that way show a black screen,
  also after patching everything the test can find, so something is not yet
  found. Until the splat configs declare `.bss` and these symbols, do not let
  an original function grow in place: put the new code above `.bss` and hook
  it (`tools/mod_build.py`).
- The main executable has not been moved. Overlays refer to its data by
  absolute address, and its `.bss` is as unsymbolised.

## How overlays call the main executable

Overlays do not `jal` into the main executable. The function at 0x2500C8
copies tables of function (and data) pointers to fixed low addresses, and
overlays load a slot and `jalr` to it (`lw $v0, 0x100AB0; jalr $v0`).

| Table at | Copied from | Bytes |
| --- | --- | --- |
| 0x100000 | 0x3E9A00 | 0x200 |
| 0x100200 | 0x3E9B28 | 0x100 |
| 0x100300 | 0x3E9BD4 | 0x100 |
| 0x100400 | 0x3E9C88 | 0x1000 |
| 0x101400 | 0x3EA348 | 0x100 |
| 0x101500 | 0x3EA434 | 0x100 |
| 0x101600 | 0x3EA530 | 0x100 |
| 0x101700 | 0x3EA6C4 | 0x200 |
| 0x101900 | 0x3EA5F4 | 0x100 |
| 0x102000 | 0x3EA820 | 0x200 |
| 0x102200 | 0x3EA9E0 | 0x100 |
| 0x103300 | 0x3EA920 | 0xB00 |
| 0x103E00 | 0x3EAA60 | 0x200 |
| 0x104000 | 0x3EAA40 | 0x200 |

So the pointer in slot `s` of the table at `t` copied from `f` is the word at
`f + (s - t)` in the main executable.

## Compiler and libraries

- Game code: Sony's **ee-gcc 2.9-ee-991111-01**, `-O2 -G0`, assembled by the
  `ee-as` shipped with ee-gcc 2.96 (see the README). Evidence: scheduling
  and register use match this compiler and not 2.96; float code has no hazard
  `nop`s, unlike current GNU `as`; tail calls are turned into `j`.
- The port layer: the game is a PS2 port of a Dreamcast title, and the main
  executable implements Sega's Ninja API (`nj*`) on the PS2. Many `nj*`
  functions are stubs that print their own name. `nj_ps2.c`, `nj_th_ps2.c`,
  `th_tex.c` and `pvr_ps2.c` name themselves in messages.
- Sony SDK libraries, by their version tags: libdma 2100, libpad 2130,
  libgraph 2100, libmpeg 2100, libipu 2100, libcdvd 2130, libmc 2140,
  libkernl 2140.
- Data archives are CRI AFS files. No CRI ADX/Sofdec library is linked
  (movies are MPEG video played with libmpeg).
- IOP modules: `IOPRP214.IMG`, `SIO2MAN`, `PADMAN`, `MCMAN`, `MCSERV`,
  `LIBSD`, and the game's own sound driver `GS_IOP.IRX` (which still carries
  stabs debugging information). The modules are not part of this
  decompilation.
