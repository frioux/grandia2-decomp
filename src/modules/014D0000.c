#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern u8 D_001080FC[];
extern s32 func_014D0400();

s32 func_014D0000(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = (*(s32 (**)(s32))D_001080FC)(40);
    v4 = M(s32, a0, 0x14);
    M(s32, v4, 0x14) = 0;
    M(s32, v4, 0x18) = (((s32)((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * 16384.0f)) + 0x6000);
    M(s32, v4, 0x1c) = 0;
    return func_014D0400;
}
