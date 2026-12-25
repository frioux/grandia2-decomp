#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_0010190C[];
extern u8 D_001082F8[];

void func_019404D0(s32 a0, s32 a1) {
    s32 v8;
    if (!M(s32, a1, 0x8)) {
        v8 = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)D_001082F8)) + 128);
        M(f32, a0, 0x58) = 5e+02f;
        M(f32, a0, 0x34) = *(f32 *)v8;
        M(f32, a0, 0x38) = 7e+01f;
        M(f32, a0, 0x3c) = M(f32, v8, 0x8);
        M(s32, a0, 0x4c) = 0x3000;
        M(s32, a0, 0x50) = ((((s32)((((double)((*(f32 (**)(f32, f32))D_0010190C)(*(f32 *)v8, M(f32, v8, 0x8)))) * 65536.0) / 6.283184)) + 0x9000) & 0xffff);
        M(s32, a0, 0x54) = -0x600;
        M(s32, a1, 0x8)++;
    }
}
