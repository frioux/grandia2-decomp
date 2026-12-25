#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];
extern u8 D_00100A44[];
extern u8 D_001082F8[];

void func_011323D8(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    switch (M(s32, a1, 0x8)) {
    case 0:
        *(s32 *)a1 = ((*(s32 *)a1) | 0x2000);
        M(s32, a0, 0x54) = -0x800;
        M(s32, a1, 0x8)++;
    case 1:
        v8 = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)D_001082F8)) + 128);
        vC = ((M(s32, a1, 0xc)) + 128);
        M(f32, a0, 0x34) = *(f32 *)v8;
        M(f32, a0, 0x38) = (M(f32, v8, 0x4) + 1e+02f);
        M(f32, a0, 0x3c) = M(f32, v8, 0x8);
        M(f32, a0, 0x40) = (*(f32 *)vC + ((*(f32 (**)(s32))D_00100A44)(((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x1000)) * 1024.0f));
        M(f32, a0, 0x44) = 3e+02f;
        M(f32, a0, 0x48) = (M(f32, vC, 0x8) + ((*(f32 (**)(s32))D_00100598)(((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x1000)) * 1024.0f));
        break;
    }
}
