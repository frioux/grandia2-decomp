#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_019FC0E0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 128);
    vC = 0;
    while (vC < 32) {
        if (*(f32 *)v8 <= 0.0f) {
        } else if (M(f32, v8, 0xc) < 0.0f) {
            M(f32, v8, 0xc) = (M(f32, v8, 0xc) + 2e+01f);
        } else {
            *(f32 *)v8 = (*(f32 *)v8 - 0.0625f);
            M(f32, v8, 0x4) = (M(f32, v8, 0x4) + 0.03125f);
        }
        vC = (vC + 1);
        v8 = (v8 + 24);
    }
}
