# The field program: `BIN/FIELD.BIN`

The field is exploring: maps, the party and monsters on them, events and
dialogue. This describes the modules from `0x1D8F60` to `0x204A00`, a file
each in `src/field/`; `config/field.yaml` has the exact pieces and
`docs/overlays.md` how the programs hand over to one another. A module's name
says what it does, not what its original source file was called.

## How the files were told apart

Each original source file starts with its own copies of the small helpers it
uses: a `XxxTypeSize`, vector arithmetic and object or light accessors, all
with a module suffix (`VecAddOcc`, `VecAddMoveCmd`, `VecAddState`). A new run
of them marks a new file. Where a function only matches under a file-level
pragma, it has a module of its own.

## Characters on the map

| Module | Addresses | What it does |
| --- | --- | --- |
| `chr_tenant_op` | 1D8F60-1D9AA8 | the script operations on a tenant (a monster or person living on the map): appear, hide, turn, senses, flags |
| `chr_tenant_move` | 1D9AA8-1DA3B0 | moving a tenant towards a point, turning to the player, walking up to talk |
| `chr_head_icons` | 1DA3B0-1DAA18 | the icons drawn over characters' heads |
| `chr_tenant_ai` | 1DAA18-1DB7F8 | tenants' senses, the areas they keep to, and their sounds |

## Collision and areas

| Module | Addresses | What it does |
| --- | --- | --- |
| `map_wall` | 1DB7F8-1DB8F8 | the list of extra walls |
| `map_coll` | 1DB8F8-1DDDC8 | the grid of map polygons: filling it, finding the polygons near a figure, sliding along walls, ground height, `MapCollMove` |
| `map_coll_resolve` | 1DDF58-1DE358 | pushing a figure out of the polygons it overlaps |
| `map_coll_poly` | 1DE580-1DF850 | the geometry tests against one polygon, map borders and hit areas |
| `map_coll_hta` | 1DFE78-1E0488 | hit areas against cylinders and capsules |
| `evt_area` | 1E0488-1E2158 | event areas (boxes, cylinders, capsules): testing who is inside and reporting it |
| `map_path` | 1E4898-1E60D8 | paths: splines and straight pieces resampled into steps |

`MapBorderSlide`, `MapCollSlideChrs` and `MapHtaHitBox`, between these, are
still assembly (`parked/field/` has the near misses).

## Occasion objects

"OCC" objects are the map's working parts: doors, switches, moving floors,
traps (`include/field_occ.h`). Each has a kind (`OCC_KIND_*`), which picks its
handlers from six tables indexed by kind (begin, end, and a first frame and
each later frame, forwards and backwards), and that kind's parameters, a
member of `OccParams`.

An object sleeps until the event area it names (or its condition) wakes it.
`OccUpdate` then takes it through `OCC_STATE_*`: the condition is checked, it
waits `startDelay`, then `delay`, runs forward for as long as its `timer` is
set, and then either ends, starts over (`OCC_FLAG_LOOPS`) or waits `backDelay`
and runs backwards (`OCC_FLAG_TWO_WAY`). `occ_convert` unpacks the map's
records, which hold the same things kind by kind.

| Module | Addresses | What it does |
| --- | --- | --- |
| `occ` | 1E2158-1E4898 | allocating and finding the objects, their update, calls between them |
| `occ_op_object` | 1E60D8-1E7A70 | the handlers' copies of the vector helpers, and setting and reading places, angles, sizes and motions of objects, characters, event areas and lights |
| `occ_op_move` | 1E7A70-1E9178 | handlers: moving things, changing map, showing a message |
| `occ_op_turn` | 1E9178-1EAD08 | handlers: rotating and scaling |
| `occ_op_switch` | 1EAD08-1EC168 | handler: switches |
| `occ_op_anim` | 1EC168-1ED008 | handlers: fading a character or the lens flare, motions, flipping through parts |
| `occ_op_path` | 1ED008-1ED508 | handlers: following a path |
| `occ_op_part_pair`, `..._back_start`, `..._back` | 1ED508-1EDB40 | handlers: two parts moving together |
| `occ_op_trap` | 1EDB40-1EF830 | handlers: traps, hiding by camera angle, camera scripts, shaking, sounds, draw radius and visibility, character flags, ladders, sending characters somewhere |
| `occ_op_env` | 1EF830-1F0638 | handlers: fog and screen fades, texture animation, lights, scrolling textures, hanging a model on another |
| `occ_op_state` | 1F0638-1F0B78 | handlers: flags, input lock, mini games and the fog's return, movies, background pictures |
| `occ_op_effect` | 1F0B78-1F1600 | handlers: pulsing, collapsing parts, wipes, rain |
| `occ_op_timed` | 1F1600-1F1F00 | handlers: timed motions, character flags, lens flares |
| `occ_op_math` | 1F1F00-1F2408 | a tween's point, easing, angle wrapping, flags over a part tree, random spread |
| `occs` | 1F2408-1F3510 | the second kind of object: conditions on event flags and areas that wake lists of commands |
| `fld_math` | 1F3510-1F3AE8 | yaw between points |

A handler comes as `...ForwardStart`, `...Forward` and, where it can run in
reverse, `...BackwardStart`, `...Backward`.

## Treasure, move commands and contact

| Module | Addresses | What it does |
| --- | --- | --- |
| `fld_treasure` | 1F3AE8-1F42A8 | treasure boxes: the list, opening, restoring the opened ones |
| `fld_move_cmd` | 1F42A8-1F5AF0 | move commands: queued versions of the operations in `occ_op_object` |
| `fld_contact` | 1F5AF0-1F6940 | touching a monster (which starts a battle and decides who is surprised), talking, using a treasure switch |
| `fld_move_cmd_update` | 1F6940-1F7F28 | the command pool and running the commands each frame |

## Loading a map

| Module | Addresses | What it does |
| --- | --- | --- |
| `map_load` | 1FD858-200348 | reading a map's files (kept and cached ones too), filling the model pools and tracks from their chunks |
| `map_setup` | 200550-200968 | setting up everything a loaded map holds |
| `light_load` | 200968-200D30 | the point lights, from their records, attached to a character or object part |
| `map_model_place` | 200D30-200F88 | the map's models, added to the objects and the polygon grid |
| `map_entrance_load` | 200F88-201170 | the entrances |
| `occ_convert` | 201170-201FE8 | converting the map's occasion records into the form `occ` works with |
| `occs_load` | 201FE8-2020F8 | the condition-and-command objects |
| `evt_area_load` | 2020F8-2026D0 | the event areas |
| `chr_tenant_load` | 2026D0-202C58 | the tenants' areas, tracks, flags and models |
| `chr_tenant_setup` | 202F70-203138 | the tenants themselves |
| `map_wall_build` | 203138-2033F8 | the extra walls |
| `fld_treasure_place` | 2033F8-203778 | the treasure boxes and their models |
| `snd_emitter_load` | 203778-203AD8 | the sound emitters |
| `particle_load` | 203AD8-203F50 | particle emitters and particles |
| `cam_config_load` | 203F50-2041E0 | camera settings, sound distance and footstep sounds |
| `map_entrance` | 2041E0-2042E0 | the list of entrances and finding one |

`MdlFileLoadTables` (200348) and `ChrTenantSetupRecord` (202C58) are still
assembly.

## The memory card

| Module | Addresses | What it does |
| --- | --- | --- |
| `mc` | 2042E0-204A00 | the card library: operations, their callbacks and result texts, drawing the save screen's text |

## The program itself

| Module | Addresses | What it does |
| --- | --- | --- |
| `snd_cue` | 1F7F28-1F80E0 | sounds played at points of a motion |
| `field_main` | 1F80E0-1F84D8 | `FieldMain`'s frame loop, soft reset, shutdown, fatal error |
| `field_boot` | 1F84D8-1F95E8 | memory layout, directories, the Ninja library, common files |
| `field_state` | 1F95E8-1FADA8 | the field's states: playing a frame, changing map, drawing |
| `field_battle` | 1FADA8-1FBF90 | filling in the battle's parameters, loading `BATTLE.BIN`, running it and applying the result; running the other programs |
| `field_transition` | 1FBF90-1FC7B0 | the screen transition into a battle |
| `field_map` | 1FC7B0-1FD858 | the map list, camera settings, a memory arena, requesting and loading maps |

## How they call each other

`FieldMain` (`field_main`) boots through `field_boot`, then calls
`FieldFrameTick` in `field_state` once a frame. Playing a frame there runs
`occs` and `occ`, the event areas, the move commands, treasure and
`fld_contact`, then draws. `fld_contact` calls `field_battle` when a monster is
touched. The `occ_op_*` handlers are reached from `occ` through its tables;
they act on the map through `occ_op_object`, or queue the same work through
`fld_move_cmd_update`. `field_map` rebuilds the walls and the polygon grid
(`map_wall`, `map_coll`) and the treasure list when the map changes.
