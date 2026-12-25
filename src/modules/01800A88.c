#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];
extern u8 D_00100A44[];
extern u8 D_001082F8[];

void func_01800A88(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    if (!M(s32, a1, 0x8)) {
        v8 = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)D_001082F8)) + 128);
        vC = ((M(s32, a1, 0xc)) + 128);
        v10 = M(s32, M(s32, a1, 0xc), 0xa8);
        M(f32, a0, 0x58) = 4.8e+02f;
        M(f32, a0, 0x34) = (*(f32 *)vC + ((*(f32 (**)(s32))D_00100A44)(v10) * 1.6e+02f));
        M(f32, a0, 0x38) = (M(f32, vC, 0x4) + 7e+01f);
        M(f32, a0, 0x3c) = (M(f32, vC, 0x8) + ((*(f32 (**)(s32))D_00100598)(v10) * 1.6e+02f));
        M(s32, a0, 0x4c) = 0x3b00;
        M(s32, a0, 0x50) = (v10 + 0x1800);
        M(s32, a0, 0x54) = 0xf980;
        M(s32, a1, 0x8)++;
    }
}
