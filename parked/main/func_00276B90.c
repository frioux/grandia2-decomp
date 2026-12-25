#include "gs.h"
/* G: 8 */

/* GS packets: each call appends one 16-byte A+D entry and returns where the
   next one goes. */

u32 *gsSetReg(u32 *p, s32 reg, u64 data);

u32 *func_00276B90(u32 *p, u64 regs, u32 nreg, u32 flg, u32 prim, u32 pre, u32 eop, u32 nloop) {
    p[0] = (eop << 15) | nloop;
    p[1] = (((pre << 14) | (flg << 26)) | ((nreg << 28) | (prim << 15)));
    p[2] = regs & 0xFFFFFFFF;
    p[3] = regs >> 32;
    return p + 4;
}
