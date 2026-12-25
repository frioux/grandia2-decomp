#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_0100E2E0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 0x13c);
    vC = 0;
    while (vC < 0x100) {
        if (*(f32 *)v8 <= 0.0f) {
        } else {
            *(f32 *)v8 = (*(f32 *)v8 - 0.02f);
            M(f32, v8, 0x8) = (M(f32, v8, 0x8) + M(f32, v8, 0x10));
            M(f32, v8, 0x10) = (M(f32, v8, 0x10) + 0.5f);
        }
        vC = (vC + 1);
        v8 = (v8 + 32);
    }
}
