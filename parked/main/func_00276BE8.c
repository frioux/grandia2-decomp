#include "common.h"
/* G: 8 */

u32 *gsSetReg(u32 *p, s32 reg, u64 data);

u32 *func_00276BE8(u32 *p, s32 reg, u64 data) {
    p[0] = data & 0xFFFFFFFF;
    p[1] = data >> 32;
    p[2] = reg;
    p[3] = 0;
    p += 4;
    return p;
}
