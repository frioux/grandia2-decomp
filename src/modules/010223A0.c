#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];

void func_010223A0(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 80);
    *(s32 *)v8 = 1;
    M(s32, v8, 0x4) = 0;
    M(f32, v8, 0x8) = 1.0f;
    M(f32, v8, 0x18) = 45.0f;
    M(f32, v8, 0x1c) = 5e+01f;
    M(f32, v8, 0xc) = M(f32, v4, 0x38);
    M(f32, v8, 0x10) = M(f32, v4, 0x3c);
    M(f32, v8, 0x14) = M(f32, v4, 0x40);
    M(s32, v8, 0x20) = ((s32)(((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) - 0.5f) * 8192.0f));
}
