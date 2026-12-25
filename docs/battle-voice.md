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
| 1 to 63 (and 0 after wrapping) | `func_0010FE10`, round robin |
| 0x40 to 0x5F | `func_0010FF88` and `func_00110100`, round robin |
| 0x7D | streamed line or cue (`func_00110378`) |
| 0x7E | streamed sound that restarts when it ends (`func_001102F0`), so music or ambience (likely) |
| 0x7F | the sound test's sample |

## The sound routines

| Function | What it does |
| --- | --- |
| `func_0010FE10(sound, position)` | Plays a bank sound; `position` (3 floats) may be 0. A sound already started this frame is not started again, and at most 16 start per frame. |
| `func_0010FF88(sound, position)` | The same on handles 0x40 to 0x5F. |
| `func_00110100(sound, a, b, c)` | The same, filling the three further words of the `sdPlay` request. |
| `func_00110458(handle, volume, time)` | `sdSetVolume`. |
| `func_00110488()` | Once a frame: empties the started-this-frame list (count at 0x16CB44, numbers at 0x16CB48) and restarts the sound on 0x7E if it has ended. |
| `func_001102F0(sound)` | Streams `sound` on 0x7E and remembers it at 0x16CB30. |
| `func_00110378(sound)` | Streams `sound` on 0x7D and remembers it at 0x16CB34. |
| `func_00110400()` | Plays the number at 0x16CB34, if any, on 0x7D with `sdPlay`, then clears it. |
| `func_00110590()` | A debug sound test: picks a sample number or a stream number with the pad and plays it (it prints both). |

## Sample banks

A bank load request is `{ 0, bank number, data, 0 }` (`SdBankRequest` in
`include/battle.h`) passed to `sdLoadBank`; `data` is a SEB bank, whose own
header starts with the same number.

| Loaded by | Bank number | Data |
| --- | --- | --- |
| `func_0010FA90`, once per party member | `D_001664F8[c - 1]` | the file `D_001657D0[c - 1]`, read into the buffer at `*0x161878` |
| `func_0010FA90`, last | `*0x161AD8` | the file named by the entry at 0x161AE0 |
| `func_0010FCD0(pack)` | 700 | entry 10 of a loaded pack |
| `func_0010FD80()` | 0x1D | `*0x1657F0`, when set (it stops all 128 handles first) |
| `func_00110228(word, data)` | the argument | on demand; see below |

**Per character** (seen): `func_0010FA90` walks four party records of 0xE0
bytes at 0x163708. The first word of a record is the character number `c`
(1-based, 0 for an empty place), and that number picks both the bank file and
the bank word from the two tables above. So a character's battle samples are in
a bank of their own, chosen by these tables. One special case: when the word at
0x1656DC is set and `c` is 3, entry 7 of both tables is used instead of entry 2.

The table `D_001664F8` holds 400, 430, 460, 490, 520, 550, 580 and then 484:
the bank numbers of `DATA/C01.AFS` to `C07.AFS` and of `C03B`
(`tools/voice/AUDIO_FORMATS.md`), which confirms what the second word is.

`func_00110228(bank number, data)` loads a bank in the middle of a battle, over several calls: the
first stops handles 0x40 to 0x5F, the second calls `sdLoadBank`, later ones
return 1 once the load has finished. The word at 0x16CB40 holds the state.

## Exports: how loaded programs reach these routines

`func_0010E890` writes a table of function and data pointers at 0x108050 to
0x1083AC, for the programs `BATTLE.BIN` loads from its archives. The entries
that matter for sound:

| Slot | Entry |
| --- | --- |
| 0x10810C | `func_0010F9C0(pack, i)`: entry `i` of a loaded pack |
| 0x108140 | `func_0010FF88` |
| 0x108230 | `func_00110228` |
| 0x10823C | `func_00110100` |
| 0x108144, 0x108228, 0x10822C, 0x108240, 0x108244 | `func_001102F0`, `func_00110458`, `func_0010FE10`, `func_00110378`, `func_00110400` |
| 0x108248, 0x10824C | `func_00144CC0`, `func_00144AA8`: read an archive entry |
| 0x108304 | the party records |
| 0x108384 | `D_00161874`, the buffer the last `func_00144CC0` read into |

## Move and spell programs

### Archives

`func_00144EC0` opens the battle archives in a fixed order, and the number each
gets is how `func_00144AA8(archive, entry, buffer)` (waits) and
`func_00144CC0(archive, entry, buffer)` (call until it returns non-zero) name
it: 1 `BIN.AFS`, 2 `SYS.AFS`, 3 `MAGIC.AFS`, 4 `PARTY.AFS`, 5 `ENEMY.AFS`,
6 `BOSS.AFS`, 7 `FIELDDAT.AFS`, 8 `FIELDTEX.AFS`, 9 `MODEL.AFS`.

`BTL/BIN.AFS` holds 166 entries (some empty) that are relocatable MIPS ELF
modules (with `.iopmod`-style headers, no symbols). They are the programs.
`func_0015FD18(data)` (into `func_0015FAC8`) relocates one and returns its
entry point. They reach the game through the tables above and the main
executable's, so no call to them shows in the seven code files.

| `BIN.AFS` entries | Loaded by | For |
| --- | --- | --- |
| 0 to 6, `c - 1` | `func_00144EC0`, at the start of a battle | party character `c`; the entry is called with the party record |
| from 7 | `func_00144EC0` | the enemies, by a formula on the enemy's number |
| 66 + `n` for `n` up to 60, else 6 + `n` | `func_0015DFC8(n, ...)` | effect `n` (spells and the like) |

### A special move

The character's program does, for move `m` (0-based) of character `c`:

1. `func_00144CC0(4, (c - 1) * 16 + 10 + m, 0)`: reads that entry of
   `PARTY.AFS`, the move's pack, and waits.
2. `func_00110228(bank, func_0010F9C0(D_00161874, 0))`: entry 0 of the pack is
   the move's sample bank.
3. At fixed points of its animation, `func_0010FF88(sound, 0)` (handles 0x40
   to 0x5F) with constant sound numbers; some programs use `func_00110100`.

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
(`func_00144CC0(4, n, 0)`); it loads data rather than starting a sound.

`func_0014E698(object, command)` chooses the routine an object runs (stored at
object+0xE8) from a command number. Among them, command 0x83 is
`func_0014F208` and command 0x88 is `func_001504E0` above, so those two are
started by whatever issues the commands, not called directly.

The many direct calls of `func_0010FE10` mostly pass small constant numbers,
which are menu and battle effects rather than voices (likely).

## Hooks

- To replace a line: `sdPlayStream`'s request carries the sound number, so a
  hook there (or at `func_00110378`) sees every streamed line with its number.
- To replace move calls: the banks are in `PARTY.AFS` (entry
  `(c - 1) * 16 + 10 + m`, sub-entry 0). Either edit those banks, or hook
  `sdPlay`: the sound numbers above identify character and move, and they come
  on handles 0x40 to 0x5F.
