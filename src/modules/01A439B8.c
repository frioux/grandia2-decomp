#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_01A439B8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 84);
    vC = 0;
    while (vC < 64) {
        if (*(f32 *)v8 <= 0.0f) {
        } else {
            *(f32 *)v8 = (*(f32 *)v8 - 0.002f);
            M(f32, v8, 0x8) = (M(f32, v8, 0x8) + M(f32, v8, 0x10));
            M(f32, v8, 0x10) = (M(f32, v8, 0x10) + 0.5f);
            if (8e+02f < M(f32, v8, 0x8)) {
                *(s32 *)v8 = 0;
            }
        }
        vC = (vC + 1);
        v8 = (v8 + 32);
    }
}
