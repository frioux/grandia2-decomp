#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100A44[];

void func_01069260(s32 a0, s32 a1) {
    s32 v8;
    f32 vC;
    v8 = ((M(s32, a1, 0xc)) + 128);
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 4e+01f;
        M(f32, a0, 0x34) = *(f32 *)v8;
        M(f32, a0, 0x38) = 1.2e+02f;
        M(f32, a0, 0x3c) = M(f32, v8, 0x8);
        M(s32, a0, 0x4c) = 0x4000;
        M(s32, a0, 0x50) = (((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x8000) & 0xffff);
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
        M(s32, a1, 0x4) = 0;
    }
    if (M(s32, a1, 0x4) < 0x100) {
        vC = (*(f32 (**)(s32))D_00100A44)(((M(s32, a1, 0x4)) * 64));
        vC = (1.0f - vC);
        vC = (vC * vC);
        vC = (1.0f - vC);
        M(f32, a0, 0x38) = (1.2e+02f - (vC * 4e+01f));
        M(f32, a0, 0x58) = ((vC * 3e+02f) + 4e+01f);
        M(s32, a1, 0x4)++;
    }
}
