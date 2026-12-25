#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_01791508(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    v8 = M(s32, a0, 0x14);
    vC = (v8 + 72);
    *(s32 *)vC = 1;
    M(s32, vC, 0x4) = 0;
    M(f32, vC, 0x8) = *(f32 *)a1;
    M(s32, vC, 0xc) = 0;
    M(f32, vC, 0x10) = M(f32, a1, 0x8);
    M(s32, vC, 0x14) = 0;
    M(f32, vC, 0x18) = 0.7f;
    M(s32, vC, 0x1c) = 0;
}
