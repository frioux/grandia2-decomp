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

## The menus and what goes with them

From `0x1AE230` to `0x1D8F60`: the field menu's pages and drawing, shops, the
area map, items and members' figures, then the party and tenants as they move.
The pieces not listed are still grouped by address or still assembly.

| Module | Addresses | What it does |
| --- | --- | --- |
| `menu_skill_page` | 1AE230-1AF0A8 | menu: the skill page |
| `menu_equip_page` | 1AF0A8-1B0548 | menu: the equipment page |
| `menu_status_page` | 1B0548-1B1288 | menu: the status page |
| `menu_upgrade_page` | 1B1288-1B2CB8 | menu: the page that raises skill and magic levels |
| `menu_set_skill_page` | 1B2CB8-1B40B0 | menu: the page for setting special skills |
| `menu_tactics_page` | 1B40B0-1B49E8 | menu: the tactics page |
| `menu_options_page` | 1B49E8-1B52A0 | menu: the options page, the play time and faces shared by pages |
| `menu_card_page` | 1B52A0-1B6FB0 | menu: the memory card page and its windows, and drawing whichever page is shown |
| `field_compass` | 1B6FB0-1B7E90 | the compass, which points at the chosen one of the map's places, and number digits |
| `evt_msg_tiles` | 1B7E90-1B89F8 | the grid of tiles the frames of event messages are drawn from |
| `menu_common` | 1B89F8-1B97F0 | what the menu pages share: background, description, totals, help, portraits and faces |
| `menu_figures` | 1B97F0-1B9E58 | a member's figures and ailments, as the menu pages show them |
| `menu_rows` | 1BA118-1BB458 | the rows of the menu's lists: items, skills, slots and equipment |
| `menu_marks` | 1BB458-1BC3B0 | cursors, arrows, icons, highlight bars and boxes of the menus |
| `menu_load` | 1BC3B0-1BD380 | loading the menu's resources, applying what it changed, and the party set up for testing |
| `menu_panels` | 1BD380-1BD798 | the member panels beside the menu pages: showing and moving them |
| `menu_scaled` | 1BDD68-1BF028 | drawing in the menu's own scale: shapes, sprites, numbers and colours |
| `menu_window` | 1BF028-1BFE08 | the menu's windows: adding, drawing and sliding them |
| `menu_window_2` | 1C0000-1C01C8 | sliding the menu's windows in and out |
| `menu_wheel` | 1C01C8-1C1398 | the menu's wheel of pages and the tutorial that drives it |
| `shop` | 1C1398-1C3388 | the shops: opening and closing one, its input, its lists and its text |
| `shop_windows` | 1C3388-1C39D8 | shop: the windows of each page and the member cards |
| `shop_pages` | 1C3DC0-1C55C8 | shop: drawing its pages |
| `shop_trade` | 1C55C8-1C58C0 | shop: drawing the sell pages, and buying and selling |
| `area_map` | 1C6040-1C6DE8 | the area map: its input, marker and drawing |
| `item_use` | 1C6DE8-1C8878 | using items and skills from the menu, and applying what the menu changed |
| `member_equip` | 1C8878-1C9B80 | what a member wears, and working out the figures that come of it |
| `skill_book` | 1C9B80-1CA240 | skill books, the levels of skills and magic, and what worn items take off their cost |
| `party_move` | 1CA240-1CEE68 | the party on the map: its own light, vector and node helpers, then moving, ladders and member models |
| `chr_trail` | 1CEE68-1CF8A8 | the trail of places the leader has been, which the others follow |
| `area_trigger` | 1CF8A8-1D22F0 | area triggers: the boxes that start events, with this file's helpers |
| `chr_tenant_pool` | 1D22F0-1D57E8 | tenants as a set: their pools, lights, updates, drawing and frame lists |
| `chr_tenant_ai_op` | 1D57E8-1D8F60 | tenants' AI and the walking commands of their scripts |

## Characters on the map

| Module | Addresses | What it does |
| --- | --- | --- |
| `chr_tenant_op` | 1D8F60-1D9AA8 | the script operations on a tenant (a monster or person living on the map): senses, appearing and disappearing, turning, an icon, a fidget, flags, sounds, starting objects |
| `chr_tenant_move` | 1D9AA8-1DA3B0 | moving a tenant towards a point, turning to the player, walking up to talk |
| `chr_head_icons` | 1DA3B0-1DAA18 | the icons drawn over characters' heads |
| `chr_tenant_ai` | 1DAA18-1DB7F8 | tenants' senses, the areas they keep to, and their sounds |

## Collision and areas

| Module | Addresses | What it does |
| --- | --- | --- |
| `map_wall` | 1DB7F8-1DB8F8 | the list of extra walls (`MapWall`: chains and circles) |
| `map_coll` | 1DB8F8-1DDDC8 | the grid of model nodes by place, gathering the triangles, walls and event areas near a move, ground height, `MapCollMove` (`include/field_mappoly.h`, `field_mapwall.h`) |
| `map_coll_resolve` | 1DDF58-1DE358 | changing a move for the polygons it gathered: walls slide, floors and steps set the height |
| `map_coll_poly` | 1DE580-1DF850 | the geometry tests against one polygon, border sides, round walls and hit areas |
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
| `fld_math` | 1F3510-1F3AE8 | turning a vector about Y, the heading from one place to another, and between a direction and its pitch and heading |

A handler comes as `...ForwardStart`, `...Forward` and, where it can run in
reverse, `...BackwardStart`, `...Backward`.

## Treasure, move commands and contact

| Module | Addresses | What it does |
| --- | --- | --- |
| `fld_treasure` | 1F3AE8-1F42A8 | treasure: the list, the boxes' idle movement, taking them, restoring the opened ones |
| `fld_move_cmd` | 1F42A8-1F5AF0 | the move commands' copies of the vector and object helpers, and setting up the command pool |
| `fld_contact` | 1F5AF0-1F6940 | touching a monster (which starts a battle and decides who is surprised), talking, using a treasure switch |
| `fld_move_cmd_update` | 1F6940-1F7F28 | allocating, queueing and running commands: moving a character, the screen fade, the party, the camera, a model's colour (`include/field_movecmd.h`) |

## Loading a map

| Module | Addresses | What it does |
| --- | --- | --- |
| `map_load` | 1FD858-200348 | reading a map's files (kept and cached ones too), filling the model pools and the models' motion lists from their chunks |
| `mdl_file_load` | 200348-200550 | taking a map file's motions into the models they belong to |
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
| `particle_load` | 203AD8-203F50 | reading the map's particle emitters and winds |
| `cam_config_load` | 203F50-2041E0 | the map's `MapConfig` (camera, battle settings), sound distance and footstep sounds |
| `map_entrance` | 2041E0-2042E0 | the list of entrances and finding one |

`ChrTenantSetupRecord` (202C58) is still assembly.

## The memory card

| Module | Addresses | What it does |
| --- | --- | --- |
| `mc` | 2042E0-204A00 | the card library: operations, their callbacks and result texts, drawing the save screen's text |

## The program itself

| Module | Addresses | What it does |
| --- | --- | --- |
| `snd_cue` | 1F7F28-1F80E0 | the cue lists of a model's motion: finding one and playing it (sounds, waking objects) |
| `field_main` | 1F80E0-1F84D8 | `FieldMain`'s frame loop, soft reset, shutdown, fatal error |
| `field_boot` | 1F84D8-1F95E8 | memory layout, directories, the Ninja library, common files, the boot state's steps and shutting the field down |
| `field_state` | 1F95E8-1FADA8 | the field's states: playing a frame, changing map, drawing; its copies of the light setters |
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

## The first quarter: 0x178000 to 0x1AE230

Start-up, the debug menu, messages and text, sound, and the field menu.

| Addresses | File | What it does |
| --- | --- | --- |
| 178040–1781D8 | `debug_test_mode` | the debug menu's test mode page |
| 1781D8–178DD0 | `debug_light_test` | a light circling the leader |
| 178DD0–179D28 | `debug_menu` | the debug menus |
| 179D28–17B0D8 | `debug_camera_page` | the camera page |
| 17B0D8–17BA88 | `debug_perf_page`, `debug_program_page` | performance; calling up the other programs |
| 17C798–17CC48 | `debug_disp_page` | switches for what is drawn |
| 17CC48–17ED68 | `debug_system_pages` | disc, effects, party, errors, the Ninja library's menu, frame times |
| 17ED68–181510 | `debug_light_page`, `debug_sound_page` | editing lights; sounds |
| 181510–183CB0 | `debug_display_page`, `debug_object_page`, `debug_memory_pages` | display modes, objects, hit areas and memory |
| 183CB0–185F28 | `debug_file_mode_page`, `debug_scenario_page`, `debug_message_pages`, `debug_motion_page` | files, scenarios, messages and event flags, motions |
| 186528–188FE0 | `debug_member_pages`, `debug_peripheral_page` | the object manager, windows, saved totals and members; controllers |
| 188FE0–18B6D0 | `debug_obj_funcs`, `debug_occ_pages` | the occasion object pages |
| 18B6D0–18CE18 | `debug_border_page`, `debug_character_page`, `debug_texture_page`, `debug_bg_page` | borders, walls, textures, backgrounds |
| 18CE18–18E9D0 | `debug_cam_script_page`, `debug_cam_script_text` | camera scripts: the page, and their commands as text |
| 18E9D0–191048 | `debug_effect_pages`, `debug_particle_page`, `debug_icon_page` | effects, particles, icons |
| 191048–192690 | `msg_reset`, `msg_tick`, `msg_script_vars` | resetting messages; their frame; script variables, flags, items and money |
| 192690–194118 | `msg_portrait`, `msg_box`, `msg_update` | portraits and message boxes |
| 194118–197378 | `msg_layout`, `msg_codes`, `msg_script` | laying out a message, the codes in it, running scripts |
| 198EF8–1990D0 | `msg_skip` | skipping the rest of a page |
| 1990D0–19BC38 | `party_pick` | picking a party member |
| 19BC38–19DE98 | `snd_manager`, `snd_emitter`, `snd_volume` | the sound manager, emitters in the world, volume |
| 19DE98–19E888 | `snd_control` | stopping, saving, looping and fading sounds |
| 19E888–1A0548 | `text_draw`, `text_render` | the text buffers; rendering strings into a box |
| 1A0548–1A14E8 | `msg_prompts`, `font_glyph` | button prompts; drawing a glyph |
| 1A14E8–1A3F60 | `menu_open`, `menu_free`, `menu_textures` | opening and closing the menu, its textures and labels |
| 1A3F60–1A58D8 | `menu_lists`, `menu_member_draw`, `menu_set_skill_column`, `menu_help` | item lists and a member's equipment and skills |
| 1A58D8–1AAC68 | `menu_input`, `menu_card_input` | input for every page; memory card and tutorial pages |
| 1AAC68–1AE230 | `menu_update`, `menu_text`, `menu_top_draw`, `menu_item_draw` | the menu's frame, page text, drawing the top and item pages |

Still in assembly: the two hand-written entry stubs (178000),
`DebugMapJumpPage` (17BA88), `DebugSoundEmittersDraw` (185F28),
`MsgRunCommands` (197378) and `SndEmitterTrackPosition` (19CCE0).

The debug menu (`debug_menu`) calls the pages. A message script
(`msg_script`, `MsgRunCommands`) opens a box (`msg_box`, `msg_layout`,
`msg_codes`), which draws through `text_draw` and `text_render`. The menu is
opened by `menu_open`, run each frame by `menu_update`, which takes input
(`menu_input`, `menu_card_input`) and draws through the `menu_*_draw` files and
`menu_lists`.

Several files are alone because a pragma covers a whole file (`debug_menu`,
`debug_object_page` and `menu_top_draw` need the old assembler; `snd_volume`,
`menu_free` and `menu_set_skill_column` are built without the first scheduling
pass), because the disc has the same string twice (the border and character
pages), because strings of tables that stay on the disc lie between their
`.rodata` (`msg_update`), or because a caller sees another signature than the
definition (the camera script page and its text).

## From 0x204A00 to the end

The module files of `src/field/` from `save` on, in address order.
`config/field.yaml` has the exact pieces.

| Addresses | File | What it does | Calls into |
| --- | --- | --- | --- |
| 204AE0–206718 | `save` | saving and loading: the memory card state machine, the save data built from the game state, the save screen rows |  |
| 206718–206850 | `field_pad` | reads the controllers once a frame |  |
| 206850–207450 | `field_ini` | the settings file read at start: start map, party, flags, money, items | `field_heap`, `field_read`, `field_vars`, `model_draw` |
| 207450–207950 | `field_vars` | state the whole field shares: state and error codes, script flags and variables, input lock, note log |  |
| 207950–2082E8 | `field_read` | retrying wrappers for the archive and directory library, the background read queue | `field_heap` |
| 2082E8–208DD0 | `field_heap` | the static arenas (never freed) and the field heap with its record of allocations | `field_matrix` |
| 208DD0–209678 | `mdl_pool` | the model pool: choosing a pool, allocating from it, laying it out | `field_matrix`, `chr_model` |
| 209678–209700 | `mdl_pool_clear` | empties a model pool (alone: built with the old assembler) | `chr_model` |
| 209700–209FE0 | `mdl_model` | character models in the pool: copying trees, cloning, finding nodes | `mdl_pool`, `chr_model` |
| 209FE0–20D4D0 | `party` | the party: placing and animating its models, loading their files, membership | `field_read`, `mdl_model`, `field_matrix`, `field_heap`, `field_tex`, `mdl_pool`, `chr_model`, `field_vars`, `file_chunk` |
| 20D4D0–20E020 | `fld_obj` | the map's objects: models, textures, motions, drawing | `mdl_pool`, `chr_model`, `field_matrix`, `mdl_model`, `clip`, `mdl_pool_clear` |
| 20E020–20ED88 | `obj_res` | treasure models and the pool they are loaded into | `field_read`, `field_heap`, `field_tex`, `field_matrix`, `mdl_model`, `mdl_pool`, `file_chunk` |
| 20ED88–214270 | `camera` | the camera: its scripts, following, the player's turning, tilting and zooming, the matrices for the renderer | `field_matrix`, `field_vars`, `chr_model` |
| 214270–2148C0 | `field_matrix` | the matrix functions the program adds to the Ninja library's, sine and square root helpers; some only print that they are missing |  |
| 2148C0–215080 | `view_frustum` | which spheres and points are on screen | `field_matrix`, `dbg_draw` |
| 215080–217D08 | `chr_model` | character models: node placement and lights, motions, drawing a tree | `field_matrix`, `model_draw`, `point_light` |
| 217D08–21A548 | `point_light` | the map's lights, their changes with the time of day, lighting a model with those near it | `chr_model`, `field_matrix`, `part_tex`, `field_heap` |
| 21A548–21B190 | `model_draw` | drawing model chunks: modes, billboards, scrolling textures, triangle counts | `field_matrix`, `point_light`, `fog` |
| 21B190–21C228 | `shadow` | shadows on the ground under objects, the party and townspeople | `field_matrix`, `chr_model`, `clip`, `dbg_draw`, `point_light`, `view_frustum` |
| 21C228–21D020 | `clip` | model parts and chunks: hiding, finding strips and materials, bounds | `field_matrix` |
| 21D020–21EC18 | `part_tex` | models attached to parts of other models (a thing in a hand): a table of the parts in use and their matrices | `field_matrix`, `chr_model`, `node_matrix` |
| 21EC18–21EED8 | `node_matrix` | the matrix of one node of a model (alone: built with the old assembler) | `field_matrix`, `chr_model` |
| 21EED8–221788 | `backdrop` | pictures behind a map, in eight sizes, each cut into the textures it needs | `field_read`, `field_matrix`, `field_tex`, `field_heap`, `file_chunk`, `fog` |
| 221788–2226B0 | `fog` | fog, screen fades and dimming, the screen saver | `field_matrix`, `field_vars`, `wipe` |
| 2226B0–225498 | `rain` | rain (drops, and splashes on the model triangles near the camera), the lens flare | `field_heap`, `camera`, `field_matrix` |
| 225498–2263A8 | `sky` | loads a map's sky and draws it behind the scene | `field_read`, `field_matrix`, `field_tex`, `field_heap`, `file_chunk`, `fog` |
| 2263A8–228058 | `guest` | the bird that goes with the party: landing on the leader and taking off | `field_matrix`, `chr_model`, `party` |
| 228058–229AF8 | `particle` | particle emitters, the winds that blow on them, drawing the particles | `field_matrix`, `dbg_draw`, `field_vars`, `fog` |
| 229AF8–22A930 | `wipe` | screen wipes between scenes | `field_heap`, `field_vars` |
| 22A930–22E208 | `mini_game` | the arm wrestling mini game: player against rival, gauges, sounds | `field_matrix`, `camera`, `chr_model`, `party`, `wipe` |
| 22E208–231A28 | `lane_game` | the lane mini game: a runner, targets, a thing that falls on the runner, the score | `field_matrix`, `chr_model`, `camera`, `fld_obj`, `party`, `point_light` |
| 231A28–233048 | `dbg_draw` | debug drawing of boxes, lines, spheres, cylinders and digits | `field_matrix`, `chr_model` |
| 233048–2333A0 | `file_chunk` | splits a chunked file and fixes up its pointers |  |
| 2333A0–234920 | `field_tex` | the loaded textures by map, loading, releasing and swapping them | `field_matrix`, `mdl_model`, `field_heap`, `field_vars` |
| 234920–234978 | `gcc_dtors` | libgcc: static destructors |  |
| 234978–234A28 | `gcc_ctors` | libgcc: static constructors |  |
| 234A28–234A48 | `gcc_main` | libgcc: runs the constructors once | `gcc_ctors` |
| 234A48–235740 | `fp_double` | libgcc: double software floating point (src/lib/fp-bit.c) |  |
| 235740–236320 | `fp_float` | libgcc: float software floating point |  |
| 236320–236320 | `muldi3` | libgcc: 64-bit multiply |  |

"Calls into" lists only calls by name among these files; calls through the
slot tables and into the lower part of the program are not in it.

### Templated helpers

Several original source files begin with a `...TypeSize` function followed by
their own copy of the same vector helpers, named with the file's suffix
(`VecAddDirParty`, `VecAddDirCam` and so on), and some by copies of the model
node accessors (`Obj...`, `ChrObj...`) and light setters. The
originals were static functions of a header, so ours are in headers too:
`field_vec_funcs.h`, `field_obj_funcs.h` and `field_light_funcs.h`, included
once by each file with its suffix defined. `tools/binaries.py`
(`with_shared_functions`) tells the other tools which functions a file gets
that way. This is what places the file boundaries above.

### Shared structures

| Header | What |
| --- | --- |
| `field_node.h` | `FieldNode`, a node of a model's tree |
| `field_model.h` | `ChrModel`, a placed model: its transform, motion, colour and the root of its tree; parts with models attached |
| `field_mdlpool.h` | the model pools |
| `field_party.h` | `FieldActor`, a member as the field walks it about; `Party`; `PartyTrail`, where the leader has been |
| `field_light.h` | `FieldLight`, a light of the map |
| `field_map.h` | `MapConfig`, what a map sets for the camera, the battle and the times of day (`MapTimeSetting`: ambient light, sun, fog) |
| `field_particle.h` | the map's particle emitters and the winds on them |
| `field_movecmd.h` | the move commands |
| `field_tenant.h`, `field_treasure.h` | tenants; treasure |
| `field_tex.h`, `field_chunk.h` | the loaded textures; files made of chunks |
| `field_heap.h`, `field_read.h` | the arenas and the heap; reading files |

A node and a model both begin with flags and a position but at different
offsets: the `Obj...` helpers place a model, the `ChrObj...` ones mostly a node
of its tree.
