#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_019A92F0(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 0x13b8);
    v8 = 0;
    while (v8 < 128) {
        if (*(f32 *)v4 <= 0.0f) {
        } else {
            *(f32 *)v4 = (*(f32 *)v4 - 0.083333336f);
            M(f32, v4, 0x4) = (M(f32, v4, 0x4) + 0.083333336f);
        }
        v8 = (v8 + 1);
        v4 = (v4 + 16);
    }
}
