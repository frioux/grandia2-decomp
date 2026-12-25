#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108114[];

void func_01077240(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 24);
    *(f32 *)v4 = 1.0f;
    M(f32, v4, 0x4) = 0.5f;
    M(s32, v4, 0x14) = 0;
    v8 = (*(s32 (**)(s32, s32))D_00108114)(*(s32 *)a0, 23);
    M(f32, v4, 0x8) = *(f32 *)v8;
    M(s32, v4, 0xc) = 0;
    M(f32, v4, 0x10) = M(f32, v8, 0x8);
}
