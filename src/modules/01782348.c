#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00101970[];
extern u8 D_00108140[];

void func_01782348(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    v8 = M(s32, a0, 0x14);
    vC = (v8 + 44);
    *(s32 *)vC = 1;
    M(s32, vC, 0x8) = 0;
    M(s32, vC, 0x4) = 0;
    M(f32, vC, 0xc) = *(f32 *)a1;
    M(f32, vC, 0x10) = M(f32, a1, 0x4);
    M(f32, vC, 0x14) = M(f32, a1, 0x8);
    M(f32, vC, 0x18) = 5e+02f;
    M(f32, vC, 0x1c) = 6e+02f;
    M(s32, vC, 0x20) = 0;
    M(s32, vC, 0x24) = 0;
    M(f32, vC, 0x28) = 1.0f;
    M(s32, vC, 0x30) = ((s32)(((((f32)((*(s32 (**)(void))D_00101970)())) / 32768.0f) * 56.0f) + 8.0f));
    M(s32, vC, 0x2c) = 0;
    M(s32, vC, 0x34) = (*(s32 (**)(s32, s32))D_00108140)(0x7cc, 0);
}
