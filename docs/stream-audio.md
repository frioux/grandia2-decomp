# Streamed audio

How a voice or music stream gets from a script to the SPU2, and the limits of
the index files that stand in the way of adding more of them.

"Read" means seen in the code. "Likely" means inferred from how it is used.
Nothing here has been confirmed in a running game.

## The files

| File | Read by | What |
| --- | --- | --- |
| `GR2.MLT` | sound init, 0x279E30 | text: VAB bank addresses, ADPCM buffer addresses and sizes, then the file names of the stream index (`STZ.IDX`) and the stream data (`GR2.STZ`) |
| `GR2.IDX` | 0x250320, kept in memory | one 8-byte record per **sound number**, then file names |
| `STZ.IDX` | sound init, 0x279E30 | one u32 per stream |
| `GR2.STZ` | the IOP driver | the streams |

The two file names come from `GR2.MLT`, so neither appears in any program.

### `GR2.IDX`

7001 records (sound numbers 0 to 7000), followed by the names of the bank
files the kind 9 records point at.

| offset | type | meaning |
| --- | --- | --- |
| 0 | u8 | bits 0-6: kind; bit 7: set when the sound is ready (banks set it as they load) |
| 1 | u8 | (copied to the handle) |
| 2 | s8 | kind 4: stream channel, 0 or 1 |
| 3 | u8 | (copied to the handle) |
| 4 | u32 | kind 4: **stream number**; kind 9: offset of the file name in `GR2.IDX` |

Kinds: 0 empty (3563 records on the disc), 4 stream (657), 5 sound effect in
a loaded bank (2359), 9 sound bank file (422).

### `STZ.IDX`

Up to 1024 u32 words, ended by `0xFFFFFFFF`; 604 are used.

| bits | meaning |
| --- | --- |
| 0-19 | sector of the stream inside `GR2.STZ` |
| 20-30 | stream number, 0 to 2047 |
| 31 | flag; kept in the handle record, not sent to the IOP |

The stream's length in sectors is the **next** entry's sector minus its own
(read, 0x27BE70), so entries must be in sector order.

The stream header (channels, sample rate, loop start and so on) is in
`GR2.STZ`; see `tools/voice/AUDIO_FORMATS.md`. The IOP driver's own debugging
symbols call it `VBS_HEAD`.

## The path

1. A script names a sound number. Overlays call the main executable through
   the slots at 0x102200 (`docs/binaries.md`).
2. `sdPlayStream(request)`, 0x27AAD8, slot 0x102220. The request is four
   words: `{handle, sound number, 0, 0}`. Handles are chosen by the caller.
   - `GR2.IDX[sound number]` gives the kind. For kind 4 it gives the channel
     and the stream number.
   - Whatever was playing on that channel is stopped.
   - 0x27BE70 searches `STZ.IDX` for the stream number and returns the entry
     and the length in sectors.
   - It queues IOP command 0x208 `{channel, LBA of GR2.STZ + sector,
     sectors}` and fills in the handle's record (state 1, volume 10000).
3. `sdPlay(request)`, 0x27A1A0, slot 0x102238, on the same handle, sets the
   record's start flag (byte 7). For a stream it does nothing else (read).
4. `sdSetVolume({handle, volume, time})`, 0x27A8C0, slot 0x10221C: volume 0
   to 255 through a table of attenuations, over `time` (0 to 255) steps.
5. `sdGetStatus(handle, status)`, 0x27A6E0, and `sdStop(handle)`, 0x27A6A8.

There is **no looping parameter**: whether a stream loops is in its header.
There is no pan or pitch parameter either.

`sdPlayStream` also loads sound banks: with a kind 9 sound number (or -1) the
request is `{handle, number, disc position, bank slot}`.

Return values of `sdPlayStream` (read): 0 started, -1 unknown kind or stream
number not in `STZ.IDX`, -2 handle busy or channel not 0 or 1, -3 no free
handle, -10 and -11 failed file read or full command queue.

### Callers (read)

| Where | What |
| --- | --- |
| `FIELD.BIN` 0x19D840 | wrapper `(handle, sound)`: `sdPlayStream`, then full volume (255). Used by the field's sound channel code (0x19D910, 0x19DA48) for sounds flagged as streams |
| `FIELD.BIN` 0x19D2B0 | the per-frame update opens streams that were queued |
| `BATTLE.BIN` 0x1102F0, 0x110378 | `(sound)` on the fixed handles 126 and 125, volume 255 |
| `GR2TITLE.BIN`, `ENDING.BIN` | their own copies of the field channel code |

The field message window plays its sounds through that channel code
(`docs/voice-hooks.md`).

## Sound handles (main executable)

64 records of 0x68 bytes at 0x3F6F80, found by `sdFindHandle` (0x27BAB0).
Fields used for streams: 0x00 handle, 0x04 state (s8, 0 free), 0x05 kind,
0x07 start flag, 0x0A channel (s16), 0x24 and 0x28 volume (10000 is full).

## Commands to the IOP

`0x274FD0(command, a, b, c)` queues a 16-byte entry `{u16 sequence, u16
command, s32 a, b, c}`; the queue holds 23. `0x274E10`, called every frame
and from wait loops, sends the queue with `sceSifSetDma`. Commands seen:

| Command | Arguments | From |
| --- | --- | --- |
| 0x200 | | sound init: reset |
| 0x202 | bank slot, address | sound init, from `GR2.MLT` |
| 0x204 | buffer, address, size | sound init, from `GR2.MLT` |
| 0x208 | channel, LBA, sectors | open a stream |
| 0x228 | channel | stop a stream |
| 0x234 | channel, volume | stream volume |

## Limits for adding streams

Adding a few hundred streams needs data only; adding thousands needs code.

| Limit | Value | Where | Free on the disc |
| --- | --- | --- | --- |
| Entries in `STZ.IDX` | 1024 | static 4 KiB buffer at 0x3F5F80, directly followed by the handle records at 0x3F6F80; loop bound 0x400 in 0x27BE70 | 420 |
| Stream numbers | 0 to 2047 | 11 bits; 0x27BE70 compares `number << 20` with the masked entry, so a larger number never matches | 1443 |
| Sector in `GR2.STZ` | 20 bits, 2 GiB | entry layout | about 907,000 sectors (the file uses 140,000) |
| Sound numbers | 7001 records | `GR2.IDX`. A stream request is not range-checked; loading a bank (the kind 9 path of `sdPlayStream`) checks `< 0x1B59` | 3563 empty records |
| Sound number in the field's channel records | s16, so 32767 | `FIELD.BIN` 0x19D298 (read) | |

So without touching code there is room for 420 more streams, each with its
own empty `GR2.IDX` record (kind 4, channel, stream number).

For thousands, the things to change are all in the main executable:

- 0x27BE70 (72 bytes, only called by `sdPlayStream`) is the whole lookup:
  replace it to take a wider number, for example `GR2.IDX` word 4 as a direct
  index into a table of `(sector, length)` pairs. `GR2.IDX` already stores
  the number as a full u32.
- The buffer for that table must be somewhere else than 0x3F5F80, and the
  read at sound init (0x2752E0 reads the whole file, however long) must go
  there. **A longer `STZ.IDX` with unchanged code overwrites the sound
  handles.**
- `GR2.IDX` can grow too (it is read into allocated memory), but the bank
  names after the records then move, and the kind 9 records hold their
  offsets.

The IOP driver gets a plain disc position and length, so it needs no change
(likely). How wide the sound number is in each script opcode has not been
traced.
