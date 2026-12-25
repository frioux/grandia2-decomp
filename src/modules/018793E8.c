#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_018793E8(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 0x1b8);
    v8 = 0;
    while (v8 < 2) {
        if (*(f32 *)v4 <= 0.0f) {
        } else {
            *(f32 *)v4 = (*(f32 *)v4 - 0.03125f);
            M(f32, v4, 0x10) = (M(f32, v4, 0x10) + 0.009375f);
            M(f32, v4, 0x14) = (M(f32, v4, 0x14) - 0.015625f);
        }
        v8 = (v8 + 1);
        v4 = (v4 + 24);
    }
}
