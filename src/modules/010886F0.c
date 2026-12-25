#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];
extern u8 D_001082F8[];

void func_010886F0(s32 a0, s32 a1) {
    s32 v8;
    if (!M(s32, a1, 0x8)) {
        v8 = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)D_001082F8)) + 128);
        M(s32, a0, 0x4c) = 0x4400;
        M(s32, a0, 0x54) = -0x800;
        M(s32, a0, 0x50) = ((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x6200);
        M(f32, a0, 0x34) = *(f32 *)v8;
        M(f32, a0, 0x3c) = M(f32, v8, 0x8);
        M(f32, a0, 0x58) = 3.4e+02f;
        M(s32, a1, 0x4) = 32;
        M(s32, a1, 0x8)++;
    }
    M(f32, a0, 0x38) = (1.8e+02f - ((*(f32 (**)(s32))D_00100598)(((M(s32, a1, 0x4)) * 0x200)) * 6e+01f));
    if (M(s32, a1, 0x4) > 0) {
        M(s32, a1, 0x4)--;
    }
}
