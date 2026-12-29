# The small programs: title, movie, ending, logo

`GR2TITLE.BIN`, `GR2MOVIE.BIN`, `ENDING.BIN` and `COPYLOGO.BIN` are matched
completely. This is what is in them. `docs/binaries.md` has the files, the load
addresses and `LoadProgram`; `config/<binary>.yaml` has the exact pieces.

## How they hand over

Each program's main function returns the next one: the program number in the
low 16 bits and its argument above them (`include/programs.h`).

| From | To | When |
| --- | --- | --- |
| logo | movie, argument 1 | the logo has faded out |
| movie 1 | title, argument 0x4B | it ends or is skipped |
| title | field, argument 0x10 | a new game |
| title | field, argument 1 | a saved game was loaded |
| title | movie, argument N | the menu is left alone and the title was started with argument N |
| title | logo | the menu is left alone and the argument was 0 |
| title | movie 2 or 3 in turn | left alone in demonstration mode |
| movie | whatever its table entry says | it ends or is skipped |
| ending | title | the roll has finished |

With the debug switch of `TitleLoadIni`, the title also starts the field
(argument 0), the battle, or any movie by number.

A movie's table entry holds two results, one byte each: one is used when the
movie was asked for with bit 15 of the argument set (the caller's picture stays
on screen), the other when it was not.

## Title (`GR2TITLE.BIN`, 0x178000)

| Addresses | File | What it does |
| --- | --- | --- |
| 178040–178668 | `vec` | vector helpers |
| 178668–178F70 | `title_main` | main loop, set up, shut down, debug print |
| 178F70–1796C8 | `title_update` | the state machine |
| 1796C8–179CA0 | `title_files` | directories, archive, textures, font |
| 179CA0–179ED8 | `fade` | fade to and from black |
| 179ED8–17A818 | `card` | memory card library: ports, callbacks, mounting, messages |
| 17A818–17B1D0 | `card_file` | the save files and their list |
| 17B1D0–17BFE0 | `card_screen`, `card_textures`, `card_resources` | the card screen's set up and textures |
| 17BFE0–17DCF0 | `card_page` | the card screen: input and drawing |
| 17DCF0–17E368 | `digits`, `card_check`, `card_warning` | number digits, the check before the menu, the warnings |
| 17E368–17FD70 | `text` | text renderer (shared with the field and ending) |
| 17FD70–181160 | `menu_window`, `menu_number` | sliding windows and their dividers; numbers |
| 181160–181C30 | `menu_util`, `draw_scaled` | helpers; 2D drawing scaled to the video mode |
| 181C30–1826E0 | `title_screen` | prompt, menu, debug menu |
| 1826E0–182FD0 | `menu_draw` | the card screen's tiled background, cells and icons, cursor bar, boxes |
| 182FD0–184E98 | `sndvec`, `sound`, `sound_volume`, `sound_stop` | sound manager (shared with the field and ending) |
| 184E98–1852F8 | `system` | disc and heap wrappers with retries |
| 1852F8–185998 | `ini` | settings file reader |
| 185998–185F98 | `matrix_op_ps2` | the program's matrix and maths functions |
| 185F98–1879F8 | `gcc_*`, `fp_*`, `muldi3` | libgcc |

### Main loop

`TitleMain` calls `TitleInit`, then once per vertical blank
`TitleMenuUpdate`, `sdUpdate` and the memory card's display update, until the
update returns non-zero; then `TitleShutdown`.

### States (`gTitleState`)

| State | Meaning | Next |
| --- | --- | --- |
| 0 press start | the picture and the prompt | menu |
| 1 menu | new game, load game, (debug) | leaves the program, card screen, debug menu |
| 2 debug menu | field, battle, movie N | leaves the program |
| 5 to load | fade out | card screen |
| 3 card screen | `CardPageUpdate` | menu (through 6), or leaves with a save |
| 6 from load | fade out | menu |
| 7, 8 warnings | no card, no room for a save | leaves the program |

The menu counts as left alone after 900 frames (600 in demonstration mode)
without a press.

0xF0 is added to a state while its picture fades out. Before leaving for a new
game the program looks at both ports (`CardCheckPorts`) and shows warning 7 or
8 if the game could not be saved.

The card screen has two machines of its own: `gCardState` (what the card
library is doing: idle, formatting, loading, deleting, mounting) and
`gCardScreenPhase` (checking the card, reading the files, drawing the list,
loading, changing port).

## Movie (`GR2MOVIE.BIN`, 0x108000)

| Addresses | File | What it does |
| --- | --- | --- |
| 108040–108A38 | `movie_main` | main, callbacks, video mode, shut down |
| 108A38–109478 | `movie_play` | making the player, the frame update, debug keys |
| 109478–1097D8 | `staff_roll` | names faded over one of the movies |
| 1097D8–10B240 | `gcc_*`, `fp_*`, `muldi3` | libgcc |

`MovieMain` finds the movie in `gMovieTable`, sets up the display and the
player library, then each frame calls `sdUpdate` and `MovieUpdate` until the
latter returns -1. `MovieUpdate` creates the player on its first call
(`MovieStart`, which picks the picture size from the entry's format), reads the
pads, watches the player's status and draws the staff roll. The number of the
movie with the staff roll depends on the demonstration flag.

## Ending (`ENDING.BIN`, 0x178000)

| Addresses | File | What it does |
| --- | --- | --- |
| 178040–178668 | `vec` | vector helpers |
| 178668–178F28 | `ending_main`, `ending_run` | main loop, set up, shut down, the frame |
| 178F28–1797E0 | `archive`, `ending_files`, `sound_effect`, `fade`, `textures` | loading, fade, line textures |
| 1797E0–17B188 | `text` | text renderer |
| 17B188–17D180 | `system`, `sndvec`, `sound*` | disc wrappers, sound manager |
| 17D180–17D760 | `roll` | the scrolling lines |
| 17D760–17D920 | `message` | the roll's text, a message file as the field's events use |
| 17D920–17F9D0 | `matrix_op_ps2`, `gcc_*`, `fp_*`, `muldi3` | maths, libgcc |

`EndingMain` runs `EndingUpdate` once per vertical blank. Every 24 frames (20
on a PAL console) the update renders the next line of the message into the next
of 24 textures and puts its quad below the screen; `EndingDrawLines` scrolls the
quads up, fading them in at the bottom and out at the top. Once the text has
run out it fades to black and returns to the title.

## Logo (`COPYLOGO.BIN`, 0x108000)

| Addresses | File | What it does |
| --- | --- | --- |
| 108040–1085E0 | `logo` | main, loading, the steps, drawing |
| 1085E0–108750 | `fade` | the black overlay |
| 108750–108878 | `gcc_*` | libgcc |

`CopylogoMain` picks one of three pictures by its argument and runs
`LogoUpdate` each frame: fade in, hold 240 frames, fade out. Start skips ahead,
but only once the counter at 0x10AC98, which none of the program's C writes,
has reached 240.
