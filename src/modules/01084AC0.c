#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_01084AC0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 60);
    vC = 0;
    while (vC < 32) {
        if (*(f32 *)v8 <= 0.0f) {
        } else {
            M(f32, v8, 0x4) = (M(f32, v8, 0x4) + M(f32, v8, 0x10));
            M(f32, v8, 0x8) = (M(f32, v8, 0x8) + M(f32, v8, 0x14));
            M(f32, v8, 0xc) = (M(f32, v8, 0xc) + M(f32, v8, 0x18));
            M(f32, v8, 0x14) = (M(f32, v8, 0x14) - 0.2f);
            if (M(f32, v8, 0x8) < 5e+01f) {
                M(f32, v8, 0x8) = (1e+02f - M(f32, v8, 0x8));
                M(f32, v8, 0x14) = (M(f32, v8, 0x14) * -0.8f);
                M(f32, v8, 0x10) = (M(f32, v8, 0x10) * 0.9f);
                M(f32, v8, 0x18) = (M(f32, v8, 0x18) * 0.9f);
            }
            M(s32, v8, 0x1c) = ((M(s32, v8, 0x1c)) + (M(s32, v8, 0x28)));
            M(s32, v8, 0x20) = ((M(s32, v8, 0x20)) + (M(s32, v8, 0x2c)));
            M(s32, v8, 0x24) = ((M(s32, v8, 0x24)) + (M(s32, v8, 0x30)));
            *(f32 *)v8 = (*(f32 *)v8 - 0.015625f);
        }
        vC = (vC + 1);
        v8 = (v8 + 64);
    }
}
