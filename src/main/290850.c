#include "common.h"
/* G: 8 */

extern s32 D_004018FC;
extern s32 D_00401900;

u64 *func_00290850(u64 *p) {
    u64 lo, hi;

    lo = D_004018FC | 0x29320000 | ((u64)1 << 62);
    hi = ((u64)D_00401900 << 37) | ((u64)0xD << 31);
    p[0] = 0x1000000000000002;
    p[1] = 0xE;
    p[2] = 0;
    p[3] = 0x3F;
    p[4] = lo | hi | ((u64)1 << 52);
    p[5] = 6;
    return p + 6;
}
