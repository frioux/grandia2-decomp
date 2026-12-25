#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_019FBFC8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 128);
    vC = 0;
    while (vC < 32) {
        if (*(f32 *)v8 <= 0.0f) {
            break;
        }
        vC = (vC + 1);
        v8 = (v8 + 24);
    }
    if (vC >= 32) {
        return;
    }
    *(f32 *)v8 = 1.0f;
    M(f32, v8, 0x4) = 1.0f;
    M(f32, v8, 0x8) = M(f32, v4, 0x64);
    M(f32, v8, 0x10) = M(f32, v4, 0x6c);
    M(f32, v8, 0xc) = -1.4e+02f;
    M(s32, v8, 0x14) = M(s32, v4, 0x74);
}
