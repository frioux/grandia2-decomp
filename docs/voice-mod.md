# The voice mod

`src/mod/field/voice.c` (`MOD_VOICE`) plays a clip for each text box page of
the field program that has no recorded voice of its own. The clips and their
index are one file on the disc, `VOICE.PAK`, built by
`tools/voice/pack_build.py`.

## Building

On the build machine (from elsewhere, prefix `tools/remote.sh --host`), after
`make check`:

```sh
make voice-iso                              # iso/grandia2-voice.iso
make voice-iso PACKFLAGS="--standin 500"    # recorded lines on 500 boxes
make voice-pack                             # only <voice>/pack/VOICE.PAK
make voice-test                             # hear it in the emulator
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

Hooks (`tools/mod_build.py`):

| Call | What the mod adds |
| --- | --- |
| `MsgLayout` | looks the page up and starts its clip |
| `MsgTick` | stops the clip when the player dismisses the page, or the box is gone |
| `MsgClose` | stops the clip |

A page that advances by itself does not stop its clip: it goes on until
another clip starts or the box closes. The game is never made to wait for a
clip.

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

**Reading the pack.** The file is found by name (`fsFind`) the first time, and
a map's index is read (`fsReadPart`, blocking: the header and one to four
sectors) at the first page shown on that map. If the pack is missing or is not
one, the mod does nothing.

**Memory.** The mod is 13.9 KB above the field program's `.bss` (25 KB free
there), 12 KB of it the buffer for one map's index.

## Testing

`make voice-test` (`tools/mod_voice_test.py`) records what the emulator plays
(`tools/boot_test.py --audio`: an ALSA "file" device private to the run, no
sound server). It checks that a re-encoded recorded line and three tone
sequences are each heard (correlation 0.55 to 0.9 over the music; at most 0.1
without the mod), start in step with their pages, stop when their pages are
dismissed, and that the game runs as usual with the mod and no pack. The times
between clips agree with the game's frame counter to within 0.25 s.

`MOD_VOICE_TEST` adds what the test needs: a message id to open, written from
outside, and a ring of the offsets laid out. `boot_test.py`'s `peek`, `poke`
and `awaitmem` steps read and write the emulated memory.

Each emulator run pauses the generation job while it lasts, and for about two
minutes after.

Tried once at full size: a pack with a clip for every one of the 15646 boxes
(183 maps, 658 MB of short recorded lines) builds, goes on the disc (1.9 GB
image) and plays in the start map. Encoding is the slow step, at about 10
times real time per core: for a full generated set (about a day of audio)
expect tens of minutes with the default of half the cores (`--jobs`).

## Battle

Not voiced. The generation also makes clips for tutorial boxes, six retreat
and taunt lines and the party's move names; `pack_build.py` leaves them out.
To add them:

- **Find where the text is shown.** The six lines are fixed-width strings near
  0x16BA00 in `BATTLE.BIN` with no pointers to them; the tutorial is a command
  stream in `BTL/SYS.AFS:15`. Neither display routine has been found.
- **A copy of the player in `src/mod/battle/`**, with the pack header listing a
  pseudo-map for battle text and keys made from the line's index. Battle
  streams use handles 125 and 126 (`docs/battle-voice.md`).
- **Move names** are probably spoken by the game already (`func_00156010`
  streams a line with a move); that should be checked before adding any.

## Not verified

- Nothing has been run on a PS2, or listened to by a person; the checks are
  measurements of the emulator's output.
- Event boxes, pages that advance by themselves, choices and runtime-made
  messages were not exercised.
- Yielding to the game's own voice, and what a clip does across a battle or a
  map change, rest on reading the driver.
- The hitch from the blocking index read on a real drive.
