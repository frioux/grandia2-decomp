#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100A4C[];
extern u8 D_0010190C[];
extern u8 D_001082F8[];

void func_01055F18(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    switch (M(s32, a1, 0x8)) {
    case 0:
        M(f32, a0, 0x38) = 1e+02f;
        M(s32, a0, 0x4c) = 0x3c00;
        M(s32, a0, 0x54) = 0x71c;
        M(s32, a1, 0x8)++;
    case 1:
        v8 = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)D_001082F8)) + 128);
        vC = ((M(s32, a1, 0xc)) + 128);
        M(f32, a0, 0x58) = (((*(f32 (**)(f32))D_00100A4C)((((*(f32 *)v8 - *(f32 *)vC) * (*(f32 *)v8 - *(f32 *)vC)) + ((M(f32, v8, 0x8) - M(f32, vC, 0x8)) * (M(f32, v8, 0x8) - M(f32, vC, 0x8))))) / 1.4f) + 128.0f);
        M(f32, a0, 0x34) = ((*(f32 *)v8 + *(f32 *)vC) / 2.0f);
        M(f32, a0, 0x3c) = ((M(f32, v8, 0x8) + M(f32, vC, 0x8)) / 2.0f);
        M(s32, a0, 0x50) = ((((s32)((((double)((*(f32 (**)(f32, f32))D_0010190C)((*(f32 *)v8 - *(f32 *)vC), (M(f32, v8, 0x8) - M(f32, vC, 0x8))))) * 65536.0) / 6.283184)) + 0x4800) & 0xffff);
        if (((M(s32, a0, 0x50) < 0x4000) || (0xc000 < M(s32, a0, 0x50)))) {
            M(s32, a0, 0x50) = (((M(s32, a0, 0x50)) + 0x8000) & 0xffff);
        }
        if (M(s32, M(s32, a1, 0xc), 0x50) >= 2) {
            if (0x7fff >= (((M(s32, M(s32, a1, 0xc), 0xa8)) - (M(s32, a0, 0x50))) & 0xffff)) {
                M(s32, a1, 0x8) = 2;
            } else {
                M(s32, a1, 0x8) = 3;
            }
        }
        break;
    case 2:
        M(f32, a0, 0x58) = (M(f32, a0, 0x58) + 1.0f);
        M(s32, a0, 0x50) = ((M(s32, a0, 0x50)) + 128);
        break;
    case 3:
        M(f32, a0, 0x58) = (M(f32, a0, 0x58) + 0.5f);
        M(s32, a0, 0x50) = ((M(s32, a0, 0x50)) - 128);
        break;
    }
}
