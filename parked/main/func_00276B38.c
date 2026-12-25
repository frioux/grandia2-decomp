#include "gs.h"
/* G: 8 */

/* GS packets: each call appends one 16-byte A+D entry and returns where the
   next one goes. */

u32 *gsSetReg(u32 *p, s32 reg, u64 data);

u32 *func_00276B38(u64 *p, u32 spr, u32 addr, u32 irq, u32 id, u32 pce, u32 qwc) {
    *p = (((((u64)spr << 63) | ((u64)id << 28)) | (((u64)irq << 31) | ((u64)(addr & ~0xF) << 32))) | ((u64)qwc | ((u64)pce << 26)));
    return (u32 *)p + 4;
}
