#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];
extern u8 D_00100A44[];

void func_01072F80(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 28);
    vC = 0;
    while (vC < 3) {
        if (*(f32 *)v8 <= 0.0f) break;
        vC = (vC + 1);
        v8 = (v8 + 28);
    }
    if (vC >= 3) return;
    *(f32 *)v8 = M(f32, v8, 0x4) = 0.1f;
    M(s32, v8, 0x8) = 1;
    M(f32, v8, 0xc) = (M(f32, a0, 0x80) + ((*(f32 (**)(s32))D_00100A44)(((M(s32, a0, 0xa8)) + 0x4000)) * 1e+02f));
    M(s32, v8, 0x10) = 0;
    M(f32, v8, 0x14) = (M(f32, a0, 0x88) + ((*(f32 (**)(s32))D_00100598)(((M(s32, a0, 0xa8)) + 0x4000)) * 1e+02f));
    M(s32, v8, 0x18) = 0;
}
