#include "gs.h"
/* G: 8 */

/* GS packets: each call appends one 16-byte A+D entry and returns where the
   next one goes. */

u32 *gsSetReg(u32 *p, s32 reg, u64 data);

void func_00277188(u32 tags) {
    *(volatile u32 *)0x1000A030 = tags & 0x0FFFFFFF;
    *(volatile u32 *)0x1000A020 = 0;
    *(volatile u32 *)0x1000A000 = 0x105;
    return;
}
