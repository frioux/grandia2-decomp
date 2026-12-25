#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

f32 func_015B2D60(s32 a0, s32 a1) {
    f32 v8;
    if (a1 < M(s32, a0, 0x74)) {
        return 0.0f;
    } else if (a1 < M(s32, a0, 0x78)) {
        v8 = (1.0f - (((f32)(a1 - (M(s32, a0, 0x74)))) / ((f32)((M(s32, a0, 0x78)) - (M(s32, a0, 0x74))))));
        return (1.0f - (v8 * v8));
    } else if (a1 < M(s32, a0, 0x7c)) {
        v8 = (((f32)(a1 - (M(s32, a0, 0x78)))) / ((f32)((M(s32, a0, 0x7c)) - (M(s32, a0, 0x78)))));
        return ((v8 * v8) + 1.0f);
    } else {
        return 2.0f;
    }
}
