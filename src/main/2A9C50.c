#include "common.h"

extern s32 D_0114CBA8;

s32 func_002A4E90(s32, void *);
s32 func_002A9C50(u16 arg0, s32 arg1, s32 arg2) {
    s32 buf[4];
    buf[0] = arg0;
    buf[1] = arg1;
    buf[2] = arg2;
    buf[3] = (u32)&D_0114CBA8 | 0x20000000;
    return func_002A4E90(1, buf);
}
