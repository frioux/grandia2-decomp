#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_01712038(s32 a0) {
    s32 v4;
    s32 v8;
    v8 = (a0 + 0xa40);
    v4 = 0;
    for (; v4 < 160; v4 = (v4 + 1), v8 = (v8 + 32)) {
        if (*(f32 *)v8 <= 0.0f) continue;
        M(f32, v8, 0x8) = (M(f32, v8, 0x8) + M(f32, v8, 0x14));
        M(f32, v8, 0xc) = (M(f32, v8, 0xc) + M(f32, v8, 0x18));
        M(f32, v8, 0x10) = (M(f32, v8, 0x10) + M(f32, v8, 0x1c));
        if (M(s32, v8, 0x4) > 0) {
            M(s32, v8, 0x4)--;
        } else {
            *(f32 *)v8 = (*(f32 *)v8 - 0.0625f);
        }
    }
}
