# Loading a map

What `FIELD.BIN` does between a script asking for another map and the first
frame of it. **matched** means the C is in the tree and rebuilds the disc's
bytes; **read** means read from the disassembly only. Nothing here has been
checked in a running game.

## Map numbers

A map is a 16-bit number. Its files are one archive, named after the number as
four hex digits (`FieldMapName`) and the extension at 0x2446D8 (matched). The
high byte groups maps into areas: changing it reloads extra data.

| Address | Name | What |
| --- | --- | --- |
| 0x239828 | `gFieldMap` | the map in play |
| 0x239494 | `gFieldMapRequest` | the map asked for |
| 0x23949C | `gFieldEntry` | where to enter it, -1 for none |
| 0x2394A0 | `gFieldAreaChanged` | the high byte differs |
| 0x2394A4 | `gFieldMapReload` | the number differs, so files are read |
| 0x2394A8 | `gFieldLoadStep` | step of `FieldMapLoadTick` |
| 0x239530 | `gFieldMapStep` | step of `FieldMapLoad` |
| 0x239490 | `gFieldMapList` | a count, then the numbers of the maps on the disc |

## The sequence

1. **Request**: `FieldMapRequest(map, entry)` 0x1FD150 (matched). It sets the
   variables above and returns. A number with no archive is refused
   (`func_001FD7D8`).
2. **Transition**: `FieldMapRequest` also sets the field's state, and the
   frame tick runs one of two state machines, once a frame (both matched, in
   `src/field/1F9C38.c`):
   - state 1, `FieldStateMapChange` 0x1F9E48, step in 0x239428: maps outside
     0x1000 to 0x1FFF, at start-up and between maps alike;
   - state 5, `FieldStateMapChange1000` 0x1FA178, step in 0x239434: maps 0x1000
     to 0x1FFF.

   Step 0 sets game flag 0x8C5's value to 0 and starts a fade (state 5 also
   calls `FieldMapUnload` here). Step 1 waits ten frames, then stops all sounds
   (`SndReleaseAll`), calls `FieldMapUnload` once, and calls `FieldMapLoadTick`
   every frame until it returns 1.
3. **Unload**: `FieldMapUnload` 0x1FD208 (matched) resets the field's
   subsystems. When files are going to be read it also empties the map arena
   (`func_001FCF30`) and frees two blocks of the old map (`func_001FF168`).
4. **Load**: `FieldMapLoadTick` 0x1FD2F8 (matched):
   - step 0 falls into step 1;
   - step 1 calls `FieldMapLoad(gFieldMapRequest)` each frame until it returns
     1 (skipped when the number did not change);
   - step 2, when the area changed, calls `SndLoadGroupBank(map & 0xFF00)`;
   - step 3 calls `MsgMapReset` (clears the script variables of the map),
     sets `gFieldMap` and returns 1.
5. **Start**: the later steps of the transition (matched).

| step | state 1 (`FieldStateMapChange`) | state 5 (`FieldStateMapChange1000`) |
|---|---|---|
| 2 | requests message 0x1000 of the new map | the same |
| 3 | `MsgTick` until that message ends, then `MsgRunBuiltin` | `MsgTick` until it ends, then waits for `MenuLoadResources` |
| 4 | `MsgTick` until the built-in message ends | requests message 0x1001 |
| 5 | waits for `func_00225B28` | waits for `func_001C58C0` (the screen's own loading), then state 6 |
| 6 | waits for `func_0021FC10` | |
| 7 | waits for `MenuLoadResources` (party data) | |
| 8 | requests message 0x1001 | |
| 9 | places the player at `gFieldEntry` (`FieldPlaceAtEntry`), requests message 0xE000, clears the program argument, enters state 2 and fades in | |

Messages 0x1000 and 0x1001 are therefore the map's entry scripts, run before
the player is placed; 0x1000 runs to its end while the screen is still faded.

A script asks for a map with code 0x10 (`func_001E42A8`): with first operand 0
it calls `FieldMapRequest` directly; otherwise it stores the destination in a
map object (a door), which changes map when it has done its part.

## `FieldMapLoad` (0x1FF450, matched)

One step a frame, returning 1 when done. Reads are asynchronous:
`FieldReadStart(partition, entry, alloc)` queues one, and `FieldReadState`
returns 2 when it has arrived. An entry starting with `L62C` is unpacked
(`0x103E30`, the main executable's 0x251D88); its unpacked size is the third
word.

| Step | What |
| --- | --- |
| 0 | makes the maps' directory current and opens the archive as AFS partition 0x81, with room for 9 entries; on failure tries again 30 frames later; falls into step 1 |
| 1 | queues entries 0, 5, 1, 2, 3, 4, 6, in that order (entry 1 is not read when a kept copy serves, see below) |
| 2 | entry 0, the **data block**: unpacked into the map arena, `gFieldMapData` 0x24730C |
| 3 | entry 5: handed to `func_00234088`, then freed |
| 4 | entry 1: into the arena (0x239504) |
| 5 | entry 2: into the arena (0x2394FC) |
| 6 | entry 3: kept on the heap (0x239508), its chunks set up (`func_002000E0`) |
| 7 | entry 4: kept on the heap (0x239500), likewise |
| 8 | entry 6: handed to `func_0019CAB0`, then freed; falls into step 9 |
| 9 | `FieldMapSetup()` |

**Entry 1 is kept for the previous map.** Before reading a new one,
`func_001FF060` copies the old map's into a 1 MB heap buffer and records the
number (`gFieldCacheMap`). If the next map asked for is that one, step 4 swaps
the two copies instead of reading.

## The data block and `FieldMapSetup` (0x200550, matched)

The block starts with a header of counts and offsets from its start, one pair
per subsystem (`MapHeader` in `include/field_map.h`). Word 1 is a version
(`gFieldMapVersion`); some sections are only used from version 0x38F. Words
0xF0 to 0x100 are passed along with entries 1, 3, 2, 4 and 5 as their sizes
(inferred from that use).

`FieldMapSetup` hands each section to its subsystem, in this order of offsets:
0x1C, 0x0C, 0x3C, 0x44, 0x4C, 0x74, 0x2C, 0x34, 0x24, 0x64 and 0x5C, 0x6C,
**0x7C: the messages (`MsgSetMapData`)**, 0xA4, 0xBC, 0xAC, 0x9C, 0x54, 0xE4,
0xDC, 0xC4, 0xCC; then it keeps pointers to 0x84, 0x8C and 0x94. What most of
the sections hold is not worked out.

## Where to hook per-map loading

**After `FieldMapLoadTick` returns 1.** Hook the function (its two callers are
`FieldStateMapChange` and `FieldStateMapChange1000`), call the original, and act when it
returns 1:

- `gFieldMap` is the new map;
- the archive's entries are in memory and `FieldMapSetup` has run, so the
  map's messages are bound;
- no message of the new map has been requested yet, and no frame of it has
  been run by the transition.

It also returns 1 when the number did not change (nothing was read), so compare
with the number you last loaded for. To read an index over several frames,
keep returning 0 from the hook until it has arrived: the transition calls
again next frame.

Memory: `FieldArenaAlloc(size)` 0x1FCF80 (32-byte aligned) lasts until the next
map is read, and returns 0 when the arena is full (it also reports an error,
`func_00207768`). `FieldHeapAlloc` / `FieldHeapFree` are the heap.

`MsgSetMapData` is an earlier point (step 9 of the load): the messages are in
memory, but `gFieldMap` still holds the old number (use `gFieldMapRequest`),
and it is not called when the number did not change.
