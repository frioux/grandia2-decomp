#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108114[];

void func_019FC1F0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 0x380);
    *(f32 *)v8 = 0.0625f;
    M(f32, v8, 0x8) = 0.5f;
    vC = (*(s32 (**)(s32, s32))D_00108114)(*(s32 *)a0, 54);
    M(f32, v8, 0xc) = *(f32 *)vC;
    M(f32, v8, 0x10) = M(f32, vC, 0x8);
    M(s32, v8, 0x4) = 1;
}
