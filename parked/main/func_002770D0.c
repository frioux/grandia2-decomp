#include "gs.h"
/* G: 8 */

/* GS packets: each call appends one 16-byte A+D entry and returns where the
   next one goes. */

u32 *gsSetReg(u32 *p, s32 reg, u64 data);

u32 *func_002770D0(u32 *p, u32 dbp, u32 dbw, u32 dpsm) {
    return gsSetReg(p, GS_BITBLTBUF, ((((u64)dpsm << 56) | ((u64)dbw << 48)) | ((u64)dbp << 32)));
}
