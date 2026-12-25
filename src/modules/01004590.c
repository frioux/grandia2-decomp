#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108140[];

void func_01004590(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 0x154);
    *(s32 *)v8 = 1;
    M(s32, v8, 0x4) = 0;
    M(s32, v8, 0x8) = 0;
    M(s32, v8, 0xc) = 0;
    M(f32, v8, 0x10) = M(f32, v8, 0x14) = 0.0f;
    M(s32, v8, 0x28) = (*(s32 (**)(s32, s32))D_00108140)(0x202, 0);
}
