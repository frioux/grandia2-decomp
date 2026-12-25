#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001005C4[];
extern u8 D_001082F8[];

void func_01067410(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    f32 v10;
    if (!M(s32, a1, 0x8)) {
        M(s32, a0, 0x4c) = 0x2900;
        M(s32, a0, 0x50) = (((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x1400) & 0xffff);
        M(s32, a1, 0x8)++;
    }
    v8 = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)D_001082F8)) + 128);
    vC = ((M(s32, a1, 0xc)) + 128);
    v10 = (*(f32 (**)(s32, s32))D_001005C4)(vC, v8);
    M(f32, a0, 0x58) = ((v10 * 0.3f) + 512.0f);
    M(f32, a0, 0x34) = ((*(f32 *)v8 + *(f32 *)vC) * 0.5f);
    M(f32, a0, 0x3c) = ((M(f32, v8, 0x8) + M(f32, vC, 0x8)) * 0.5f);
}
