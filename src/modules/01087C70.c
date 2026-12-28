#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01087C70(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 32);
    vC = 0;
    while (vC < 4) {
        if (*(f32 *)v8 <= 0.0f) break;
        vC = (vC + 1);
        v8 = (v8 + 36);
    }
    if (vC >= 4) return;
    *(f32 *)v8 = M(f32, v8, 0x4) = 0.1f;
    M(s32, v8, 0x8) = 1;
    M(f32, v8, 0xc) = M(f32, a0, 0x80);
    M(f32, v8, 0x10) = 3e+01f;
    M(f32, v8, 0x14) = M(f32, a0, 0x88);
    M(s32, v8, 0x18) = 0;
    switch (M(s32, v4, 0x1c)) {
    case 0:
        M(s32, v8, 0x1c) = ((M(s32, a0, 0xa8)) + 0x333);
        M(s32, v8, 0x20) = -0x1ccc;
        break;
    case 1:
        M(s32, v8, 0x1c) = ((M(s32, a0, 0xa8)) + 0x666);
        M(s32, v8, 0x20) = 0x2000;
        break;
    case 2:
        M(s32, v8, 0x1c) = ((M(s32, a0, 0xa8)) - 0x999);
        M(s32, v8, 0x20) = -0x1999;
        break;
    default:
        M(s32, v8, 0x1c) = ((M(s32, a0, 0xa8)) + 0x333);
        M(s32, v8, 0x20) = -0xccc;
        break;
    }
    M(s32, v4, 0x1c)++;
    (*(s32 (**)(s32, s32, s32, s32))func_00117848Slot)(1, 0x80ffffff, 0xffffff, 16);
}
