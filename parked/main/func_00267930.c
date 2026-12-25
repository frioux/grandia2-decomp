#include "common.h"

extern s32 D_002E6D28, D_008459D0;
extern s32 func_002745D8(s32);
extern void func_00266F18(s32, s32 *, s32, s32, s32, s32);

void func_00267930(s32 *a, s32 b, s32 flags) {
    s32 r;

    s32 bit = (flags & 0x40) != 0;

    if (flags < 0) {
        r = func_002745D8(D_002E6D28);
    } else {
        r = 0;
    }
    D_008459D0 = *a;
    func_00266F18(r, a, b, bit, (flags & 0x20) ? 2 : 4, 3);
}

