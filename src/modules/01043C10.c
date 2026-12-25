#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_01043C10(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 0x14c);
    v8 = 0;
    while (v8 < 64) {
        if (0.0f < *(f32 *)v4) {
            M(f32, v4, 0x1c) = (M(f32, v4, 0x1c) + 0.1f);
            *(f32 *)v4 = (*(f32 *)v4 - 0.015625f);
            M(f32, v4, 0x14) = (M(f32, v4, 0x14) + M(f32, v4, 0x1c));
            M(s32, v4, 0x20) = ((M(s32, v4, 0x20)) + (M(s32, v4, 0x2c)));
            M(s32, v4, 0x24) = ((M(s32, v4, 0x24)) + (M(s32, v4, 0x30)));
            M(s32, v4, 0x28) = ((M(s32, v4, 0x28)) + (M(s32, v4, 0x34)));
        }
        v8 = (v8 + 1);
        v4 = (v4 + 56);
    }
}
