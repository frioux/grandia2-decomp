# Grandia II (PS2 USA, SLUS-20194): audio containers

Structure only. All integers are little-endian. "Sector" means 2048 bytes.

## Codec

Every sound is Sony PS-ADPCM: 16-byte frames of `filter<<4|shift`, `flags`, then
14 bytes = 28 samples, low nibble first. Flag bit 0 ends a sample; a flag byte
of 7 is a terminator frame that is not played. Decoder: `audio_adpcm.py`.

## Streams: `STZ.IDX` + `GR2.STZ`

`STZ.IDX` is 1024 u32 words; the list ends at the first `0xFFFFFFFF`.

| bits  | meaning |
|-------|---------|
| 0-19  | sector of the stream header inside `GR2.STZ` |
| 20-30 | stream number (ascending, with gaps) |
| 31    | flag; on mono streams it is set where the header has no tick count |

Each stream is one header sector followed by ADPCM, padded to a sector:

| offset | type | meaning |
|--------|------|---------|
| 0x00 | u32 | channels (1 or 2) |
| 0x04 | u32 | sample rate (22050; one stream is 44100) |
| 0x08 | u32 | loop position within its block, bytes (2048 = block start) |
| 0x0C | u32 | the same in samples |
| 0x10 | u32 | loop start, byte offset from the header (2048 = not looping) |
| 0x14 | u32 | loop start in samples |
| 0x18 | u32 | ADPCM byte count |
| 0x1C | u32 | samples per channel |
| 0x20 | u32 | length in 60 Hz ticks, or 0 |

Stereo data interleaves left/right in 2048-byte blocks. Stereo streams are
music; mono streams are voice acting (including laughs and humming), apart from
two short jingles.

## Sound banks: SEB

Found as `DATA/SYS.SEB`, `DATA/C03B.SEB`, as entry 0 of `DATA/C0n.AFS`, as
entries of `MAP/*.AFS`, and nested inside sub-archives of `BTL/BOSS.AFS`,
`ENEMY.AFS`, `MAGIC.AFS`, `PARTY.AFS` and `SYS.AFS` (at 16-byte boundaries,
which is how the extractor finds them).

| offset | type | meaning |
|--------|------|---------|
| 0x00 | u32 | bank number |
| 0x04 | u32 | VAB slot the bank loads into (the lines of `GR2.MLT`) |
| 0x08 | u32 | program count `n` |
| 0x0C | u32 | total bank size in bytes |
| 0x10 | u32 x n | sound number of each program |
| 0x800 | 16 bytes x n | program table |

Program entry: u32 data offset from 0x800 (the first is `16*n`), u16 SPU pitch
(`rate = pitch*48000/4096`; 0x759 = 22050 Hz), u16 length in 60 Hz ticks, u32
volume/pan, u32 ADSR. A zero pitch marks an unused program.

Slots, from `GR2.MLT`: 0 system, 1 and 2 map, 3 Ryudo (`c01`), 4 Elena (`c02`)
and Millenia (`c03`), 5 Roan (`c04`), Tio (`c05`) and Millenia (`c03b`), 6 Mareg
(`c06`) and Roan (`c07`), 7 magic and bosses. Character banks use bank numbers
400, 430, 460, 490, 520, 550, 580 (and 484 for `c03b`), so each character's
clips are separate. `c03` and `c03b` hold the same samples.

Special-move calls are in further slot-7 banks inside `BTL/PARTY.AFS`, numbered
840-869: one bank per move, grouped by character in the order and with the move
counts of `BTL/BTL_CFG.TXT` (Ryudo 4, Elena 4, Millenia 6, Roan 4, Tio 4,
Mareg 4, Roan 4). The grouping rests on the bank count matching exactly and on
the sound numbering; it was not confirmed by ear.

In the character banks the spoken programs sit at the same list positions in
every bank (program 8 onward, between the effects).

## Movies: `LOGO/*.MOV`

Sector 0 is a stream header as above (stereo, 44100 Hz, tick count set), then
64 sectors of audio, then an MPEG-2 program stream (video) with further audio
chunks of 13-25 sectors inserted into it. The chunks start at arbitrary sector
boundaries, **not** at MPEG pack boundaries, so the video packs cannot be used
to skip over video. Audio sectors are recognised by content instead (at least
120 of the 128 frame flag bytes equal 2, and every frame header is in range);
for all 31 movies this finds exactly `ceil(size / 2048)` sectors. Audio is
interleaved left/right in 2048-byte blocks.

## Clip numbering

| id | refers to |
|----|-----------|
| `stz/NNNN` | position in `STZ.IDX`; `index_entry.number` is the stream number |
| `battle-c0n/SSSSS` | character bank, sound number |
| `battle-bBBBB/SSSSS` | magic/boss bank number, sound number |
| `battle-sys/SSSSS` | system banks, sound number |
| `map-XXXX/SSSSS` | map archive, sound number |
| `mov-NAME/NAME` | movie sound track |

Identical samples stored in several banks become one clip; `index_entry.refs`
lists every (file, AFS entry, offset, bank, slot, program, sound) holding it.

## Classification

`audio_labels.json` maps clip id to `[kind, basis]`; `audio_classify.py`
regenerates it from an `--all-audio` extraction using two CPU models (Whisper
`small.en` for words, an AudioSet AST tagger for speech/shout/grunt) plus a
hand list made from spectrograms of the character banks. Without a label the
extractor falls back to structure (mono stream = voice, stereo = bgm).

## Uncertain

- Which script operand selects a stream: the stream number (stored in the index
  word) is the likely one, the index position the other candidate.
- Meaning of the index word's top bit.
- `GR2.IDX` (8-byte records) is not needed to find any audio; its role is unknown.
- The `scene` field in the index marks mono streams over 15 s as likely
  multi-speaker; that is a duration threshold, not speaker analysis.
- Movie voice clips are the whole sound track: speech is mixed with music and
  effects and there is no separate speech stem on the disc.
- Very short grunts and vocalised effects (monsters, crowds) are borderline
  between voice and sfx; `kind_basis` says which evidence decided each one.
- Long mono streams hold several speakers and need diarisation to split.
