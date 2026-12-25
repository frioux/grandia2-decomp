#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010190C[];
extern u8 D_001082F8[];

void func_01067278(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    if (!M(s32, a1, 0x8)) {
        v8 = ((M(s32, a1, 0xc)) + 128);
        vC = ((s32)((((double)((*(f32 (**)(f32, f32))D_0010190C)((M(f32, (((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)D_001082F8)), 0x80) - M(f32, M(s32, a1, 0xc), 0x80)), (M(f32, (((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)D_001082F8)), 0x88) - M(f32, M(s32, a1, 0xc), 0x88))))) * 65536.0) / 6.283184));
        M(f32, a0, 0x58) = 3e+02f;
        M(f32, a0, 0x34) = *(f32 *)v8;
        M(f32, a0, 0x38) = 1e+02f;
        M(f32, a0, 0x3c) = M(f32, v8, 0x8);
        M(s32, a0, 0x4c) = 0x4800;
        M(s32, a0, 0x50) = ((vC - 0x6800) & 0xffff);
        M(s32, a0, 0x54) = -0x400;
        M(s32, a1, 0x8)++;
    }
}
