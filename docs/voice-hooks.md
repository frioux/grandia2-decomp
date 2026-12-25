# Dialogue and sound routines

Where to look to add voice to dialogue. Addresses are in the running game;
`FIELD.BIN` ones are valid while the field overlay is loaded. "Seen" means
read from the code; "likely" means inferred from how it is used. Nothing here
has been confirmed in a running game unless it says so under "Tried".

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

## Field message window (`FIELD.BIN`)

| Address | Name | What |
| --- | --- | --- |
| 0x197100 | `MsgRequest(u16 id, u8 flag)` | Asks for message `id` to be shown (seen): looks it up, resets the window and records the id at 0x236CC0. Ids 0xExxx are treated specially. |
| 0x197318 | `MsgFind(u16 id)` | Looks `id` up in the loaded map's message index (`*0x236E30`: pairs of u16 id, u16 offset) and returns `*0x236E34 + 8 * offset`, or -1 (seen). |
| 0x191458 | `MsgReset` | Clears the window state for a new message (seen). |
| 0x191DD0 | `MsgClose` | Closes the window (likely). |
| 0x191B28 | `MsgTick` | Per-frame entry of the message system (seen: it calls the update below through 0x191D40). |
| 0x193A48 | `MsgUpdate` | Per-frame window update: button handling, page timer, next-page arrow (seen). |
| 0x194248 | `MsgLayout` | Lays out more of the message; runs when window flag 0x1 is set (seen); calls 0x194558. |
| 0x197378 | `MsgRunCommands` | Interprets the message's control codes (seen): reads bytes at `*0x236E24`; values below 30 dispatch through a jump table, the rest are text. |

State (seen):

| Address | What |
| --- | --- |
| 0x236CC0 | u16 id of the message being shown, 0xFFFF when none |
| 0x236CEA | u16 window flags: 0x1 lay out more text, 0x8 page is full and waiting, 0x10 page timer running |
| 0x236CFC | f32 page timer |
| 0x236E24 | pointer to the next byte of message text |
| 0x236E9C | u16 frames after which a full page advances by itself; 0 waits for the player |

**Page advance** (seen): in `MsgUpdate`, a full page (flag 0x8) either starts
the timer from 0x236E9C (flag 0x10) or draws the arrow (0x195658) and waits;
when the timer in 0x236CFC ends, flag 0x10 is cleared and flag 0x1 set, and
`MsgLayout` produces the next page. A button press is read as bit 0x2 of the
word at `*(*0x239834 + 16)`, which is cleared when used.

So a voice line can be keyed by (map, message id at 0x236CC0, page number),
started when flag 0x1 leads to a new page, and the engine's own auto-advance
(0x236E9C) can hold a page for the length of the clip.

## Sound in the message system (`FIELD.BIN`)

The message code already plays sounds through numbered channels (records of 12
bytes from 0x236D28: handle, sound number).

| Address | Name | What |
| --- | --- | --- |
| 0x193128 | `MsgPlayChannelSound(channel, sound, volume)` | Stops the channel's previous sound and plays `sound` (seen). |
| 0x193230 | `MsgPlaySound(sound)` | The same on channel 10 (seen). |
| 0x193650 | `MsgSoundState` | State machine (0x236CB8) that waits for two sounds to end and starts others (seen). |
| 0x19D910 | `SndAlloc(sound)` | Returns a handle (0 to 63) for a sound, -1 on failure (likely). |
| 0x19DC40 | `SndPlay(handle, sound)` | Starts it (seen). |
| 0x19DCF0 | `SndPlayAt(handle, sound, position)` | Starts it positioned in the world (seen: converts a position to pan and volume). |
| 0x19DE20 | `SndSetVolume(handle, volume, time)` | (likely) |
| 0x19DF68 | `SndFree(handle)` | Stops and releases it (seen). |

## Sound driver (main executable)

Overlays reach these through the table at 0x102200.

| Address | Slot | Name | What |
| --- | --- | --- | --- |
| 0x27A1A0 | 0x102238 | `sdPlay(request)` | `{handle, sound, ...}` (seen) |
| 0x27A5C8 | 0x10223C | `sdPlayAt(request)` | positional play (seen) |
| 0x27A6E0 | 0x10222C | `sdGetStatus(handle, status)` | byte 0 of `status` is the state, byte 3 is 10 or 11 when ended (seen) |
| 0x27A6A8 | 0x102240 | `sdStop(handle)` | (likely) |
| 0x27A8C0 | 0x10221C | `sdSetVolume` | (likely) |
| 0x27AAD8 | 0x102220 | `sdPlayStream` | streams an `SMPB` sound from disc (likely: it prints the sector length and checks the `SMPB` tag) |
| 0x27B388 | 0x102248 | `sdLoadBank` | loads a sound effect bank, `SMPB` (likely) |
| 0x27BAB0 | | `sdFindHandle(handle)` | the 104-byte record of a handle, 64 records at 0x3F6F80 (seen) |
| 0x274B18 | | `sdInit` | loads `GS_IOP.IRX` (likely) |

## IOP side (`MODULES/GS_IOP.IRX`)

The game's sound driver keeps its debugging symbols. The parts that matter
here: `spu2_server` / `spu2_command` (voices and sound effects: `set_vab`,
`vms_keyon`, `vms_keyoff`, `vms_setvol`), its streaming player for VBS audio
(`trans_vbs0`, `trans_vbs`, `keyon_vbs`, `keyoff_vbs`, `setvol_vbs`,
`stop_vbs`), `movie_server`, and `file_server` / `file_command` for disc reads.
A long voice line should go through the VBS streaming path rather than a sound
effect bank.
