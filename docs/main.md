# SLUS_201.94

## Libraries

Sony's SDK and the toolchain's libraries, linked from 0x27C218 to the end
(`config/libraries.txt`). A file holds the functions of one library source file
as far as that can be told: the SDK libraries each as one object, newlib and
fdlibm one function to a file under their upstream names. A function still in
assembly splits its library's file in two.

| Address | File | What it is |
| --- | --- | --- |
| 0027C218 | `_sceDmaBzero`, still at the end of `27C1B8.c` | libdma |
| 0027C250 | `libdma.c` | DMA channels: reset, environment, transfers, waits |
| 0027CD38 | `libpad_init.c` | controller library start and end, actuator data |
| 0027D2B0 | `libpad.c` | controller state, modes, actuators, pressure buttons (`scePadPortOpen`, in assembly, sits before it) |
| 0027E0E0 | `s_*.c`, `sf_*.c`, `w_*.c`, `wf_*.c`, `e_*.c`, `ef_*.c`, `k_*.c`, `kf_*.c` | libm, newlib's copy of fdlibm; the word-access macros are in `include/fdlibm.h` |

The libm wrappers (`w_`, `wf_`) check the arguments, call the `__ieee754_`
function (`e_`, `ef_`) and report errors through `matherr`; `sin`, `cos` and
`tan` reduce the angle (`e_rem_pio2.c`, `k_rem_pio2.c`) and call the kernels
(`k_`, `kf_`).
