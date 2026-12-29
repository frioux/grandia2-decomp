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

## The game's engine

0x250000 up to the libraries. Files named for a module are grouped; the rest
are still named by their address.

| Address | File | What it is |
| --- | --- | --- |
| 00250008 | `crt0.c` | the program's entry, the exit stub and the end of a thread |
| 002500C8 | `sys_main.c` | start-up and the main loop |
| 00250750 | `boot_card_check.c` | the memory card check at boot |
| 00250C98 | `sys_system.c` | system set-up, soft reset |
| 00251060 | `pad.c` | the game's controller layer, the VMS screen |
| 00251608 | `sys_warning.c` | the "no memory card" and "disc is out" screen |
| 00251AA0 | `boot_text.c` | text drawn before the game's fonts are up |
| 00251E58 | `sys_file.c` | file calls that retry on a disc error |
| 00251F68 | `afs.c` | archives (`include/afs.h`) |
| 002526D0 | `mc_file.c`, `mc_save.c`, `mc_status.c` | memory card files, saves, watching the ports (`include/mc.h`) |
| 00254CB8 | `gdfs.c` | the Dreamcast-style file system (`include/gdfs_work.h`) |
| 00255878 | `movie_color.c` | movie colour adjustment |
| 00256350 | `mov_api.c` | the movie player's method table (`include/movie_api.h`) |
| 00256BB8 | `nj_*.c` | the Ninja library: cameras, chunk models and their lights, maths, drawing, start-up, loading, motions, matrices, textures, state, lights |
| 0025E348 | `pd_peripheral.c` | the controllers (`include/pd_pad.h`) |
| 0025EC90 | `sy_*.c` | the Dreamcast system library's calls on the PS2: stubs, cache, cable and settings, start-up, heap, clock, timers |
| 0025F608 | `sys_hardware.c` | interrupts, sound output, random numbers, hardware start-up |
| 0025FA10 | `gs_display.c` | double buffers, the swap thread, the zoom transition |
| 00260330 | `vif_packet.c`, `dma.c` | the VIF packet a frame is built in; DMA channels |
| 00261308 | `nj_cnk_material.c`, `nj_cnk_shape.c` | chunk materials, modifier volumes, shape motion |
| 00262A18 | `th_*.c` | the renderer: chunk lists, motion keys, the queue of draw entries and its sorting, vertex packets, sprites and polygons, matrices, heaps, frame drawing |
| 0026D498 | `pvr_convert.c`, `pvr_swizzle.c` | Dreamcast texture formats to the GS's |
| 002707E8 | `gs_mem.c`, `gs_mem_free.c` | GS memory (`include/gs_mem.h`) |
| 00270E90 | `th_vec4.c`, `th_tex_man.c` | dot products; the record of loaded textures |
| 00272630 | `th_tex_*.c`, `th_palette.c` | textures: main-memory copies, the texture list, loading and uploading (`include/th_tex.h`) |
| 00274B18 | `iop.c`, `fs_file.c`, `fs_read.c` | the IOP driver's command queue and status (`include/fs.h`), the disc file system |
| 002769C0 | `gs_packet.c` | GS register packets and 2D sprites |
| 002772A8 | `mov_*.c`, `video_dec.c`, `mpeg_callback.c`, `vi_buf.c`, `vo_buf.c` | the movie player and its buffers (`include/movie.h`) |
| 00279E00 | `iop_wait.c`, `sd_*.c`, `audio_dec.c` | the sound driver on the EE side and the movie's audio |

Calls go down this list: `sys_main.c` runs the boot checks, then the main loop,
which serves the file system (`gdfs.c`), reads the controllers
(`pd_peripheral.c`) and draws through the Ninja calls. The `nj_*.c` calls set
state and queue geometry for the renderer (the `th*` files that follow them).

Files left alone beside the Ninja modules need a marker of their own
(`#pragma oldas` for `25D840.c`; `/* G: 8 */` for `25B2F8.c`).
