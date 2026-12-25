#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_019A9838(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 0x1bb8);
    v8 = 0;
    while (v8 < 0x100) {
        if (*(f32 *)v4 <= 0.0f) {
        } else {
            M(f32, v4, 0x4) = (M(f32, v4, 0x4) + M(f32, v4, 0x10));
            M(f32, v4, 0x8) = (M(f32, v4, 0x8) + M(f32, v4, 0x14));
            M(f32, v4, 0xc) = (M(f32, v4, 0xc) + M(f32, v4, 0x18));
            M(f32, v4, 0x14) = (M(f32, v4, 0x14) - 2.0f);
            *(f32 *)v4 = (*(f32 *)v4 - 0.041666668f);
        }
        v8 = (v8 + 1);
        v4 = (v4 + 28);
    }
}
