# Grandia II (PS2, SLUS_201.94) script and text formats

What `script_extract.py` relies on. All integers are little-endian unless noted.

    script_extract.py <disc_dir> <out_dir>
    script_extract.py stats <out_dir>

## Load addresses

| File | Base |
|---|---|
| `SLUS_201.94` | PT_LOAD: file offset 0x1000 at 0x250000 |
| `BIN/FIELD.BIN` | 0x178000 |
| `BIN/BATTLE.BIN` | 0x108000 |

## Containers

- **AFS**: `AFS\0`, u32 count, then `count` (u32 offset, u32 size) pairs.
- **L62C**: `L62C`, u32 compressed size, u32 decompressed size, u32 output size
  (big-endian), stream. The stream is a flag byte followed by 8 items, flags
  used LSB first. Flag 0: literal byte. Flag 1: match byte `b`,
  distance `(b >> 2) + 1`, length `(b & 3) + 2`. Decompressor at SLUS 0x251d88.
  An AFS entry may hold several blocks, each starting on a 2048-byte boundary.

## Map archives (`MAP/<hex>.AFS`)

255 maps of 9 entries. `MGRP_SEB.AFS` is a sound bank group, not a map.
Entry 0 (L62C) is the map data; no text was found in any other entry or outside
the script section.

Entry 0 starts with u32 header words `w[]`:

| Words | Meaning |
|---|---|
| `w[18]`, `w[19]` | NPC table count, offset. 120-byte records: u16 object id @0, u16 model id @4 (map-local), u16 talk event id @6 |
| `w[30]`, `w[31]` | script section size, offset |

## Script section

    u32 base                     size of the event table; code starts here
    (u16 event id, u16 index)*   event code at base + index * 8
    ffff ffff

Branch targets are relative to `base`.

### Event VM (dispatcher FIELD 0x197378, jump table 0x23fd20)

| Opcode | Length | Meaning |
|---|---|---|
| 00-02 | 1 | end |
| 03 | 4 | `03 kt lo hi`: k = 0 return, 1 branch, 2 jump, 3 call; target = `t<<16 \| lo hi` |
| 08 / 09 / 0a | 4 / 5 / 7 | test a u16 variable against u8 / u16 / u32 (FIELD 0x1921d8) |
| 0b | 3 | condition (FIELD 0x192430) |
| 14 | 6 | sound / voice command, below |
| 17 | var | message (handler FIELD 0x198d24, text runner 0x198ef8) |
| 1d | 3 or 4 | wait, below |

The other opcodes are only needed for their lengths: see `vm_step`.
Related routines: event lookup 0x197318, script loader 0x191048, branch helper
0x196d00.

## Messages

    17 00                         close window
    17 c [gg gg] text... 17 00    open a window of type c

`c` in {20, 40, 80} is followed by two geometry bytes.

| c | Window |
|---|---|
| 01 (and other small values) | dialogue box |
| 20 | positioned dialogue box |
| 40 | choice menu: each line is an option; the script then tests variable 0x4120 for the 1-based choice |
| 80 | area title banner |

A message ends at `17 00` or a byte 00-02.

### Text encoding

Printable ASCII. A byte followed by a byte >= F0 is a two-byte glyph
`b0 | b1 << 8` from a second font (the 24x24 1bpp font, 72 bytes per glyph, is
entry 8 of `WINDOW/XLS_DATA.AFS`). Messages made mostly of glyphs are leftover
Japanese. Single glyphs inside English lines are symbols (button icons and the
like); they are dropped from `text` and kept in `raw` as `{glyph:xxxx}`.

Control codes (interpreter: reader FIELD 0x194500, switch 0x194558, jump table
0x23fc40). Lengths include the code byte.

| Code | Length | Meaning |
|---|---|---|
| 03 | 4 | conditional skip (menu lines) |
| 05 | 3 | flag |
| 13 | 2 if arg 3, else 6 | arg 3 prints a number |
| 14 | 6 | sound / voice command |
| 17 c | 2 or 4 | start another box inside the message |
| 18 s f | 3 | portrait: s = 0 first slot, nonzero second slot; f = face id, FF clears |
| 1a | 1 | page break, waits for a button |
| 1b | 1 | page break that continues by itself |
| 1c n, 1e n | 2 | presentation (1e is colour) |
| 1d FF t | 3 | delay |
| 1d ch lo hi | 4 | wait until the stream on channel ch reaches time lo hi |
| 1f | 1 | line break |

Others (04, 08-0b, 0d, 15, 16) only matter for their lengths: see
`text_code_len`. No code that inserts names or item text was seen.

## Speakers

- **Face id** comes from `18 s f`. The speaker of a box is the face most
  recently set in a slot not since cleared, taken when the box's text starts.
  Portrait state starts empty in each message.
- **Name plate** = entry `face id` of the name table of the current map
  (FIELD 0x193500, called from 0x192860). The table is an ordinary message in
  event 0x1100, one name per line; event 0x1101 is an alternate used when flag
  0x8f9 is set.
- **Portraits**: `WINDOW/F_FACE_G.AFS` holds 21 PVMH packs of 128x128
  VQ twiddled ARGB4444 PVR textures, named `F<character><expression>`. Face id
  indexes the pack of the current chapter. Ids of 48 and up have names only.
- **NPCs** without portraits: the event that reaches the message is looked up
  in the NPC table, giving object id and model id.

## Voice

    14 ch sub idlo idhi arg

`ch` 0 is music, `ch` 1 voice, 2-9 sound effects. `sub` 0 load and play, 1 load,
2 play, 3 stop. VM handler FIELD 0x197ffc (in-text 0x194a0c).

A voiced scene loads and plays a sound id on channel 1 and its text waits on
that stream with `1d 01 t`, t in 1/60 s. The wait in force when a page begins
and the last wait inside it give `voice.start` and `voice.end`.

- `GR2.IDX`: 8-byte records indexed by sound id: byte 0 = 0x84 streamed,
  byte 1 category (0x0f voice, 0x0e music), u16 @4 = stream number.
- `STZ.IDX`: (u16 first, u16 second) records: sector =
  `first | (second & 0xf) << 16`, stream number = `(second >> 4) & 0x7ff`,
  top bit = stereo/music.

`voice_stream` in the manifest is that stream number.

## Battle text

| Source | Contents | Record kind |
|---|---|---|
| `BTL/SYS.AFS:15` | tutorial messages in a u16 command stream; `1f 00` line break, `1a 00`/`1b 00` page break | `tutorial` |
| `BIN/BATTLE.BIN` | space-padded retreat and taunt lines | `battle_line` |
| `BTL/SYS.AFS:7` | 108-byte move records, name (18 bytes) at 0x6e + 108·(id-1) | `move_call`, `magic_call` |
| `WINDOW/XLS_DATA.AFS:3` | 24 bytes per party id; low bytes of the u16s at 4-byte steps are its special move ids | owner of `move_call` |
| `BTL/BOSS.AFS`, `BTL/ENEMY.AFS` | 18-byte names; first is the enemy, the rest its moves | `enemy_move` |

Party ids are those listed in `BIN/FIELD.INI`.

## Skipped

Area banners, face name tables, leftover Japanese messages, menu / system /
save text, item and skill descriptions, staff credits.

## Uncertain

- Portrait packs are matched to name tables by consistency (equal names must
  mean equal character codes), not by reading the game's loader.
- The script walk carries voice state along the first path that reaches each
  message; branches that play different streams get only one of them.
- About half of the voice-category sound ids in `GR2.IDX` are never played by a
  map script. They may be battle voices or otherwise triggered from code; no
  text is linked to them.
- The meaning of glyph codes, of `1c`, and of the NPC model id is not
  established.
- Whether a magic or enemy move name is actually shouted was not checked.
