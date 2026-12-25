#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010190C[];
extern u8 D_001082F8[];

void func_018C8FE0(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    if (!M(s32, a1, 0x8)) {
        v8 = ((M(s32, a1, 0xc)) + 128);
        vC = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)D_001082F8)) + 128);
        v10 = ((s32)((((double)((*(f32 (**)(f32, f32))D_0010190C)((*(f32 *)v8 - *(f32 *)vC), (M(f32, v8, 0x8) - M(f32, vC, 0x8))))) * 65536.0) / 6.283184));
        M(f32, a0, 0x58) = 7e+02f;
        M(f32, a0, 0x38) = 5e+02f;
        M(s32, a0, 0x4c) = 0x3100;
        M(s32, a0, 0x50) = (v10 + 0x2800);
        M(s32, a1, 0x8)++;
    }
}
