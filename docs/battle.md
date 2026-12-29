# The battle program

`BIN/BATTLE.BIN`'s modules, by address. This page covers 0x136000 to the end
of the code; `docs/battle-modules.md` is about the separately loaded battle
modules (`BTL_*`), which is something else.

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

The statistics of units (0x14A140–0x14C290) are still one file per function.

## Engine copies and libraries (0x15F278–end)

`mtx.c` is the battle's own matrix and vector code, `module_link.c` relocates
and links loaded code and `module_entry.c` is the entry of a loaded module.
The rest is libgcc: `gcc_dtors.c`, `gcc_ctors.c`, `gcc_main.c`, `fp_double.c`,
`fp_float.c`, `muldi3.c`.

Between 0x14E698 and 0x15F278 (party states, enemy states, targeting, the AI
and effects) the files are still named by address.
