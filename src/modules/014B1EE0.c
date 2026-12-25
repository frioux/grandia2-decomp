#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108114[];
extern u8 D_001082F8[];

void func_014B1EE0(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    if (!M(s32, a1, 0x8)) {
        v8 = ((((M(s32, M(s32, a1, 0xc), 0x4)) * 0x254) + (*(s32 *)D_001082F8)) + 128);
        vC = (*(s32 (**)(s32, s32))D_00108114)(M(s32, M(s32, a1, 0xc), 0x4), 1);
        M(f32, a0, 0x58) = 4.8e+02f;
        M(f32, a0, 0x34) = *(f32 *)vC;
        M(f32, a0, 0x38) = (M(f32, v8, 0x4) + 1e+02f);
        M(f32, a0, 0x3c) = M(f32, vC, 0x8);
        M(s32, a0, 0x4c) = 0x2800;
        M(s32, a0, 0x50) = (((M(s32, M(s32, a1, 0xc), 0xa8)) + 0xb000) & 0xffff);
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
}
