#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

f32 func_015B2B50(s32 a0, s32 a1) {
    f32 v8;
    if (a1 < M(s32, a0, 0x5c)) {
        return 0.0f;
    } else if (a1 < M(s32, a0, 0x60)) {
        v8 = (((f32)(a1 - (M(s32, a0, 0x5c)))) / ((f32)((M(s32, a0, 0x60)) - (M(s32, a0, 0x5c)))));
        return ((v8 * v8) * 0.5f);
    } else if (a1 < M(s32, a0, 0x64)) {
        v8 = (1.0f - (((f32)(a1 - (M(s32, a0, 0x60)))) / ((f32)((M(s32, a0, 0x64)) - (M(s32, a0, 0x60))))));
        return (1.0f - ((v8 * v8) * 0.5f));
    } else if (a1 < M(s32, a0, 0x68)) {
        v8 = (((f32)(a1 - (M(s32, a0, 0x64)))) / ((f32)((M(s32, a0, 0x68)) - (M(s32, a0, 0x64)))));
        return (1.0f - (v8 * v8));
    } else {
        return 0.0f;
    }
}
