#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_01057B58(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 0x110);
    v8 = 0;
    while (v8 < 128) {
        if (*(f32 *)v4 <= 0.0f) {
        } else {
            *(f32 *)v4 = (*(f32 *)v4 - 0.010416667f);
            M(f32, v4, 0x4) = (M(f32, v4, 0x4) + 0.5f);
            M(f32, v4, 0x8) = (M(f32, v4, 0x8) + M(f32, v4, 0x10));
            M(f32, v4, 0x10) = (M(f32, v4, 0x10) - 0.03f);
            M(f32, v4, 0x14) = (M(f32, v4, 0x14) - 0.00625f);
            if (M(f32, v4, 0x14) <= 0.0f) {
                *(s32 *)v4 = 0;
            }
        }
        v8 = (v8 + 1);
        v4 = (v4 + 28);
    }
}
