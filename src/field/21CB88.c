#include "common.h"

u8 func_0021CB88(u8 *p) {
    return *(u8 *)(p + 0x0);
}

u32 func_0021CB90(u16 *arg0) {
    return (u16) *arg0 >> 8;
}

s32 *func_0021CBA0(u16 *arg0, s16 arg1) {
    s32 stride = 0;

    if (*arg0 == 0x29) {
        stride = 6;
    }
    if (*arg0 == 0x2A) {
        stride = 7;
    }
    {
        s32 *p = (s32 *)(arg0 + 4);
        return p + stride * arg1;
    }
}
