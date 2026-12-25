#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100A4C[];

void func_01064F80(s32 a0, s32 a1) {
    s32 v8;
    if (!M(s32, a1, 0x8)) {
        v8 = ((M(s32, a1, 0xc)) + 128);
        M(f32, a0, 0x58) = ((*(f32 (**)(f32))D_00100A4C)(((*(f32 *)v8 * *(f32 *)v8) + (M(f32, v8, 0x8) * M(f32, v8, 0x8)))) + 9e+02f);
        M(s32, a1, 0x8)++;
    }
}
