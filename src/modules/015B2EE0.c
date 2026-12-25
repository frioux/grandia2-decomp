#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

f32 func_015B2EE0(s32 a0, s32 a1) {
    f32 v8;
    if (a1 < M(s32, a0, 0x80)) {
        return 0.0f;
        return;
    }
    if (a1 < M(s32, a0, 0x84)) {
        v8 = (1.0f - (((f32)(a1 - (M(s32, a0, 0x80)))) / ((f32)((M(s32, a0, 0x84)) - (M(s32, a0, 0x80))))));
        return (1.0f - (v8 * v8));
        return;
    }
    if (a1 < M(s32, a0, 0x88)) {
        return 1.0f;
        return;
    }
    if (a1 < M(s32, a0, 0x8c)) {
        v8 = (((f32)(a1 - (M(s32, a0, 0x88)))) / ((f32)((M(s32, a0, 0x8c)) - (M(s32, a0, 0x88)))));
        return (1.0f - (v8 * v8));
        return;
    }
    return 0.0f;
}
