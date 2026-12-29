# The field program from 0x204A00 to its end

The module files of `src/field/` from `save` on, in address order.
`config/field.yaml` has the exact pieces.

| Addresses | File | What it does | Calls into |
| --- | --- | --- | --- |
| 204AE0–206718 | `save` | saving and loading: the memory card state machine, the save data built from the game state, the save screen rows |  |
| 206718–206850 | `field_pad` | reads the controllers once a frame |  |
| 206850–207450 | `field_ini` | the settings file read at start: start map, party, flags, money, items | `field_heap`, `field_read`, `field_state`, `model_draw` |
| 207450–207950 | `field_state` | state the whole field shares: scratch arena, state and error codes, script flags and variables, input lock, note log |  |
| 207950–2082E8 | `field_read` | retrying wrappers for the archive and directory library, the background read queue | `field_heap` |
| 2082E8–208DD0 | `field_heap` | the arenas and the field heap with its record of allocations | `field_matrix` |
| 208DD0–209678 | `mdl_pool` | the model pool: choosing a pool, allocating from it, laying it out | `field_matrix`, `chr_model` |
| 209678–209700 | `mdl_pool_clear` | empties the model pool (alone: built with the old assembler) | `chr_model` |
| 209700–209FE0 | `mdl_model` | character models in the pool: copying trees, cloning, finding nodes | `mdl_pool`, `chr_model` |
| 209FE0–20D4D0 | `party` | the party: placing and animating its models, loading their files, membership | `field_read`, `mdl_model`, `field_matrix`, `field_heap`, `field_tex`, `mdl_pool`, `chr_model`, `field_state`, `file_chunk` |
| 20D4D0–20E020 | `fld_obj` | the map's objects: models, textures, motions, drawing | `mdl_pool`, `chr_model`, `field_matrix`, `mdl_model`, `clip`, `mdl_pool_clear` |
| 20E020–20ED88 | `obj_res` | treasure models and the pool they are loaded into | `field_read`, `field_heap`, `field_tex`, `field_matrix`, `mdl_model`, `mdl_pool`, `file_chunk` |
| 20ED88–214270 | `camera` | the camera: its scripts, following, the player's turning, tilting and zooming, the matrices for the renderer | `field_matrix`, `field_state`, `chr_model` |
| 214270–2148C0 | `field_matrix` | matrix and vector maths on VU0, sine and square root helpers |  |
| 2148C0–215080 | `view_frustum` | which spheres and points are on screen | `field_matrix`, `dbg_draw` |
| 215080–217D08 | `chr_model` | character models: node placement and lights, motions, drawing a tree | `field_matrix`, `model_draw`, `point_light` |
| 217D08–21A548 | `point_light` | the map's lights, their changes with the time of day, lighting a model with those near it | `chr_model`, `field_matrix`, `part_tex`, `field_heap` |
| 21A548–21B190 | `model_draw` | drawing model chunks: modes, billboards, scrolling textures, triangle counts | `field_matrix`, `point_light`, `fog` |
| 21B190–21C228 | `shadow` | shadows on the ground under objects, the party and townspeople | `field_matrix`, `chr_model`, `clip`, `dbg_draw`, `point_light`, `view_frustum` |
| 21C228–21D020 | `clip` | model parts and chunks: hiding, finding strips and materials, bounds | `field_matrix` |
| 21D020–21EC18 | `part_tex` | textures swapped onto model parts (faces and the like), node matrices | `field_matrix`, `chr_model`, `node_matrix` |
| 21EC18–21EED8 | `node_matrix` | the matrix of one node of a model (alone: built with the old assembler) | `field_matrix`, `chr_model` |
| 21EED8–221788 | `backdrop` | map backgrounds drawn as large tiled pictures, two strip wipes | `field_read`, `field_matrix`, `field_tex`, `field_heap`, `file_chunk`, `fog` |
| 221788–2226B0 | `fog` | fog, screen fades and dimming, the screen saver | `field_matrix`, `field_state`, `wipe` |
| 2226B0–225498 | `rain` | rain and the ground it lands on, the lens flare | `field_heap`, `camera` |
| 225498–2263A8 | `sky` | loads a map's sky and draws it behind the scene | `field_read`, `field_matrix`, `field_tex`, `field_heap`, `file_chunk`, `fog` |
| 2263A8–228058 | `guest` | a guest character that follows the party | `field_matrix`, `chr_model`, `party` |
| 228058–229AF8 | `particle` | particle emitters and particles | `field_matrix`, `dbg_draw`, `field_state`, `fog` |
| 229AF8–22A930 | `wipe` | screen wipes between scenes | `field_heap`, `field_state` |
| 22A930–22E208 | `mini_game` | the pulling mini game: player against rival, gauges, sounds | `field_matrix`, `camera`, `chr_model`, `party`, `wipe` |
| 22E208–231A28 | `lane_game` | the lane mini game: a runner, targets, a hazard, the score | `field_matrix`, `chr_model`, `camera`, `fld_obj`, `party`, `point_light` |
| 231A28–233048 | `dbg_draw` | debug drawing of boxes, lines, spheres, cylinders and digits | `field_matrix`, `chr_model` |
| 233048–2333A0 | `file_chunk` | splits a chunked file and fixes up its pointers |  |
| 2333A0–234920 | `field_tex` | the loaded textures by map, loading, releasing and swapping them | `field_matrix`, `mdl_model`, `field_heap`, `field_state` |
| 234920–234978 | `gcc_dtors` | libgcc: static destructors |  |
| 234978–234A28 | `gcc_ctors` | libgcc: static constructors |  |
| 234A28–234A48 | `gcc_main` | libgcc: runs the constructors once | `gcc_ctors` |
| 234A48–235740 | `fp_double` | libgcc: double software floating point (src/lib/fp-bit.c) |  |
| 235740–236320 | `fp_float` | libgcc: float software floating point |  |
| 236320–236320 | `muldi3` | libgcc: 64-bit multiply |  |

"Calls into" lists only calls by name among these files; calls through the
slot tables and into the lower part of the program are not in it.

## Templated helpers

Several original source files begin with a `...TypeSize` function followed by
their own copy of the same vector helpers, named with the file's suffix
(`VecAddDirParty`, `VecAddDirCam` and so on), and some by copies of the model
node accessors (`Obj...`, `ChrObj...`) and light setters. The copies are written
once each way in natural C and repeated per file; this is what places the file
boundaries above.

## Shared structures

`include/field_parts.h` has what the templated helpers use and
`include/field_mdlpool.h` the model pool. `point_light.c` has one light
structure for the map's table and one for the view's list. Elsewhere files still
carry several local views of one object, and casts where two of them disagree
about a global (`camera.c`, `rain.c`, `party.c`).
