# The battle program

`BIN/BATTLE.BIN`'s modules, by address. A file in `src/battle/` still named by
an address has not been grouped into a module; `docs/battle-modules.md` is about the separately loaded battle
modules (`BTL_*`), which is something else.

## 0x108000 to 0x136000: the engine under the battle

| Addresses | File | What it does |
| --- | --- | --- |
| 108000–108450 | (assembly) | start-up stub |
| 108450–109770 | `btl_main` | main function, set up, vertical blank, fog, loading, the frame loop, exit |
| 109770–10AE68 | `btl_setup` | freeing memory, the battle's set up, party and enemy records, results, level ups |
| 10AE68–10BAF0 | `btl_util` | lists of points for drawing, colours, lines and circles on the ground |
| 10BAF0–10C048 | `btl_number` | numbers drawn with digit sprites |
| 10C048–10D310 | `btl_unit_util` | motion events and times, turning, attack reach, open spots, area targets |
| 10D310–10D8F0 | `model_util` | vector length, how solid units are drawn, a model's bounds, swapping and hiding nodes |
| 10D8F0–10DC80 | `model_points` | a unit's model points, finding nodes, texture numbers |
| 10DC80–10E350 | `btl_draw` | 2D drawing, projecting a point |
| 10E350–10E890 | `dbg_menu` | the debug menu's cursor and toggles |
| 10E890–10F378 | `export_table` | the table that the loaded programs call the battle through |
| 10F378–10F648 | `battle_pool` | the battle's own memory pool |
| 10F648–10FA90 | `btl_pack` | POF0 relocation, chunk files, texture lists, pack entries |
| 10FA90–110C30 | `btl_sound` | the sounds: loading the banks, playing effects, music and voices, the listener at the camera, and the debug page that plays them by number |
| 110C30–111BD8 | `dbg_env` | debug menu, ENV: its menu, fog and light, and the next fight (ENCOUNT) |
| 111BD8–113F48 | `dbg_units` | debug menu, CHAR: moving the units about, their numbers, the enemies' attacks |
| 113F48–114D80 | `dbg_switch` | debug menu, SWITCH: the switches, the tests, the grid over the screen and the textures in memory |
| 114D80–1158A0 | `movie` | movies over the picture, by the main executable's movie library, and the debug page for them |
| 1158A0–1166F0 | `screen_fx` | effects on the whole screen, drawn with a copy of the last picture; the battle uses the blur, the debug menu tries three more |
| 1166F0–1173A0 | `btl_font` | the font: loading, decoding glyphs, rendering text |
| 1173A0–117828 | `btl_text` | clearing a line's texture, outlined quads, the width of a text and where a line breaks |
| 117828–117B18 | `btl_fade` | the screen fade |
| 117B18–1181D8 | `model_uv` | copying vertex and polygon lists, scrolling texture coordinates, jitter |
| 1181D8–118B08 | `unit_parts` | where the parts of the posed models are, as spheres; drawing a tree with a function called at some of its nodes |
| 118B08–119F30 | `btl_sprite` | sprites on screen and in the world |
| 119F30–11B8B0 | `units` | the units each frame: turn gauge, ailments, motion events, drawing; who acts |
| 11B8B0–11BD68 | `unit_hide` | hiding and showing parts of a unit's model |
| 11BD68–11F588 | `hit` | blows: damage, ailments, reactions, sparks and numbers (`include/btl_hit.h`) |
| 11F588–120588 | `fx_hit` | the effect of a blow on each unit: a ring of light, a flash or sparks |
| 120588–1215C0 | `fx_spark` | bursts of sparks and shards, and the picture of a unit that fades (afterimage) |
| 1215C0–124B08 | `env_light` | the sun, the ground light and the point lights, which of them a drawing gets, the darkening of the field (`include/btl_env.h`); the debug menu's page for them |
| 124B08–125068 | `env_flare` | lens flares |
| 125068–1259E8 | `env_shadow` | ground shadows |
| 1259E8–128328 | `camera` | the camera's shots, the move between views, the shake (`include/btl_camera.h`) |
| 128328–128FB0 | `dbg_camera` | debug menu: the camera's page |
| 128FB0–12A910 | `unit_move` | walking: round the units in the way, up to a target, in a direction; what the debug menu draws of it |
| 12A910–12BB50 | `env_stage` | the stage: loading, its textures, what of it the camera sees, drawing it |
| 12BB50–12C1D8 | `env_sky` | the sky |
| 12C1D8–12D040 | `fx_dust` | dust from the ground: single puffs, rings and sprays |
| 12D040–12ECA0 | `fx_unit` | what is shown at each unit: rings and motes of its preparation, icons of ailments, the label of a failed move, the mark of damage to come |
| 12ECA0–12F148 | `fx_afterimage` | the images that trail behind a unit |
| 12F148–131490 | `fx_trace` | the traces of weapons and the trails of points, and the debug page for their colours |
| 131490–1330D0 | `item_drop` | what beaten enemies drop: the choice, and the coins and items that fall |
| 1330D0–1361E8 | `ip_gauge` | the turn gauge, the members' panels, the light of the rage gauge, the radar |

### How they call each other

`BtlMain` (`btl_main`) sets the machine up, has `BtlSetupLoad` (`btl_setup`)
read what the field hands over (`include/btl_handoff.h`), loads with
`BtlLoad`, and runs `BtlMainLoop` once a frame until it returns negative.
`BtlExit` writes the party back (`BtlResultsStore`) and releases each module.

A unit is an `Actor` (`include/btl_actor.h`): units 0 to 3 are the party and
their `data` is `MemberData`; 4 to 11 are enemies with `EnemyData`. What the
hits work with is its `UnitSheet`, for both the same.

`BtlUpdate` (`units`) gives each unit its frame: `UnitTurnTick` moves it along
the turn gauge, runs its motion's events and calls the function of its state.
One unit may take the floor (`BtlSchedActStart`): the others stand still until
`BtlSchedActFinish`. An action strikes with `BtlUnitHitAreaTargets` or
`BtlHitResolve` (`hit`): `BtlHitCalc` fills in a `Hit`, `BtlUnitHitReact` puts
the target into its new state and `BtlUnitApplyDamage` takes the health, with
the end of the fight when nobody is left. `CameraStart` (`camera`) chooses the
shot; `BtlCamUpdate` makes the view of it.

## HUD (0x136000–0x139190)

`hud.c` runs the parts each frame. `hud_damage.c` is the entry to the marks
over the fight: `hud_combo.c` (finished combos at the sides), `hud_gauge.c`
(health and hits beside a unit), `hud_numbers.c` (damage and healing numbers),
`hud_marks.c` (status, stat changes, evade and miss). Structures are in
`include/btl_hud.h`.

## Commands and menus (0x139190–0x144860)

| File | Does |
| --- | --- |
| `target_menu.c` | choosing a target; the list of targets |
| `cmd_menu.c` | the command menu's input and update |
| `cmd_wheel.c` | the wheel of commands |
| `target_marks.c` | the circle and lane on the ground |
| `menu.c`, `menu_hue.c` | the menu layer: windows and cursor |
| `list_window.c`, `list_draw.c` | the window of skills, spells and items (`btl_list.h`) |
| `caption.c` | the caption naming a unit's action (`btl_caption.h`) |
| `message.c` | the one-line message box |
| `tactics_menu.c` | the tactics menu (`btl_tactics.h`, `btl_options.h`) |

## Starting and ending a fight (0x144860–0x14F000)

- `archive.c` reads the data files and the entries of their archives
  (`btl_files.h`).
- `load.c` loads both sides' models and motions while the opening plays, and
  releases them.
- `start.c` is the opening phase and its camera shots. It waits for
  `BtlLoadAsyncStep` in `load.c`.
- `result.c`, `result_count.c`, `result_draw.c` are the result screen
  (`btl_result.h`). `result_count.c` is apart because it alone is built
  without the first scheduling pass.
- `enemy_create.c` creates the enemies (`BtlPlaceUnits` also calls the party's
  creation) and turns each unit to its nearest opponent.
- `tutorial.c` runs a lesson's script: its window, spotlight and arrow, and
  which command it allows (`btl_tutorial.h`). It asks the result screen how far
  it is (`BtlResultIsAtStep`).

`unit_stats.c` (0x14A140–0x14C290) works out each fighter's sheet (abilities,
equipment, special skills, level; an enemy's figures) and creates the party.

## The fighters' turns (0x14E698–0x15F278)

| File | Does |
| --- | --- |
| `party_state.c` | a party member's turn: waiting, approaching, attacking |
| `party_victory.c`, `party_victory_cam.c` | the victory poses and their camera (the camera alone needs another compiler) |
| `party_escape.c` | running from a battle |
| `party_hit.c` | being hit, guarding, knocked out, dodging, defending |
| `party_item.c`, `party_magic.c`, `party_cast.c` | items, magic and skills |
| `party_combo.c`, `party_critical.c` | the combo and the critical attack |
| `ai_action.c`, `enemy_state.c`, `enemy_move.c` | which action an enemy takes, its states and its moves |
| `ai_target.c`, `ai_party.c`, `ai_tactics.c` | picking targets; party members acting on their own |
| `effect.c` | the screen-wide effect and the magic circle under a unit (`btl_effect.h`) |

The figures all of this works from are in `include/btl_data.h`: a character's
(`ChrParam`), an enemy's (`EnemyTemplate`), the party's moves (`PartyMove`) and
the enemies' skills (`EnemySkill`). A party member is saved in a `SaveMember`
(`field_member.h`).

## Engine copies and libraries (0x15F278–end)

`mtx.c` is the battle's own matrix and vector code, `module_link.c` relocates
and links loaded code and `module_entry.c` is the entry of a loaded module.
The rest is libgcc: `gcc_dtors.c`, `gcc_ctors.c`, `gcc_main.c`, `fp_double.c`,
`fp_float.c`, `muldi3.c`.

## Where the original files began

Two signs of where an original file began, from `.rodata`:

- The linker aligned each file's `.rodata` to 16 bytes, and within a file the
  strings are aligned to 8. A string at an address that is not a multiple of 16
  is therefore not the first of its file.
- The compiler numbers a file's string literals from its start, and the
  numbers decide some register choices. A function that matches only with
  `STRINGS_n` or `NUMBER_STRINGS` (`include/common.h`) was preceded by about
  that many literals. By this the battle's debug pages from `dbg_menu` to
  `dbg_env` were probably one file.
