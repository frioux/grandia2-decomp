# Dialogue and sound routines

Where to look to add voice to dialogue. Addresses are in the running game;
`FIELD.BIN` ones are valid while the field overlay is loaded.

How much to trust a statement:

- **matched**: the C for it is in the tree and rebuilds the disc's bytes.
- **parked**: written as C in `parked/`, not yet matching; the logic is believed
  right.
- **read**: read from the disassembly and m2c output, not yet in C.
- **inferred**: deduced from how something is used.

Nothing here has been confirmed in a running game except what is under
"Tried".

## Tried

`src/mod/field/voice_hook.c` (`make mod-test`) redirects the calls to
`MsgRequest` (10) and `MsgTick` (6). In PCSX2, a box opened by the field's
start map closes by itself 90 frames after the mod sets bit 0x2 of the button
word below; the unmodified game keeps it open. So:

- `MsgRequest` returns 0 when it shows the message;
- a confirm press can be made up in `MsgTick`, which ends a line's last page as
  well as the others. The auto-advance timer at 0x236E9C alone does not close
  a message's last page.

The mod also calls `MsgPlaySound(1)` as the box opens. That the call returns is
tested; that it is audible has not been checked (the tests run without audio).

## Where to hook a voice clip

| Event | Where |
| --- | --- |
| A message is asked for | `MsgRequest(id, box)` 0x197100 returning 0 (matched) |
| A page starts being laid out | `MsgUpdate` (matched) sees window flag 0x1, clears it and calls `MsgLayout` (matched) |
| A code inside page text | `MsgPageCode(code, unused)` 0x194558 (matched) |
| The speaker changes | `MsgPortraitSet(face, side)` 0x1927B0 (matched) |
| A page is complete | window flag 0x8 gets set (codes 0x17, 0x1A, 0x1B and the end codes) (matched) |
| The player dismisses a page | in `MsgUpdate`, after the flag 0x8 wait passes its button test (0x193FF8) (matched) |
| The message is cut off | `MsgClose` 0x191DD0, which `MsgRequest` and `MsgRunScript` call before replacing a message (matched) |

To play clip N when a page appears and stop it when the page is dismissed:
start at the flag 0x1 branch of `MsgUpdate` (0x193CF8), stop at the dismiss
branch (0x193FF8) and in `MsgClose`, and count pages from 0 in `MsgRequest`
and `MsgRunScript`. Flag 0x1 is also set to resume a page after a pause (flag
0x10), so a new page is the first layout after a request or a dismissal, not
every one.

## Identifying a line

A clip can be keyed by **(map number, message id, page number)**.

- The message id is `gMsg.id` at 0x236CC0 (matched).
- The map number is `gFieldMap` 0x239828, the map in play. While a map is
  loading, `gFieldMapRequest` 0x239494 holds the new number and `gFieldMap`
  still the old one. The number is written as four hex digits to name the map's
  `.AFS` archive. The load sequence, and where to hook it, is in
  `docs/map-loading.md` (matched).
- The map's messages are bound by `MsgSetMapData(block)` 0x191048 (matched),
  which `FieldMapSetup` calls with a section of the map's data block
  (matched).
- 0x2394FC to 0x239508 are pointers to file buffers, not map numbers (read).

Messages built while the game runs have no fixed text: ids 0xC000 (a number,
`MsgShowNumber`, matched) and 0xEF00 (`func_00196190`, not in C) come from a
buffer at 0x236E20, and `MsgRunBuiltin` (matched) runs one as id 0x1FFF.

## Who is speaking

The face number of code 0x18 picks both the picture and the name plate, so it
identifies the speaker (`MsgPortraitShow` matched, `MsgNameCopy` matched).

- The name is line `face` (from 0) of message 0x1100 of the map, or of 0x1101
  when game flag 0x8F9 is set.
- A name is looked up only for side 0.
- Faces from 0x30 up have no picture and their number is not kept in the
  portrait slot, so take it from the argument of `MsgPortraitSet`.

## When a line can play (field, matched unless said)

`docs/binaries.md` has the field's main loop and states. What matters to a
voice mod:

- Messages are ticked by `MsgTick(2)` from the walking frame 0x1F9C38 (state 2,
  not while the field menu is open, and not in state 2's shop when
  0x2397EA is set), by the map transitions while message 0x1000 runs (states 1
  and 5), and by `FieldStateMap1000` (state 6).
- State 1 runs message 0x1000 of the new map while the screen is faded out;
  0x1001 follows once the map's data has arrived.
- A battle (state 3, `FieldStateBattle`, parked) does not call `MsgTick` and
  does not touch the message state on the way in: the call into the battle
  program returns only when the battle is over. A clip that is playing when a
  battle starts has to be stopped by the mod (`func_001FB0E8` 0x1FB0E8 is
  the point). The battle also takes its own sound bank: step 3 reloads the
  field's with `SndLoadGroupBank` afterwards.
- Every map change stops all the field's sounds (`SndReleaseAll`, step 1 of the
  transition).
- The frame rate the field assumes comes from game flag 0x8CA (see below); the
  main loop itself waits one vertical blank a frame.

## Talking to an actor (field, matched)

`FieldTalk` (0x1F60D0, `src/field/1F5F90.c`) asks for the message when the
pad button with bit 4 is pressed and `FieldFindTalkTarget` finds someone: the
nearest actor in reach whose message number (+0x4A) is not 0. It calls
`MsgRequest(number, 0)`, and keeps the actor in `gFieldTalkActor` (0x2471CC)
until no message is running, when it turns the actor back. While that pointer
is set, it is the actor who was talked to.

## Requests

`MsgRequest` returns 0 when it starts the message, 2 while another is running
and 3 when the map has no such id (matched). A message 0xExxx can be replaced by
another and closes itself after 60 frames (matched). `MsgTick` stops processing
messages while the game rate is neither 0 nor 1, except for ids 0x1xxx and
0xFxxx (matched).

## Message state

`include/field_msg.h` has the structures.

| Address | What |
| --- | --- |
| 0x236CC0 | `gMsg`: u16 id (0xFFFF: none), flags, and the script's saved registers (matched) |
| 0x236CC8 | `gMsg.script`: where the script resumes (matched) |
| 0x236CD0 | two box frames, 12 bytes each |
| 0x236CE8 | `gWin`: u8 state (0xFF: closed), u16 flags at +2, cursor x at +4, line at +6 (matched) |
| 0x236CFC | f32 `gWin.timer` (matched) |
| 0x236D00 | `gWin.text`: the next byte of page text to lay out (matched) |
| 0x236D10 | three portraits, 8 bytes each (matched) |
| 0x236D28 | eleven sound channels, 12 bytes each: s32 handle, s32 sound number (matched) |
| 0x236E09 | kind of the box that is open, the operand of code 0x17 (matched) |
| 0x236CB8 | step of the two-sound replay, `MsgSoundState` (matched) |
| 0x236E8F, 0x236E90 | waiting for a sound to load, and its handle (matched) |
| 0x236E24 | the byte of script or text being read (matched) |
| 0x236E28 | the script variables and flags (matched) |
| 0x236E30, 0x236E34 | the loaded map's message index and message data (matched) |

Window flags (0x236CEA), from `MsgUpdate` and the layout code (matched):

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
| 0x8000 | set by code 0x1B; the text stays on screen when the page ends |

## Message data

The map's message block starts with the offset to the message data, followed by
the index: pairs of u16 (id, offset), ending with offset 0xFFFF. A message
starts at `data + 8 * offset` (`EvtScnrFind` and `MsgSetMapData`, matched). A
message is a script, run by `MsgRunCommands` (0x197378), in which
code 0x17 opens a text box; the bytes that follow are page text, read by the
layout code (0x194558), until the next 0x17. Bytes below 0x20 are control codes
and the rest are characters; a character takes two bytes when the second is
0xF0 or more (`MsgReadChar`, matched). Code operands are little-endian
(`EvtScnrReadU16`, `EvtScnrReadU32`, matched); script variables are stored big-endian.

## Script codes (`MsgRunCommands`, parked)

These run outside text boxes, and all come from the parked C, which is close
to the disc's code but does not match it. `MsgRunCommands` reads a code byte,
runs it and goes on to the next; it returns when a code says to stop. When the
byte at 0x236DFC is set it instead yields the thread after the code. "Rewind"
means the script steps back to the code and tries it again next frame.
Variable 0x120 is where the codes that ask something put the answer.

| Code | Operands | What |
| --- | --- | --- |
| 0x00, 0x01, 0x02 | | end the message (`MsgClose`) |
| 0x03 | u8 op, u16 | high nibble of op below 4: 0 return, 1 jump if the last condition was false, 2 jump, 3 call; target data + ((op & 0xF) << 16) + offset (matched: `EvtScnrOpJump`); a jump backwards stops for this frame. 4: the u16 is a game flag (top 3 bits: the value wanted, 0 or not) and the script rewinds until the flag has it. 5: variable 0x120 = a random number below the u16 |
| 0x04 | u8 | animation bank (the high byte of the numbers in codes 0x05 and 0x10) |
| 0x05 | u8 type, u8 index | animation or effect `bank * 256 + index`: types 0 and 1 start it and stop for this frame; 2 and 3 rewind until it has finished |
| 0x06 | u16, u8 | looks up the pair (`func_001D5278`) and, if found, calls `func_001D5100` with it and the u8 |
| 0x07 | u8 sub, operands | 0, 1: screens `func_00204B60` / `func_00204BB8`, then end; 2: opens a menu screen; 3 (four u8), 4: screens of the record at 0x237168; 5 (two u8): variable 0x120 = the first, starts a battle (`func_001FB0E8`) for the second; 6, 7: ask for a screen through 0x239805 and 0x239ECD |
| 0x08, 0x09, 0x0A | u16 (offset, op in the top 3 bits), u8 / u16 / u32 | variable: op 0 set, 1 add, 2 and up compare (sets the condition) (matched: `EvtScnrOpVar`) |
| 0x0B | u16 (flag, op in the top 3 bits) | game flag: 0 clear, 1 set, 2 condition and not flag, 3 condition and flag, 4 nothing (matched: `EvtScnrOpFlag`) |
| 0x0C | u8 | clears a block of script variables (matched: `ScriptVarClear`): 0 both blocks, 1 the 32-byte one, 2 the 16-byte one, 3 `func_002076E8` |
| 0x0D | u8 sub, operands | camera and screen: 0 (four u16) move to four values over 16 frames; 1 move back to the default distance; 2 (u8), 3 (u8), 4, 5, 6: fades and other effects |
| 0x0E | u8 sub, u8 slot if sub is 6, u16 value if sub is 5 or 6 (else two bytes skipped) | the seven party members: 0 restore everything, 1 to 4 restore one value each (HP, two more counters, status), 5 take `value` HP from each (0 halves it), 6 set one member's HP |
| 0x0F | u8 (sub in the top 3 bits, two bits, member in the low 3) | party member operations; sub 3 has a further u8, sub 7 a further u16 |
| 0x10 | u8, three u16 | when the u8 is 0: changes map (`func_001E42A8(bank * 256 + first, map, entry)`, read): with a first argument of 0 at once, else through a map object (a door) |
| 0x11 | u8 sub, u16 index | save data counts: 0 variable 0x120 = whether it is not zero, 1 add one, 3 take one (matched) |
| 0x12 | u8 | nothing |
| 0x13 | u8 sub, u32 | the save data's word at +4: 0 copy it to variable 0x120, 1 add, 2 subtract (matched) |
| 0x14 | u8 channel, u8 op, u16 sound, u8 volume | sound, see below |
| 0x15 | u8 sub, 3 x u8 | volume and fades: sub 0 channel volume (channel, volume, time), 1 and 2 driver-wide |
| 0x16 | u8 sub, operands | screens and pictures, below |
| 0x17 | u8 box kind | opens a text box (0, 1, 2 dialogue, 0x20 event, 0x40 choice, 0x80 system), sets bit 0x80 of the save data's byte at +0x22, lays out the page with `MsgSkipPage(0x10)` and returns |
| 0x18 | u8 side, u8 face | portrait and name plate; face 0xFF removes it (matched: `MsgPortraitSet`) |
| 0x1D | 0xFF, u8 n | wait n frames (timer at 0x236EA0) |
| 0x1D | u8 channel, u16 position | rewind until the channel's stream has reached the position (times 1.2 under flag 0x8CA), then stop for this frame |
| other | | as the end of 0x17: opens no new box, but returns the same way |

Subcodes of 0x16: 0x00 (u16) saves the game state the screen overwrites and
starts it with an empty one; 0x01 (u16) opens it and clears the pictures;
0x02 restores the saved state; 0x03 closes; 0x10 (u8 slot, u16 id, u16 x,
u16 y, u8), 0x11/0x12 (u8 slot, show/hide), 0x13 (u8 slot, remove), 0x14
(u8 slot, u8, u16) and 0x15 (u8 slot, u8, two u16) set up the eight pictures
(18-byte records at 0x2381D0); 0x20/0x21 (two u16) turn buttons and directions off and on
again for the player; 0x22 (u16 screen, u8, u8) names one of up to four cursor
rows the player is allowed to choose on that screen. `func_001AA908` (matched)
applies both. The names of the other subcodes are inferred from how their
fields are stored.

## Page codes (`MsgPageCode`, matched)

| Code | Operands | What |
| --- | --- | --- |
| 0x00, 0x01, 0x02 | | end of the message: page complete, close on dismissal |
| 0x04, 0x05, 0x0B, 0x0D | as in the script | |
| 0x13 | u8 sub, a u32 unless sub is 3 | 0 to 2 save data operations, 3 draws variable 0x120 as digits |
| 0x14 | u8 channel, u8 op, u16 sound, u8 volume | sound, see below |
| 0x15 | 4 x u8 | volume and fades |
| 0x16 | u8 sub 0x11 or 0x12, u8 portrait | clear or set a byte of a portrait's record |
| 0x17 | u8 box kind | next speaker or box: completes the page |
| 0x18 | u8 side, u8 face | portrait |
| 0x1A | | page break: complete and wait (matched: `MsgPageBreak`) |
| 0x1B | | complete (sets window flag 0x8000) |
| 0x1C | u8 frames | text speed; 0 shows the rest at once, 0xFF restores 1 |
| 0x1D | 0xFF, u8 n | pause n frames (skipped while fast-forwarding) |
| 0x1D | u8 channel, u16 position | pause until the channel's stream has reached the position |
| 0x1E | u8 color | text color |
| 0x1F | | new line (matched: `MsgNewLine`) |

Some codes leave the read pointer before their operands, which are then read as
page text: code 0x13, and operations 1 and 4 of code 0x14. In a page, use only
operations 0, 2 and 3 of code 0x14, and cue a sound from the script before the
box opens.

## How a page waits (`MsgUpdate` 0x193A48, matched)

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
(matched in `MsgPageCode`):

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
compares against (times 1.2 under flag 0x8CA). It counts the vertical blanks the
driver has spent playing the sound, not the sound chip's read position (read).

`MsgSoundState` (matched) waits for the sounds on channels 0 and 1 to end, then
loads and plays both again, holding the script while each loads. A voice clip
should use another channel.

### Sound tables and streams (main executable)

- `GR2.MLT`, the disc's sound configuration, names `STZ.IDX` and `GR2.STZ`
  (read).
- `GR2.IDX` is the sound table (`SdSound` in `include/sd.h`), 8 bytes per sound
  number: s8 type (top bit: bank loaded), u8, s8 bank or stream channel, u8
  sample, then a u32 key (streams) or u16 duration and s16 volume 0 to 10000
  (samples). Type 4 is a stream, 5 a sample, 9 a bank to load. (parts matched,
  the rest read)
- `STZ.IDX` is 1024 u32 entries: the start sector in bits 0 to 19, a key in bits
  20 to 30, and a flag in bit 31. A sound's length is the next entry's start
  minus its own (matched: `sdFindStz`), so an appended clip also needs an entry
  after it. With the flag set the handle is never freed by time, probably a
  loop (inferred).
- There are two stream channels (matched: `sdStopStreams`), and preparing a
  stream on a busy one stops what is on it (read).
- `sdPrepare` (0x27AAD8) prepares a sound by its type (parked). For a stream it
  looks the key up and has the IOP preload it; `sdPlay` then starts it.

So a voice clip could be added as data: a free key in `STZ.IDX`, audio appended
to `GR2.STZ`, a type 4 record in `GR2.IDX`, and code 0x14 in the script (cue)
and page (start, free). Whether the tables have room to grow, and the format of
the audio itself, are **not established** here; see `tools/voice/` for the
disc's audio formats.

## Routines

| Address | Name | What |
| --- | --- | --- |
| 0x191048 | `MsgSetMapData(block)` | points the message system at a map's messages (matched) |
| 0x191368 | `MsgSystemReset` | resets the whole message system (matched) |
| 0x191458 | `MsgReset` | clears the message state (matched) |
| 0x191B28 | `MsgTick` | per-frame entry of the message system (matched) |
| 0x191DD0 | `MsgClose` | closes the message and its boxes (matched) |
| 0x192860 | `MsgPortraitShow` | loads a face and renders its name plate (matched) |
| 0x193128 | `MsgPlayChannelSound(channel, sound, volume)` | (matched) |
| 0x193230 | `MsgPlaySound(sound)` | the same on channel 10, without setting a volume (matched) |
| 0x193650 | `MsgSoundState` | replays the sounds of channels 0 and 1 (matched) |
| 0x193A48 | `MsgUpdate` | per-frame window update (matched) |
| 0x194248 | `MsgLayout` | lays out more of the page (matched) |
| 0x194558 | `MsgPageCode` | the control codes in page text (matched) |
| 0x196E18 | `MsgStepScript` | runs the script until it waits or ends (matched) |
| 0x196F70 | `MsgScriptTick` | waits for timers, sounds and the window, then steps the script (matched) |
| 0x197100 | `MsgRequest(id, box)` | (matched) |
| 0x1972A8 | `MsgRunScript(script, box)` | runs a script that is not one of the map's, as id 0 (matched) |
| 0x197318 | `EvtScnrFind(id)` | (matched) |
| 0x197378 | `MsgRunCommands` | the script interpreter (parked) |
| 0x19D910 | `SndAlloc(sound)` | prepares a sound, returning a handle or -1 (matched) |
| 0x19DC40 | `SndPlay(handle, sound)` | (read) |
| 0x19DCF0 | `SndPlayAt(handle, sound, position)` | positional (read) |
| 0x19DE20 | `SndSetVolume(handle, volume, time)` | (matched) |
| 0x19DF68 | `SndFree(handle)` | (read) |

## Sound driver (main executable)

Overlays reach these through the table at 0x102200.

| Address | Slot | Name | What |
| --- | --- | --- | --- |
| 0x27A1A0 | 0x102238 | `sdPlay(request)` | `{handle, sound, ...}` (matched) |
| 0x27A5C8 | 0x10223C | `sdPlayAt(request)` | positional play (matched) |
| 0x27A6E0 | 0x10222C | `sdGetStatus(handle, status)` | byte 0 state, byte 3 is 10 or 11 when ended (matched) |
| 0x27A6A8 | 0x102240 | `sdStop(handle)` | (matched) |
| 0x27A8C0 | 0x10221C | `sdSetVolume(request)` | volume and fade rate, 0 to 255 (matched) |
| 0x27AAD8 | 0x102220 | `sdPrepare(request)` | prepare by sound type (parked) |
| 0x27B388 | 0x102248 | `sdLoadBank` | loads a sound effect bank, `SMPB` (inferred) |
| 0x27B668 | | `sdTick` | per-tick states, fades and positions (parked) |
| 0x27BAB0 | | `sdFindHandle(handle)` | the 104-byte record of a handle, 64 at 0x3F6F80 (matched) |
| 0x27BD40 | | `sdRelease` | stops and frees a handle (matched) |
| 0x274B18 | | `sdInit` | loads `GS_IOP.IRX` (inferred) |

## IOP side (`MODULES/GS_IOP.IRX`)

The game's sound driver keeps its debugging symbols. The parts that matter
here: `spu2_server` / `spu2_command` (voices and sound effects: `set_vab`,
`vms_keyon`, `vms_keyoff`, `vms_setvol`), its streaming player for VBS audio
(`trans_vbs0`, `trans_vbs`, `keyon_vbs`, `keyoff_vbs`, `setvol_vbs`,
`stop_vbs`), `movie_server`, and `file_server` / `file_command` for disc reads.
A long voice line should go through the streaming path rather than a sound
effect bank.
