# The voice mod

The voice mod (`MOD_VOICE`) plays a clip for each text box page that has no
recorded voice of its own, in the field, and for each page of the battle
tutorials. The clips and their index are one file on the disc, `VOICE.PAK`,
built by `tools/voice/pack_build.py`. The player is `include/mod_voice.h`,
used by `src/mod/field/voice.c` and `src/mod/battle/voice.c`.

## How to play it

One command makes the image, with every clip generated so far (from the build
machine's checkout, after `make setup` and `make check` once; from elsewhere,
`tools/remote.sh --host make voice-iso`):

```sh
make voice-iso        # iso/grandia2-voice.iso
```

On the Steam machine, start RetroArch, *Load Core* → the PlayStation 2 core
(PCSX2 / LRPS2), then *Load Content* → `iso/grandia2-voice.iso` in that
checkout. The core needs a PS2 BIOS in RetroArch's `system/pcsx2/bios/`. It is
an ordinary disc image with the game's own saves; run the command again to
pick up newer clips.

## Building

On the build machine (from elsewhere, prefix `tools/remote.sh --host`), after
`make check`:

```sh
make voice-iso                              # iso/grandia2-voice.iso
make voice-iso PACKFLAGS="--standin 500"    # recorded lines on 500 boxes
make voice-pack                             # only <voice>/pack/VOICE.PAK
make voice-test                             # hear it in the emulator
make voice-scenes [SCENES="npc battle"]     # the harder cases, see Testing
make voice-rehearsal [MAPS="2000 2010"]     # are the generated clips the right ones
```

`make voice-iso` takes every clip the generation job has finished
(`<voice>/gen/audio-post/`, else `gen/audio/`), so it can be run while the job
is still going and again later; encoded clips are cached in
`<voice>/pack/cache`, keyed by the source file's size and time. `<voice>` is
`GEN_VOICE_DIR`, else `~/grandia2/voice`; `VOICE_OUT` moves the output.
`<voice>/pack/report.json` says how many boxes got a clip.

## How a page finds its clip

The key is **(map number, where the page's text is)**, not (message id, page
number): a message is a script with branches and calls, so the third page shown
is not always the same text. The position is exact on every path.

- `script_extract.py` gives each map box a `span`: the first and last offset,
  from the map's message data, at which the game can start laying it out
  (after the box command or page break, up to the first character). Spans of
  one map do not overlap; the longest is 22 bytes. It also gives `msg_ids`,
  the messages that reach the box.
- At run time the offset is `D_00236E24 - D_00236E34` (the read pointer less
  the message data) each time `MsgLayout` is called, and the map is
  `gFieldMap` (0x239828).
- `MsgLayout` is called again for every character as the text appears. Only the
  first call of a page falls in its span; and a clip is not restarted while it
  is the current one.

Verified in the emulator on the start map: the pages of message 0x4002 started
the clips keyed by their manifest ids, in order (`make voice-test`).

## Pack format

Little-endian, 2048-byte sectors.

| Sectors | What |
| --- | --- |
| 0-1 | `"GVP1"`, u32 maps, u32 clips, u32 entries; then per map: u16 map number, u16 entries, u32 first sector of its index |
| index | per map, sector aligned: entries sorted by `lo`, two u32: `lo \| (hi - lo) << 20`, `sector in the pack \| sectors << 20` |
| clips | streams, each starting on a sector |

A clip is a stream exactly like a mono one of `GR2.STZ`
(`tools/voice/AUDIO_FORMATS.md`): a header sector (22050 Hz, not looping,
length in samples and 60 Hz ticks), ADPCM frames flagged 2, silence to the
next sector boundary, frames flagged 1 and 7 there, and padding; at least 20
sectors, as on the disc. Boxes with the same clip file share it.

Limits, all checked by the builder: 255 maps; 1536 entries a map (the most
the game's script needs is 973); clips under 4096 sectors (6 minutes); the
pack under 2 GiB.

`pack_vag.c` resamples to 22050 Hz (windowed sinc), brings the level to that
of the game's recorded lines (RMS 0.16 of full scale over the parts that are
not silent, peak at most -1 dBFS; `--keep-level` turns it off) and encodes:
every filter and shift greedily, then a search keeping 8 candidate sequences
for the best 6. Decoding against the resampled input gives about 30 dB
signal to noise (24 to 38 dB over 60 recorded lines moved off the codec's
grid).

## In the game

Field hooks (`tools/mod_build.py`):

| Call | What the mod adds |
| --- | --- |
| `MsgLayout` | looks the page up and starts its clip |
| `MsgTick` | holds a self-advancing page for its clip; stops the clip when the page is left or the box is gone |
| the game-flag read `func_00192360` | while holding, `MsgUpdate` sees the advance flag (0x8F2) clear |
| `MsgClose` | stops the clip |
| `MsgSetMapData` | stops the clip and reads the new map's index |

**Waiting and text speed.** The simplest policy that works:

- Text speed and the pauses written into the text are left as they are. The
  text is not slowed to the voice; the player can read ahead.
- A page that waits for a button still waits for one. It is never dismissed
  because its clip ended.
- A page the game would leave by itself (the advance flag that cutscenes set,
  windows with no arrow or that advance on their own, banners that close after
  a count) is held until its clip has played. In case the driver never reports
  the end, the hold is capped at the time the clip's sectors would play (at
  least 3.3 s) plus one second.
- A button press leaves any page at once, held or not, and stops its clip.

**Playing.** The clip goes through the game's own sound driver, so the driver
loads, starts, times and frees it. The mod writes an unused record of the sound
table as a stream on channel 1 with key 0x7FE, puts two entries for that key
in the unused end of the loaded `STZ.IDX`, points the driver's "first sector of
GR2.STZ" at the clip for the length of the `sdPrepare` call, then calls
`sdSetVolume` (248, what scripts give their voices) and `sdPlay`. No code of
the main executable changes and nothing on the disc but `VOICE.PAK` and
`FIELD.BIN` differs. The game has no voice volume setting to follow.

**The channel.** Stream channel 1 is the one the game's recorded voices use
(511 of its 514 voice streams' records; the other three are music).

- Boxes with recorded voice are not in the pack.
- A clip is not started while anything else is on channel 1.
- When the game prepares a stream on the channel, the driver stops ours, as it
  would any other.

**A driver race the mod works around.** The sound driver takes a stream's
length from the IOP's copy of the channel's state, which can still describe the
stream that was on the channel before. The new stream then ends at the old
one's length. This cut both clips and recorded lines of the game that took the
channel from a clip. The mod marks its own length as taken when it prepares a
clip, and for two seconds around its clips rewrites the length of whatever
stream has channel 1 with what the IOP reports by then.

**Reading the pack.** The file is found by name (`fsFind`) the first time. A
map's index is read (`fsReadPart`, blocking: the header and one to four
sectors) while the map loads, and tried again at the first page if that failed.
The read takes about 20 vertical blanks (a third of a second) in the emulator;
at a page it was a visible stall, during a map load it is not. If the pack is
missing or is not one, the mod does nothing.

**Memory.** The field mod is 14 KB above the field program's `.bss` (25 KB free
there), 12 KB of it the buffer for one map's index. The battle mod is about as
large, of 30 KB free.

## Testing

`make voice-test` (`tools/mod_voice_test.py`) records what the emulator plays
(`tools/boot_test.py --audio`: an ALSA "file" device private to the run, no
sound server). It checks that a re-encoded recorded line and three tone
sequences are each heard (correlation 0.55 to 0.9 over the music; at most 0.1
without the mod), start in step with their pages, stop when their pages are
dismissed, and that the game runs as usual with the mod and no pack.

`make voice-scenes` (`tools/mod_voice_scenes.py`) gives every box a clip of its
own tone sequence, so the recording says which clip played, and reads the mod's
log out of the emulator:

| Scene | What it does |
| --- | --- |
| `npc` | walks to a person and talks: several pages, two speakers |
| `auto` | pages that advance by themselves: each held for its own clip |
| `skip-auto` | a press leaves a held page |
| `voiced` | a script with recorded lines: no clip on them, the lines as without the mod |
| `yield` | the game's voice before and over a clip: it is not cut, clips resume |
| `choice` | pages around a choice menu |
| `skip` | presses through a long message |
| `menu` | the menu button during and after a clip |
| `leave` | out to the world map with an area title's clip playing, and back |
| `battle` | from a message with a clip into a tutorial battle, through its pages |

`make voice-rehearsal` (`tools/mod_voice_rehearsal.py`) does the same with the
generated clips: it opens the messages of a map that have the most clips,
transcribes what was recorded at each (faster-whisper on the CPU) and checks
that it is most like the text of the box then on screen. With the first
generated clips (maps 2000, 2010, 2030, 20A0, 20C0 and 2400) all 25 clips
played were their box's, the transcripts' median likeness to the text 0.98 or
better. Only messages the story's flags let run at the start of the game say
anything, so this is a sample.

`MOD_VOICE_TEST` adds what the tests need: a message id or script to run, a
flag and a battle to set off, written from outside, and a log of what the mod
did. `boot_test.py`'s `peek`, `poke` and `awaitmem` steps read and write the
emulated memory.

Each emulator run pauses the generation job while it lasts, and for about two
minutes after.

Tried once at full size: a pack with a clip for every one of the 15646 boxes
(183 maps, 658 MB of short recorded lines) builds, goes on the disc (1.9 GB
image) and plays in the start map. Encoding is the slow step, at about 10
times real time per core: for a full generated set (about a day of audio)
expect tens of minutes with the default of half the cores (`--jobs`).

## Battle

**Tutorials are voiced.** The tutorial is a command stream in `BTL/SYS.AFS:15`,
run by `func_0014D5B0`, which leaves a page on screen when it stops at a wait
command. The pack lists these pages under map number 0xFFFE, keyed by the
wait command's offset in the file (the part of the battle's number, plus the
script pointer less the part's start).

| Call | What the mod adds |
| --- | --- |
| `func_00108AF0` (set up) | stops whatever clip the field left playing |
| `func_0014CD00` (load tutorial) | reads the battle index, while the battle loads |
| `func_0014D5B0` (run script) | stops the clip of a dismissed page, starts that of a new one |
| `func_0014DEA8` (every frame) | stops the clip once the tutorial is over |
| `func_00108FA8` (end) | stops the clip |

The test reaches a battle with the field's own `func_001FB0E8` on a dungeon
map's first encounter, and the test build turns that into the first tutorial.
(Booting the battle program first, `PROGRAM_NUM = 1`, stays black.)

**Left out, on purpose:**

- **Retreat and taunt lines** (six, fixed-width strings in `BATTLE.BIN`): the
  game already speaks them. `func_001504E0` shows the string and streams a
  recorded line on channel 1; transcripts of those seven streams match the
  strings.
- **Magic names**: the game streams a line with each (`func_00156010`).
- **Special move names** (`move_call`): the name is drawn by the general
  banner routine `func_00142D68` (from `func_001564E8`), so it could be hooked,
  but the character shouts a sample from their loaded bank as the move runs.
  Those shouts are played by the move's own data, not through a call the mod
  can wrap, and are not on channel 1, so the mod cannot tell when one is
  sounding and a clip would talk over it. Transcripts of the banks' samples
  did not match any move name, so the shouts do not say them.

## Not verified

- Nothing has been run on a PS2 or in RetroArch's window, or listened to by a
  person; the checks are measurements of the emulator's output.
- Saving and loading with a clip playing (the mod keeps nothing in a save).
- The end of a battle and the return to the field, later tutorial battles (the
  second to fifth parts), and a battle the story starts itself.
- Events the story itself runs: self-advancing pages and recorded scenes were
  set off by the test.
