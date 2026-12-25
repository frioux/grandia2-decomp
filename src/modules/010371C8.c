#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_010371C8(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = ((M(s32, a0, 0x118)) + 40);
    v8 = 0;
    while (v8 < 128) {
        if (*(f32 *)v4 <= 0.0f) {
        } else {
            *(f32 *)v4 = (*(f32 *)v4 - 0.03125f);
            M(f32, v4, 0x4) = (M(f32, v4, 0x4) + M(f32, v4, 0x10));
            M(f32, v4, 0x8) = (M(f32, v4, 0x8) + M(f32, v4, 0x14));
            M(f32, v4, 0xc) = (M(f32, v4, 0xc) + M(f32, v4, 0x18));
        }
        v8 = (v8 + 1);
        v4 = (v4 + 28);
    }
}
