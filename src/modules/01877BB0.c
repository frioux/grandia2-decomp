#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108114[];
extern u8 D_001082F8[];

void func_01877BB0(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    if (!M(s32, a1, 0x8)) {
        v8 = (*(s32 (**)(s32, s32))D_00108114)(4, 57);
        vC = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)D_001082F8)) + 128);
        M(f32, a0, 0x58) = 1.2e+03f;
        M(s32, a0, 0x54) = 0;
        if (0x8000 < (((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x4000) & 0xffff)) {
            M(f32, a0, 0x34) = ((*(f32 *)v8 + *(f32 *)vC) * 0.5f);
            M(f32, a0, 0x38) = M(f32, v8, 0x4);
            M(f32, a0, 0x3c) = ((M(f32, v8, 0x8) + M(f32, vC, 0x8)) * 0.5f);
            M(s32, a0, 0x4c) = 0x2000;
            M(s32, a0, 0x50) = M(s32, M(s32, a1, 0xc), 0xa8);
        } else {
            M(f32, a0, 0x34) = *(f32 *)v8;
            M(f32, a0, 0x38) = M(f32, v8, 0x4);
            M(f32, a0, 0x3c) = M(f32, v8, 0x8);
            M(s32, a0, 0x4c) = 0x4000;
            M(s32, a0, 0x50) = (((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x8000) & 0xffff);
        }
        M(s32, a1, 0x8)++;
    }
}
