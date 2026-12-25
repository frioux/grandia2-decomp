#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_014935B8(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = (a0 + 0x3e1c);
    v8 = 0;
    while (v8 < 240) {
        if (0.0f < *(f32 *)v4) {
            M(f32, v4, 0x14) = (M(f32, v4, 0x14) - 0.5f);
            if (M(f32, v4, 0x14) < 0.0f) {
                *(f32 *)v4 = (*(f32 *)v4 - 0.03125f);
            }
            M(f32, v4, 0x4) = (M(f32, v4, 0x4) + M(f32, v4, 0x10));
            M(f32, v4, 0x8) = (M(f32, v4, 0x8) + M(f32, v4, 0x14));
            M(f32, v4, 0xc) = (M(f32, v4, 0xc) + M(f32, v4, 0x18));
            M(s32, v4, 0x1c) = ((M(s32, v4, 0x1c)) + (M(s32, v4, 0x28)));
            M(s32, v4, 0x20) = ((M(s32, v4, 0x20)) + (M(s32, v4, 0x2c)));
            M(s32, v4, 0x24) = ((M(s32, v4, 0x24)) + (M(s32, v4, 0x30)));
        }
        v8 = (v8 + 1);
        v4 = (v4 + 52);
    }
}
