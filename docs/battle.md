# The battle program (`BATTLE.BIN`)

`docs/binaries.md` has the file and its load address, `config/battle.yaml` the
exact pieces. A file named by an address in `src/battle/` has not been grouped
into a module yet.

## 0x108000 to 0x136000: the engine under the battle

| Addresses | File | What it does |
| --- | --- | --- |
| 108000–108450 | (assembly) | start-up stub |
| 108450–109770 | `btl_main` | main function, set up, vertical blank, fog, loading, the frame loop, exit |
| 109770–10AE68 | `btl_setup` | freeing memory, the battle's set up, party and enemy records, results, level ups |
| 10AE68–10BAF0 | `btl_util` | sort and key lists, colour conversion, segment intersection |
| 10BAF0–10C048 | `btl_number` | numbers drawn with digit sprites |
| 10C048–10D310 | `btl_unit_util` | motion events and times, turning, attack reach, open spots, area targets |
| 10D310–10D898 | `model_util` | vector length, unit speeds, model bounds, swapping and hiding nodes |
| 10D898–10D8F0 | `10D898` | hides a tree of nodes; alone, built without the first scheduling pass |
| 10D8F0–10DC80 | `model_points` | a unit's model points, finding nodes, texture numbers |
| 10DC80–10E350 | `btl_draw` | 2D drawing, projecting a point |
| 10E350–10E890 | `dbg_menu` | the debug menu's cursor and toggles |
| 10F378–10F648 | `battle_pool` | the battle's own memory pool |
| 10F648–10FA90 | `btl_pack` | POF0 relocation, chunk files, texture lists, pack entries |
| 1166F0–1173A0 | `btl_font` | the font: loading, decoding glyphs, rendering text |
| 117628–117828 | `text_width` | measuring and fitting a line |
| 117828–117B18 | `btl_fade` | the screen fade |
| 117B18–1181D8 | `model_uv` | copying vertex and polygon lists, scrolling texture coordinates, jitter |
| 1182E8–118B08 | `unit_parts` | separately posed parts and their spheres, drawing a tree with a hook |
| 118B08–119F30 | `btl_sprite` | sprites on screen and in the world |
| 11B8B0–11BD10 | `unit_hide` | hiding and showing parts of a unit's model |
| 124B08–125068 | `env_flare` | lens flares |
| 125068–1259E8 | `env_shadow` | ground shadows |
| 12BC50–12C1D8 | `env_sky` | the sky |

### How they call each other

`BtlMain` (`btl_main`) sets the machine up, has `BtlSetupLoad` (`btl_setup`)
read what the field hands over (`include/btl_handoff.h`), loads with
`BtlLoad`, and runs `BtlMainLoop` once a frame until it returns negative.
`BtlExit` writes the party back (`BtlResultsStore`) and releases each module.

A unit is an `Actor` (`include/btl_actor.h`): units 0 to 3 are the party and
their `data` is `MemberData`; 4 to 11 are enemies with `EnemyData`.
