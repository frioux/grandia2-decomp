#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_01782078(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    v8 = M(s32, a0, 0x14);
    vC = (v8 + 100);
    v10 = 0;
    while (v10 < 2) {
        *(s32 *)vC = 1;
        M(s32, vC, 0x4) = 0;
        M(f32, vC, 0x8) = 1.0f;
        M(f32, vC, 0xc) = *(f32 *)a1;
        M(f32, vC, 0x10) = M(f32, a1, 0x4);
        M(f32, vC, 0x14) = M(f32, a1, 0x8);
        M(s32, vC, 0x20) = (v10 * 0x4000);
        M(s32, vC, 0x1c) = 0;
        M(s32, vC, 0x18) = ((M(s32, M(s32, a0, 0x18), 0xa8)) + 0x3800);
        v10 = (v10 + 1);
        vC = (vC + 36);
    }
}
