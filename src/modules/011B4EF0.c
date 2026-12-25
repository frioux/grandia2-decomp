#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_011B4EF0(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 12);
    v8 = 0;
    while (v8 < 32) {
        if (0.0f < *(f32 *)v4) {
            M(f32, v4, 0x20) = (M(f32, v4, 0x20) - 0.75f);
            if (M(f32, v4, 0x20) < 8.0f) {
                *(f32 *)v4 = (*(f32 *)v4 - 0.03125f);
            }
            M(f32, v4, 0x10) = (M(f32, v4, 0x10) + M(f32, v4, 0x1c));
            M(f32, v4, 0x14) = (M(f32, v4, 0x14) + M(f32, v4, 0x20));
            M(f32, v4, 0x18) = (M(f32, v4, 0x18) + M(f32, v4, 0x24));
            M(s32, v4, 0x28) = ((M(s32, v4, 0x28)) + (M(s32, v4, 0x34)));
            M(s32, v4, 0x2c) = ((M(s32, v4, 0x2c)) + (M(s32, v4, 0x38)));
            M(s32, v4, 0x30) = ((M(s32, v4, 0x30)) + (M(s32, v4, 0x3c)));
        }
        v8 = (v8 + 1);
        v4 = (v4 + 64);
    }
}
