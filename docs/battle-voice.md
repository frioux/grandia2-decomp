# Voices and sounds in battle (`BATTLE.BIN`)

Where the battle code loads and starts sounds, for adding or replacing voice.
Everything here is read from the code and the archives' structure; nothing has
been confirmed in a running game yet. "Likely" marks an inference. The driver routines (`sdPlay`,
`sdPlayStream`, `sdLoadBank`, ...) are in [voice-hooks.md](voice-hooks.md).

## Two ways a sound starts

| Way | Driver call | Used for |
| --- | --- | --- |
| Sample from a loaded bank, by sound number | `sdPlay` / `sdPlayAt` | effects, menu sounds, special-move and spell sounds including the move calls (see "Move and spell programs") |
| Streamed sound, by sound number | `sdPlayStream` | full spoken lines around battles (likely) and longer cues |

Voice handles are fixed by use:

| Handles | Used by |
| --- | --- |
| 1 to 63 (and 0 after wrapping) | `SePlay`, round robin |
| 0x40 to 0x5F | `SePlayHeld` and `SePlayEx`, round robin |
| 0x7D | streamed line or cue (`VoicePlayStream`) |
| 0x7E | streamed sound that restarts when it ends (`MusicPlayStream`), so music or ambience (likely) |
| 0x7F | the sound test's sample |

## The sound routines

| Function | What it does |
| --- | --- |
| `SePlay(sound, position)` | Plays a bank sound; `position` (3 floats) may be 0. A sound already started this frame is not started again, and at most 16 start per frame. |
| `SePlayHeld(sound, position)` | The same on handles 0x40 to 0x5F. |
| `SePlayEx(sound, a, b, c)` | The same, filling the three further words of the `sdPlay` request. |
| `SoundSetVolume(handle, volume, time)` | `sdSetVolume`. |
| `SoundUpdate()` | Once a frame: empties the started-this-frame list (count at 0x16CB44, numbers at 0x16CB48) and restarts the sound on 0x7E if it has ended. |
| `MusicPlayStream(sound)` | Streams `sound` on 0x7E and remembers it at 0x16CB30. |
| `VoicePlayStream(sound)` | Streams `sound` on 0x7D and remembers it at 0x16CB34. |
| `VoicePlayStored()` | Plays the number at 0x16CB34, if any, on 0x7D with `sdPlay`, then clears it. |
| `SoundTest()` | A debug sound test: picks a sample number or a stream number with the pad and plays it (it prints both). |

## Sample banks

A bank load request is `{ 0, bank number, data, 0 }` (`SdBankRequest` in
`include/battle.h`) passed to `sdLoadBank`; `data` is a SEB bank, whose own
header starts with the same number.

| Loaded by | Bank number | Data |
| --- | --- | --- |
| `SoundLoadBanks`, once per party member | `D_001664F8[c - 1]` | the file `D_001657D0[c - 1]`, read into the buffer at `*0x161878` |
| `SoundLoadBanks`, last | `*0x161AD8` | the file named by the entry at 0x161AE0 |
| `func_0010FCD0(pack)` | 700 | entry 10 of a loaded pack |
| `func_0010FD80()` | 0x1D | `*0x1657F0`, when set (it stops all 128 handles first) |
| `BankLoadAsync(word, data)` | the argument | on demand; see below |

**Per character** (seen): `SoundLoadBanks` walks four party records of 0xE0
bytes at 0x163708. The first word of a record is the character number `c`
(1-based, 0 for an empty place), and that number picks both the bank file and
the bank word from the two tables above. So a character's battle samples are in
a bank of their own, chosen by these tables. One special case: when the word at
0x1656DC is set and `c` is 3, entry 7 of both tables is used instead of entry 2.

The table `D_001664F8` holds 400, 430, 460, 490, 520, 550, 580 and then 484:
the bank numbers of `DATA/C01.AFS` to `C07.AFS` and of `C03B`
(`tools/voice/AUDIO_FORMATS.md`), which confirms what the second word is.

`BankLoadAsync(bank number, data)` loads a bank in the middle of a battle, over several calls: the
first stops handles 0x40 to 0x5F, the second calls `sdLoadBank`, later ones
return 1 once the load has finished. The word at 0x16CB40 holds the state.

## Exports: how loaded programs reach these routines

`ExportTableInit` writes a table of function and data pointers at 0x108050 to
0x1083AC, for the programs `BATTLE.BIN` loads from its archives. The entries
that matter for sound:

| Slot | Entry |
| --- | --- |
| 0x10810C | `PackEntry(pack, i)`: entry `i` of a loaded pack |
| 0x108140 | `SePlayHeld` |
| 0x108230 | `BankLoadAsync` |
| 0x10823C | `SePlayEx` |
| 0x108144, 0x108228, 0x10822C, 0x108240, 0x108244 | `MusicPlayStream`, `SoundSetVolume`, `SePlay`, `VoicePlayStream`, `VoicePlayStored` |
| 0x108248, 0x10824C | `ArchiveReadAsync`, `ArchiveRead`: read an archive entry |
| 0x108304 | the party records |
| 0x108384 | `D_00161874`, the buffer the last `ArchiveReadAsync` read into |

## Move and spell programs

### Archives

`BattleLoad` opens the battle archives in a fixed order, and the number each
gets is how `ArchiveRead(archive, entry, buffer)` (waits) and
`ArchiveReadAsync(archive, entry, buffer)` (call until it returns non-zero) name
it: 1 `BIN.AFS`, 2 `SYS.AFS`, 3 `MAGIC.AFS`, 4 `PARTY.AFS`, 5 `ENEMY.AFS`,
6 `BOSS.AFS`, 7 `FIELDDAT.AFS`, 8 `FIELDTEX.AFS`, 9 `MODEL.AFS`.

`BTL/BIN.AFS` holds 166 entries (some empty) that are relocatable MIPS ELF
modules ([battle-modules.md](battle-modules.md); with `.iopmod`-style headers, no symbols). They are the programs.
`ModuleEntry(data)` (into `func_0015FAC8`) relocates one and returns its
entry point. They reach the game through the tables above and the main
executable's, so no call to them shows in the seven code files.

| `BIN.AFS` entries | Loaded by | For |
| --- | --- | --- |
| 0 to 6, `c - 1` | `BattleLoad`, at the start of a battle | party character `c`; the entry is called with the party record |
| from 7 | `BattleLoad` | the enemies, by a formula on the enemy's number |
| 66 + `n` for `n` up to 60, else 6 + `n` | `EffectLoad(n, ...)` | effect `n` (spells and the like) |

### A special move

The character's program does, for move `m` (0-based) of character `c`:

1. `ArchiveReadAsync(4, (c - 1) * 16 + 10 + m, 0)`: reads that entry of
   `PARTY.AFS`, the move's pack, and waits.
2. `BankLoadAsync(bank, PackEntry(D_00161874, 0))`: entry 0 of the pack is
   the move's sample bank.
3. At fixed points of its animation, `SePlayHeld(sound, 0)` (handles 0x40
   to 0x5F) with constant sound numbers; some programs use `SePlayEx`.

The bank numbers are constants in the seven programs, and give the grouping
directly (it was inferred from counts before):

| Program | Character bank | Move banks | Call sounds seen in the code |
| --- | --- | --- | --- |
| 0 | `c01` | 840-843 | 501-507 |
| 1 | `c02` | 844-847 | 531-536 |
| 2 | `c03` | 848-853 (also 603) | 562, 563 |
| 3 | `c04` | 854-857 | 870-875, 881 |
| 4 | `c05` | 858-861 | 890-895 |
| 5 | `c06` | 862-865 | 913, 916-918 |
| 6 | `c07` | 866-869 | 930-934 |

So in `tools/voice`'s clip names, move `m`'s bank `b` holds the clips
`battle-b0bbb/SSSSS`. The last column lists the sound numbers in each
character's low range that the program passes as constants: that these are the
spoken move names is likely (the classifier calls most of them voice; the other
numbers in the same banks are mostly effects). A bank can hold further numbers
of that range that no constant call uses (for example 508, 561, 565).

The effect programs for spells do the same with `MAGIC.AFS`: effect `n` from 1
to 40 loads bank 2000 + `n` (a few reuse another effect's bank or add a second
one) and plays sounds from 1400 up.

Which move number is which move on screen is not established here
(`BTL/BTL_CFG.TXT` gives the order of each character's moves).

## Calls with character lines (inside `BATTLE.BIN`)

| Where | Sound number comes from |
| --- | --- |
| `func_00156010` | a table of 16-bit pairs, 0xA0 bytes per record (`*0x161B14`, loaded from the pack); the record is picked by the actor, the pair by the move, and one of the two at random. Streamed on 0x7D. Likely the line spoken with a move. |
| `func_0014FE08` | `D_0016B998[c - 1][v]`, three words per character; `v` is at 0x165678 (set to 0, 1 or 2 by `func_0011BD68` depending on how the fight went). Streamed on 0x7D. Likely the victory lines. |
| `func_001504E0` | `D_0016B978[i]`, one after another, each waiting for 0x7D to finish. |
| `func_00146F30` | constants 0x294, 0x295 and 0x69A to 0x6A0, depending on the battle's settings. Streamed on 0x7E, so likely music. |
| `func_0014F208` | constants 0x296 and 0x297, on 0x7E. |

`func_00156010` also reads a `PARTY.AFS` entry for some move kinds
(`ArchiveReadAsync(4, n, 0)`); it loads data rather than starting a sound.

`func_0014E698(object, command)` chooses the routine an object runs (stored at
object+0xE8) from a command number. Among them, command 0x83 is
`func_0014F208` and command 0x88 is `func_001504E0` above, so those two are
started by whatever issues the commands, not called directly.

The many direct calls of `SePlay` mostly pass small constant numbers,
which are menu and battle effects rather than voices (likely).

## Text on screen

Read from the code and the structure of the data files; not yet confirmed in a
running game. "Likely" marks an inference.

### The name and message box

Every short message of a battle goes through one box:

| Function | What it does |
| --- | --- |
| `MessageShow(text, length, frames)` (0x142D68) | shows `length` bytes of `text`; `frames` 0 means until closed. Replaces what is showing. |
| `MessageClose()` (0x142E80) | starts closing it |
| `MessageUpdate()` (0x142EA0) | once a frame: counts `frames` down, opens (8 frames after 4 of delay), closes, frees |
| `MessageDraw()` (0x143188) | draws it |

`gMessage` (0x170400) points to the box's record while one exists: state at
+0 (0x00-0x01 waiting, 0x10-0x12 opening and open, 0x20-0x21 closing), length
at +8, frames left at +0x10, a copy of the text from +0x28. It is 0 once the
box is gone, so **shown** is a call of `MessageShow` and **gone** is `gMessage`
becoming 0 (or another `MessageShow`).

`BATTLE.BIN` calls `MessageShow` directly; the loaded modules call it through
the export slot **0x1081F4** (`MessageClose`: 0x1081F8). A hook has to cover
both: the `jal` sites and the value `ExportTableInit` puts in the slot.

Text is one byte a character; a pair whose second byte is 0xF0 or more is one
two-byte character.

### Who calls it, and how to identify the text

| Caller | `text` points to | Length, frames | Identifies as |
| --- | --- | --- | --- |
| `func_00155660` (party special move or spell, command 0xA0), `func_001564E8` (export; the module's own moves), character modules | `gPartyMoves + move * 0x6C + 2` | 18, 180 | `move = (text - gPartyMoves - 2) / 0x6C`; `move` is also at object+0x78 |
| `func_00158A78` (export and `0x158D30`; enemy moves) | `*(object + 0x120) + 0xDC + *(object + 0x74) * 0x3C`, in the enemy's own data | 18, 180 | the enemy (object) and its move index at object+0x74. A record with a non-zero byte at +0x1F shows no box. |
| `func_00153228`, `func_00154CE8` (commands 0x87, 0xA3) | `gItems + index * 0x50`; `index` at object+0x78 | 18, 180 | likely item use |
| effect modules (`BIN.AFS` 139-164) | a pointer their caller passes | 18, 180 | by the pointer |
| `func_001504E0` (retreat, command 0x88) | `0x16B9F0 + (c - 1) * 40`, `c` = character number 1-7 | 40, 180 | **the retreat lines**: one per character, fixed width 40, in `BATTLE.BIN` |
| `func_00146F30` | 0x16AB08 or 0x16AB1C | 20, 180 | notices at the start of a battle (likely) |
| `func_00148470` | 0x16ABA0, 0x16ABC8, 0x16ABF0 | 40, 0 | messages of the battle's end (likely); closed by `MessageClose` |

`gPartyMoves` (0x161AF0) is entry 7 of `BTL/SYS.AFS`: 128 records of 0x6C
bytes, +1 the character number, +2 the name (18 bytes, padded on the left).
The same record gives cost (+0x14), charge and recovery on the time gauge
(+0x1E, +0x20, +0x22) and the effect number (+0x24). `gItems` (0x161AF8) is
entry 6. Both are loaded once by `BattleLoad`.

The retreat: `func_001504E0` shows the line of the character who calls it
(for 180 frames), and next streams the sound whose number is in the table at
0x16B978, one word a character (`VoicePlayStream`); it waits for the stream to
end, plays the stored sound (`VoicePlayStored`) and closes the box later in
the run. So the retreat lines may already have recorded voice; check by ear
before adding any.

A special move is announced when its charge on the time gauge is complete:
`func_00155660` shows the name, then runs `func_00156010` (the spoken line,
below) and loads the effect.

### Tutorial pages

`TutorialLoad` (0x14CD00) runs when `gSpecialBattle` (0x165674) is above 100:
it reads entry 15 of `BTL/SYS.AFS` (a pack) and keeps sub-entry
`gSpecialBattle - 101`, the script. Sub-entries 0 to 4 are the five scripts;
5 and 6 are textures of the box. `gTutorial` (0x170900) points to the state
(0xE8 bytes; 0 when there is no tutorial).

| Function | What it does |
| --- | --- |
| `TutorialStart` (0x14D3B8) | sets the box up (called from `func_00146F30`) |
| `TutorialStep` (0x14D5B0) | runs the script until it has to wait |
| `TutorialUpdate` (0x14DBD8) | once a frame: opens and closes the window, calls `TutorialStep` |
| `TutorialCondition(n)` (0x14D4B0) | what the script waits for (menu states of the battle) |

State: +0x0 pages begun, +0xC pixel position on the line, +0x10 line, +0x14
**the read pointer into the script**, +0x18 the script, +0x30 waiting for a
button (0 no, 1 or 2 yes), +0x34 frames to wait.

The script is a stream of characters and commands. A byte below 0x20 is a
command; it and its arguments are 16-bit, little-endian. Anything else is a
character (two bytes if the second is 0xF0 or more). The five scripts parse to
their ends with these sizes (argument bytes after the command word):

| Command | Arguments | Meaning |
| --- | --- | --- |
| 0x00 0x00 | 0 | end of the script: fade out |
| 0x02 | 0 | clear the box: a new page |
| 0x16, sub 0 | 2 | set +0x1C |
| 0x16, sub 1 | 2 | wait until `TutorialCondition(arg)` |
| 0x16, sub 2 | 2 | window mode (+8) |
| 0x16, sub 3 | 10 | move or resize the window |
| 0x16, sub 4 | 6 | pointer or highlight |
| 0x16, sub 5 | 2 | set 0x165B30 |
| 0x16, sub 6 | 2 | pause for `arg - 1` frames |
| 0x17 | 4 | box position (x, y) |
| 0x1A | 0 | wait for the button, then clear the box |
| 0x1B | 0 | wait for the button, keep the text |
| 0x1F | 0 | new line |

So the sub-command word follows the 0x16 word, and its arguments follow that.
Between 7 and 37 button waits per script.

**Identifying a page:** (script = `gSpecialBattle - 101`, offset of the page's
first character from +0x18). **Hook:** `TutorialStep`; after it returns, a page
is complete when +0x30 has become non-zero or it stopped at a `0x16` pause or
condition, and it is gone when a `0x02` or `0x1A` resets the line (+0xC and
+0x10 back to 0 with +0x14 moved on) or `gTutorial` becomes 0. The first
character of each page reaches `func_00117270(character, line, x)` with line and
x both 0, which also marks the start.

## Hooks

- To replace a line: `sdPlayStream`'s request carries the sound number, so a
  hook there (or at `VoicePlayStream`) sees every streamed line with its number.
- To replace move calls: the banks are in `PARTY.AFS` (entry
  `(c - 1) * 16 + 10 + m`, sub-entry 0). Either edit those banks, or hook
  `sdPlay`: the sound numbers above identify character and move, and they come
  on handles 0x40 to 0x5F.
