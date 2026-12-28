#include "common.h"

extern s32 njCurrentTextureNum, D_008459D0;
extern s32 func_002745D8(s32);
extern void func_00266F18(s32, s32 *, s32, s32, s32, s32);

void func_00267930(s32 *a, s32 b, s32 flags) {
    s32 r;
    s32 bit = 0;

    if (flags & 0x40) {
        bit = 1;
    }
    if (flags < 0) {
        r = func_002745D8(njCurrentTextureNum);
    } else {
        r = 0;
    }
    {
        s32 mode = (flags & 0x20) ? 4 : 2;

        D_008459D0 = *a;
        func_00266F18(r, a, b, bit, mode, 3);
    }
}
