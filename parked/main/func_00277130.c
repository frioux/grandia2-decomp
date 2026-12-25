#include "common.h"
/* G: 8 */

u32 *gsSetReg(u32 *p, s32 reg, u64 data);

u32 *func_00277130(u32 *p, u32 w, u32 h) {
    return gsSetReg(p, 0x52, (((u64) h) << 32) | ((u64) w));
}
