# Dialogue and sound routines

Where to look to add voice to dialogue. Addresses are in the running game;
`FIELD.BIN` ones are valid while the field overlay is loaded.

How much to trust a statement:

- **matched**: the C for it is in the tree and rebuilds the disc's bytes.
- **read**: read from the disassembly and m2c output, not yet in C.
- **inferred**: deduced from how something is used.

Nothing here has been confirmed in a running game.

## Where to hook a voice clip

| Event | Where |
| --- | --- |
| A message is asked for | `MsgRequest(id, force)` 0x197100, returning 0 |
| A page starts being laid out | `MsgUpdate` sees window flag 0x1, clears it and calls `MsgLayout` |
| A page is complete | window flag 0x8 gets set (by codes 0x17, 0x1A, 0x1B or the end codes) |
| The player dismisses a page | in `MsgUpdate`, after the flag 0x8 wait passes its button test (0x193FF8) |
| The message is cut off | `MsgClose` 0x191DD0, which `MsgRequest` and `MsgRunScript` call before replacing a message |

To play clip N when a page appears and stop it when the page is dismissed:
start at the flag 0x1 branch of `MsgUpdate` (0x193CF8), stop at the dismiss
branch (0x193FF8) and in `MsgClose`, and count pages from 0 in `MsgRequest`
and `MsgRunScript`. Flag 0x1 is also set to resume a page after a pause (flag
0x10), so a new page is the first layout after a request or a dismissal, not
every one. (read)

A clip can be keyed by (area, message id, page number). The id is at
0x236CC0. Where the area number lives is **not established**: 0x239504 and
0x2394FC hold the number of the file last loaded into each of two map buffers
(inferred, from the loader at 0x1FF1C0). Until that is confirmed, a hash of the
page's text bytes is a key that needs nothing else.

## Message state

`include/field_msg.h` has the structures.

| Address | What |
| --- | --- |
| 0x236CC0 | `gMsg`: u16 id (0xFFFF: none), flags, and the script's saved registers (matched) |
| 0x236CC8 | `gMsg.script`: where the script resumes (matched) |
| 0x236CD0 | two box frames, 12 bytes each |
| 0x236CE8 | `gWin`: u8 state (0xFF: closed), u16 flags at +2, cursor x at +4, line at +6 (matched) |
| 0x236CFC | f32 `gWin.timer` (matched) |
| 0x236D00 | `gWin.text`: the next byte of page text to lay out (read) |
| 0x236D10 | three portraits, 8 bytes each (matched) |
| 0x236D28 | eleven sound channels, 12 bytes each: s32 handle, s32 sound number (matched) |
| 0x236E09 | kind of the box that is open, the operand of code 0x17 (read) |
| 0x236E24 | the byte of script or text being read (matched) |
| 0x236E28 | the script variables and flags (matched) |
| 0x236E30, 0x236E34 | the loaded map's message index and message data (matched) |

Window flags (0x236CEA), from `MsgUpdate` and the layout code (read):

| Bit | Meaning |
| --- | --- |
| 0x1 | lay out more text |
| 0x2 | pause |
| 0x4 | close when this page is dismissed |
| 0x8 | page is complete and waiting |
| 0x10 | timer running; when it ends, 0x1 is set |
| 0x20 | choice box |
| 0x40 | event box |
| 0x100 | recompute the box for the next page |
| 0x400, 0x800 | the page is dismissed without a button |

## Message data

The map's message block starts with the offset to the message data, followed by
the index: pairs of u16 (id, offset), ending with offset 0xFFFF. A message
starts at `data + 8 * offset` (`MsgFind`, matched; the loader is 0x191048,
read). A message is a script, run by `MsgRunCommands` (0x197378), in which
code 0x17 opens a text box; the bytes that follow are page text, read by the
layout code (0x194558), until the next 0x17. Bytes below 0x20 are control codes
and the rest are characters; a character takes two bytes when the second is
0xF0 or more (`MsgReadChar`, matched). Code operands are little-endian
(`MsgReadU16`, `MsgReadU32`, matched); script variables are stored big-endian.

## Script codes (`MsgRunCommands`, read)

These run outside text boxes. "Rewind" means the script steps back to the code
and tries it again next frame. Codes not listed were not worked out.

| Code | Operands | What |
| --- | --- | --- |
| 0x00, 0x01, 0x02 | | end the message (`MsgClose`) |
| 0x03 | u8 op, u16 offset | high nibble of op: 0 return, 1 jump if the last condition was false, 2 jump, 3 call. Target: data + ((op & 0xF) << 16) + offset (matched: `MsgCommandJump`) |
| 0x04 | u8 | animation bank for code 0x05 |
| 0x05 | u8 type, u8 index | actor animation; types 2 and 3 rewind until it finishes |
| 0x07 | u8 0 to 7, operands | shop, inn and similar screens |
| 0x08, 0x09, 0x0A | u16 (offset, op in the top 3 bits), u8 / u16 / u32 | variable: op 0 set, 1 add, 2 and up compare (sets the condition) |
| 0x0B | u16 (flag, op in the top 3 bits) | game flag: 0 clear, 1 set, 2 condition and not flag, 3 condition and flag, 4 nothing (matched: `ScriptFlagOp`) |
| 0x0D | operands | camera |
| 0x14 | u8 channel, u8 op, u16 sound, u8 volume | sound, see below |
| 0x15 | u8 sub, 3 x u8 | volume and fades: sub 0 channel volume, 1 and 2 driver-wide |
| 0x16 | u8 sub, operands | screens and pictures |
| 0x17 | u8 box kind | open a text box: 0, 1, 2 dialogue, 0x20 event, 0x40 choice, 0x80 system |
| 0x18 | u8 side, u8 face | portrait and name plate; face 0xFF removes it (matched: `MsgPortraitSet`) |
| 0x1D | 0xFF, u8 n | wait n frames |
| 0x1D | u8 channel, u16 position | rewind until the channel's stream has reached the position |

## Page codes (layout, 0x194558, read)

| Code | Operands | What |
| --- | --- | --- |
| 0x00, 0x01, 0x02 | | end of the message: page complete, close on dismissal |
| 0x04, 0x05, 0x0B, 0x0D | as in the script | |
| 0x13 | u8 sub, and a u32 for some | insert a name or number |
| 0x14 | u8 channel, u8 op, u16 sound, u8 volume | sound, see below |
| 0x15 | 4 x u8 | volume and fades |
| 0x16 | u8 sub 0x11 or 0x12, u8 portrait | clear or set a byte of a portrait's record |
| 0x17 | u8 box kind | next speaker or box: completes the page |
| 0x18 | u8 side, u8 face | portrait |
| 0x1A | | page break: complete and wait (matched: `MsgPageBreak`) |
| 0x1B | | complete, and dismiss without a button |
| 0x1C | u8 frames | text speed; 0 shows the rest at once, 0xFF restores 1 |
| 0x1D | 0xFF, u8 n | pause n frames (skipped while fast-forwarding) |
| 0x1D | u8 channel, u16 position | pause until the channel's stream has reached the position |
| 0x1E | u8 color | text color |
| 0x1F | | new line (matched: `MsgNewLine`) |

The **face number** of code 0x18 picks both the picture and the name on the
name plate (0x192860 passes it to 0x193500), so for faces below 0x30 it
identifies the speaker. (read)

## How a page waits (`MsgUpdate` 0x193A48, read)

- While text is appearing, button bit 0x2 of the pad word at
  `*(*0x239834 + 16)` fast-forwards. The same timer (flag 0x10) paces both the
  characters and the pauses; it counts down by 1.0 per frame, or 1.2 when game
  flag 0x8CA is set (inferred: 50 Hz).
- A complete page (flag 0x8) waits for bit 0x2 or 0x4, then lays out the next
  page, or closes if flag 0x4 is set.
- **Game flag 0x8F2** makes complete pages advance without a button, and
  window flags 0x400 and 0x800 do the same for one page. To hold a page until a
  clip ends, keep this wait from passing while the clip plays.
- In a choice box up and down (0x10, 0x20) move, 0x4 confirms, and variable
  0x120 receives the choice, counting from 1.
- Messages with ids 0xExxx close themselves after 60 frames.
- 0x236E9C is a frame count for advancing a full page by itself, used only
  when 0x236E9A is 1. No instruction with an absolute address stores 1 there,
  so it appears unused (inferred).

## The game already streams sound in step with text

Codes 0x14 and 0x1D are what a voice line needs. The operations of code 0x14
(read):

| Op | What |
| --- | --- |
| 0 | play the sound on the channel (`MsgPlayChannelSound`) |
| 1 | cue: `SndAlloc(sound)` and hold the script or text until it has loaded |
| 2 | start: wait while loading; if the channel is not yet playing this sound and it is ready, `SndPlay` it; else set the volume |
| 3 | stop and free the channel |
| 4 | wait until the channel's sound has loaded |

The waits use 0x236E8F (set) and 0x236E90 (the handle), checked each frame by
`MsgScriptTick` (matched) through `sdGetStatus`: state 1 loading, 2 ready, 3
playing. The status word at +0xC is the stream's position, which code 0x1D
compares against (units not established; scaled under flag 0x8CA).

### Sound tables and streams (main executable, read)

- `GR2.MLT`, the disc's sound configuration, names `STZ.IDX` and `GR2.STZ`.
- `GR2.IDX` is the sound table, 8 bytes per sound number: u8 type (top bit
  set), u8, u8 bank or stream channel, u8 sample, u32. It is loaded at
  0x250320.
- Type 4 is a stream: the u32 is a key into `STZ.IDX`. Type 5 is a sample of a
  loaded bank, type 9 a bank to load.
- `STZ.IDX` is 1024 u32 entries: a flag bit, an 11-bit key in bits 20 to 30,
  and the start sector (2048 bytes) in the low 20 bits. Some entries are free.
- `sdPlayStream` (0x27AAD8) is really "prepare a sound by its type": for a
  stream it looks the key up (0x27BE70) and has the IOP preload it, so that
  `sdPlay` then starts it.

So a voice clip could be added as data: a free key in `STZ.IDX`, audio appended
to `GR2.STZ`, a type 4 record in `GR2.IDX`, and codes 0x14 (cue, start, free)
in the page. Whether the tables have room to grow, and the format of the audio
itself, are **not established** here; see `tools/voice/` for the disc's audio
formats.

## Routines

| Address | Name | What |
| --- | --- | --- |
| 0x191368 | `MsgSystemReset` | resets the whole message system (matched) |
| 0x191458 | `MsgReset` | clears the message state (matched) |
| 0x191B28 | `MsgTick` | per-frame entry of the message system (read) |
| 0x191DD0 | `MsgClose` | closes the message and its boxes (matched) |
| 0x193128 | `MsgPlayChannelSound(channel, sound, volume)` | (matched) |
| 0x193230 | `MsgPlaySound(sound)` | the same on channel 10, without setting a volume (matched) |
| 0x193650 | `MsgSoundState` | state machine that waits for two sounds to end and starts others (inferred) |
| 0x193A48 | `MsgUpdate` | per-frame window update (read) |
| 0x194248 | `MsgLayout` | lays out more of the page (read) |
| 0x196E18 | `MsgStepScript` | runs the script until it waits or ends (read) |
| 0x196F70 | `MsgScriptTick` | waits for timers, sounds and the window, then steps the script (matched) |
| 0x197100 | `MsgRequest(id, force)` | 0 started, 2 another message is running, 3 no such message (read) |
| 0x1972A8 | `MsgRunScript(script, force)` | runs a script that is not one of the map's, as id 0 (matched) |
| 0x197318 | `MsgFind(id)` | (matched) |
| 0x197378 | `MsgRunCommands` | the script interpreter (read) |
| 0x19D910 | `SndAlloc(sound)` | prepares a sound, returning a handle or -1 (read) |
| 0x19DC40 | `SndPlay(handle, sound)` | (read) |
| 0x19DCF0 | `SndPlayAt(handle, sound, position)` | positional (read) |
| 0x19DE20 | `SndSetVolume(handle, volume, time)` | (inferred) |
| 0x19DF68 | `SndFree(handle)` | (read) |

## Sound driver (main executable)

Overlays reach these through the table at 0x102200. (read)

| Address | Slot | Name | What |
| --- | --- | --- | --- |
| 0x27A1A0 | 0x102238 | `sdPlay(request)` | `{handle, sound, ...}` |
| 0x27A5C8 | 0x10223C | `sdPlayAt(request)` | positional play |
| 0x27A6E0 | 0x10222C | `sdGetStatus(handle, status)` | byte 0 state, byte 3 is 10 or 11 when ended |
| 0x27A6A8 | 0x102240 | `sdStop(handle)` | |
| 0x27A8C0 | 0x10221C | `sdSetVolume` | |
| 0x27AAD8 | 0x102220 | `sdPlayStream(request)` | prepare by sound type, see above |
| 0x27B388 | 0x102248 | `sdLoadBank` | loads a sound effect bank, `SMPB` (inferred) |
| 0x27BAB0 | | `sdFindHandle(handle)` | the 104-byte record of a handle, 64 records at 0x3F6F80 |
| 0x274B18 | | `sdInit` | loads `GS_IOP.IRX` (inferred) |

## IOP side (`MODULES/GS_IOP.IRX`)

The game's sound driver keeps its debugging symbols. The parts that matter
here: `spu2_server` / `spu2_command` (voices and sound effects: `set_vab`,
`vms_keyon`, `vms_keyoff`, `vms_setvol`), its streaming player for VBS audio
(`trans_vbs0`, `trans_vbs`, `keyon_vbs`, `keyoff_vbs`, `setvol_vbs`,
`stop_vbs`), `movie_server`, and `file_server` / `file_command` for disc reads.
A long voice line should go through the streaming path rather than a sound
effect bank.
