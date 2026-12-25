#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];
extern u8 D_001082F8[];

void func_015A2210(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    f32 v10;
    M(s32, a1, 0x4)++;
    switch (M(s32, a1, 0x8)) {
    case 0:
        v8 = ((M(s32, a1, 0xc)) + 128);
        M(f32, a0, 0x58) = 512.0f;
        M(f32, a0, 0x34) = *(f32 *)v8;
        M(f32, a0, 0x38) = (M(f32, v8, 0x4) + 1e+02f);
        M(f32, a0, 0x3c) = M(f32, v8, 0x8);
        M(s32, a0, 0x4c) = 0x4000;
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
        break;
    case 1:
        M(s32, a1, 0x4) = 0;
        break;
    case 2:
        if (M(s32, a1, 0x4) < 61) {
            v8 = ((M(s32, a1, 0xc)) + 128);
            vC = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)D_001082F8)) + 128);
            v10 = (((*(f32 (**)(s32))D_00100598)((((M(s32, a1, 0x4)) * 0x8000) / 60)) * 0.5f) + 0.5f);
            M(f32, a0, 0x34) = (*(f32 *)vC + ((*(f32 *)v8 - *(f32 *)vC) * v10));
            M(f32, a0, 0x38) = (M(f32, vC, 0x4) + ((M(f32, v8, 0x4) - M(f32, vC, 0x4)) * v10));
            M(f32, a0, 0x3c) = (M(f32, vC, 0x8) + ((M(f32, v8, 0x8) - M(f32, vC, 0x8)) * v10));
        } else {
            M(s32, a1, 0x8)++;
        }
        break;
    }
}
