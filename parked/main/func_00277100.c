#include "gs.h"
/* G: 8 */

/* GS packets: each call appends one 16-byte A+D entry and returns where the
   next one goes. */

u32 *gsSetReg(u32 *p, s32 reg, u64 data);

u32 *func_00277100(u32 *p, u32 dir, u32 dx, u32 dy) {
    return gsSetReg(p, GS_TRXPOS, ((((u64)dir << 59) | ((u64)dy << 48)) | ((u64)dx << 32)));
}
