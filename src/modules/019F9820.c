#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void func_019F9820(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 60);
    if (*(s32 *)v8 <= 0) return;
    if (!(!(M(f32, v8, 0x4) < 1.0f) || !(9.0f <= M(f32, v8, 0x18)))) {
        M(f32, v8, 0x4) = (M(f32, v8, 0x4) + 0.0625f);
        if (1.0f < M(f32, v8, 0x4)) {
            M(f32, v8, 0x4) = 1.0f;
        }
    }
    M(f32, v8, 0x18) = (M(f32, v8, 0x18) + 0.5f);
    if (M(f32, v8, 0x18) >= (((f32)((u32)(M(s32, M(s32, v4, 0x30), 0x4)))) - 1.0f)) {
        *(s32 *)v8 = 0;
    }
    if (0.0f < M(f32, v8, 0x1c)) {
        M(f32, v8, 0x20) = (M(f32, v8, 0x20) + 0.015625f);
        if (1.25f <= M(f32, v8, 0x20)) {
            M(f32, v8, 0x1c) = (M(f32, v8, 0x1c) - 0.03125f);
        }
    }
}
