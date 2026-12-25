#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern u8 D_001080FC[];
extern s32 func_01460438();

s32 func_01460000(s32 a0) {
    s32 v4;
    M(s32, a0, 0x14) = (*(s32 (**)(s32))D_001080FC)(48);
    v4 = M(s32, a0, 0x14);
    M(s32, v4, 0x14) = 0;
    M(s32, v4, 0x18) = (((s32)((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * 16384.0f)) + 0x6000);
    M(s32, v4, 0x1c) = -0x80000000;
    M(s32, v4, 0x20) = 0;
    M(f32, v4, 0x24) = 0.029411765f;
    M(s32, v4, 0x28) = 0;
    M(f32, v4, 0x2c) = 0.055555556f;
    return func_01460438;
}
