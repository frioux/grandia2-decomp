# SLUS_201.94

## Debug interface

The game's own debug UI (0x28FE98 to 0x294610), linked among the libraries:
windows over a text grid, widgets, menus and a mouse pointer. Shared types are
in `include/dbg.h`.

| Address | File | What it is |
| --- | --- | --- |
| 0028FE98 | `dbg_font.c` | the font image, drawing characters and strings |
| 00290358 | `dbg_window.c` | the packet, the window list, drawing and input |
| 00291150 | `dbg_cursor.c` | the pointer's image, reading the mouse |
| 00291640 | `dbg_widget.c` | drawing widgets, their reaction to pointer and keys (two constructors in assembly follow) |
| 00292CB0 | `dbg_widget_create.c` | widget constructors, list and text boxes |
| 00293470 | `dbg_menu.c` | menus: drawing, tracking, measuring (two functions in assembly follow) |
| 002943A0 | `dbg_menu_popup.c` | creating and popping up menus |

## Libraries

Sony's SDK and the toolchain's libraries, linked from 0x27C218 to the end
(`config/libraries.txt`). A file holds the functions of one library source file
as far as that can be told: the SDK libraries each as one object, newlib and
fdlibm one function to a file under their upstream names. A function still in
assembly splits its library's file in two.

| Address | File | What it is |
| --- | --- | --- |
| 0027C218 | `libdma.c` | DMA channels: reset, environment, transfers, waits |
| 0027CD38 | `libpad_init.c` | controller library start and end, actuator data |
| 0027D2B0 | `libpad.c` | controller state, modes, actuators, pressure buttons (`scePadPortOpen`, in assembly, sits before it) |
| 0027E0E0 | `s_*.c`, `sf_*.c`, `w_*.c`, `wf_*.c`, `e_*.c`, `ef_*.c`, `k_*.c`, `kf_*.c` | libm, newlib's copy of fdlibm; the word-access macros are in `include/fdlibm.h` |
| 00285600 | `libgraph.c` | GS reset, vertical blank, `syscall` handlers, path 3 and draw waits |
| 002862D8 | `libgraph_env.c` | image load and store, display and draw environments, double buffers |
| 00287138 | `libmpeg_demux.c` | the PSS demultiplexer: stream types, pack, system and PES headers |
| 00287F10 | `libmpeg.c` | the calls a program makes: create, callbacks, get picture, the work area's heap |
| 00288600 | `libmpeg_decode.c` | decoding the next picture, field pictures, IPU restart, errors |
| 00288E18 | `libmpeg_sequence.c` | sequence header and extensions, default DMA callbacks |
| 002896D0 | `libmpeg_mc.c`, `libmpeg_mcput.c` | motion compensation; `_formPrediction` and `_sceMpegPutBlock`, in assembly, follow them |
| 0028B438 | `libmpeg_slice.c` | slices, macroblocks, motion vectors |
| 0028C6A8 | `libmpeg_ipu.c` | IPU commands and bit stream, slice header |
| 0028CE78 | `libmpeg_header.c` | picture, group and extension headers |
| 0028D7A0 | `libmpeg_picture.c` | picture data, reference buffers, time stamps, colour conversion |
| 0028E8F8 | `libmpeg_bs.c` | the demultiplexer's bit reader |
| 0028EB08 | `libipu.c` | stopping and restarting the IPU and its DMA channels |
| 0028F158 | `libvu0.c`, `libvu0_2.c` | VU0 vector and matrix routines, split by one still in assembly |
| 00294610 | `libcdvd_common.c` | callbacks, semaphores, disc positions, power off |
| 00294D20 | `libcdvd_search.c` | finding a file in the disc's directory |
| 00295010 | `libcdvd_ncmd.c` | N commands: read, seek, stop, waiting |
| 00295EB8 | `libcdvd_scmd.c` | S commands: initialise, status, clock, tray, break |
| 00296EC8 | `libcdvd_stream.c` | streaming |
| 00297388 | `libmc.c` | memory card |

The libm wrappers (`w_`, `wf_`) check the arguments, call the `__ieee754_`
function (`e_`, `ef_`) and report errors through `matherr`; `sin`, `cos` and
`tan` reduce the angle (`e_rem_pio2.c`, `k_rem_pio2.c`) and call the kernels
(`k_`, `kf_`).
