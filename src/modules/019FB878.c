#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108114[];

void func_019FB878(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 92);
    *(s32 *)v8 = 1;
    M(s32, v8, 0x4) = 0;
    vC = (*(s32 (**)(s32, s32))D_00108114)(*(s32 *)a0, 56);
    M(f32, v8, 0x8) = *(f32 *)vC;
    M(f32, v8, 0xc) = M(f32, vC, 0x4);
    M(f32, v8, 0x10) = M(f32, vC, 0x8);
    M(s32, v8, 0x18) = ((M(s32, a0, 0xa8)) - 0x600);
    M(f32, v8, 0x14) = -2e+01f;
    M(s32, v8, 0x1c) = 0;
    M(s32, v8, 0x20) = 0;
    M(s32, M(s32, v4, 0x24), 0x1c) = 0xc00;
}
