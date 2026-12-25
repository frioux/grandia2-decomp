# Voices and sounds in battle (`BATTLE.BIN`)

Where the battle code loads and starts sounds, for adding or replacing voice.
Everything here is read from the code; nothing has been confirmed in a running
game yet. "Likely" marks an inference. The driver routines (`sdPlay`,
`sdPlayStream`, `sdLoadBank`, ...) are in [voice-hooks.md](voice-hooks.md).

## Two ways a sound starts

| Way | Driver call | Used for |
| --- | --- | --- |
| Sample from a loaded bank, by sound number | `sdPlay` / `sdPlayAt` | effects, menu sounds; likely the short shouts in skill effects (see "Exports") |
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

A bank load request is `{ 0, word, data, 0 }` (`SdBankRequest` in
`include/battle.h`) passed to `sdLoadBank`.

| Loaded by | Second word | Data |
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

What `sdLoadBank` does with the second word is not established (it writes to
the same field of the request).

`func_00110228` loads a bank in the middle of a battle, over several calls: the
first stops handles 0x40 to 0x5F, the second calls `sdLoadBank`, later ones
return 1 once the load has finished. The word at 0x16CB40 holds the state.

## Exports: how skill effects reach these routines

`func_0010E890` writes a table of function and data pointers at 0x108050 to
0x1083AC. `func_0010FF88`, `func_001102F0`, `func_00110458`, `func_0010FE10`,
`func_00110228`, `func_00110100`, `func_00110378` and `func_00110400` are in
it (slots 0x108140, 0x108144, 0x108228, 0x10822C, 0x108230, 0x10823C,
0x108240, 0x108244), as are the party records (0x108304).

`func_0010FF88`, `func_00110100` and `func_00110228` have no caller inside
`BATTLE.BIN`, and none of the seven code files reads the table. So the reader
is likely code loaded from the data archives, such as the programs for
individual skills and spells. If so, that is where special-move calls are made:
a bank loaded with `func_00110228`, then samples started on handles 0x40 to
0x5F. Finding those programs is the next step.

## Calls with character lines (inside `BATTLE.BIN`)

| Where | Sound number comes from |
| --- | --- |
| `func_00156010` | a table of 16-bit pairs, 0xA0 bytes per record (`*0x161B14`, loaded from the pack); the record is picked by the actor, the pair by the move, and one of the two at random. Streamed on 0x7D. Likely the line spoken with a move. |
| `func_0014FE08` | `D_0016B998[c - 1][v]`, three words per character; `v` is at 0x165678 (set to 0, 1 or 2 by `func_0011BD68` depending on how the fight went). Streamed on 0x7D. Likely the victory lines. |
| `func_001504E0` | `D_0016B978[i]`, one after another, each waiting for 0x7D to finish. |
| `func_00146F30` | constants 0x294, 0x295 and 0x69A to 0x6A0, depending on the battle's settings. Streamed on 0x7E, so likely music. |
| `func_0014F208` | constants 0x296 and 0x297, on 0x7E. |

`func_00156010` also calls `func_00144CC0(4, n, 0)` with `n` made from an actor
number for some move kinds; that routine reads a file from the disc in pieces,
so it loads data rather than starting a sound.

`func_0014E698(object, command)` chooses the routine an object runs (stored at
object+0xE8) from a command number. Among them, command 0x83 is
`func_0014F208` and command 0x88 is `func_001504E0` above, so those two are
started by whatever issues the commands, not called directly.

The many direct calls of `func_0010FE10` mostly pass small constant numbers,
which are menu and battle effects rather than voices (likely).

## Hooks

- To replace a line: `sdPlayStream`'s request carries the sound number, so a
  hook there (or at `func_00110378`) sees every streamed line with its number.
- To replace shouts: hook `sdLoadBank` to know which character's bank is being
  loaded, or edit that bank; `sdPlay` then sees sound numbers.
