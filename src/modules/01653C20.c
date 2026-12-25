#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

f32 func_01653C20(s32 a0, s32 a1) {
    f32 v8;
    if (a1 < M(s32, a0, 0x68)) {
        return 0.0f;
        return;
    }
    if (a1 < M(s32, a0, 0x6c)) {
        v8 = (((f32)(a1 - (M(s32, a0, 0x68)))) / ((f32)((M(s32, a0, 0x6c)) - (M(s32, a0, 0x68)))));
        return ((v8 * v8) * 0.5f);
        return;
    }
    if (a1 < M(s32, a0, 0x70)) {
        v8 = (1.0f - (((f32)(a1 - (M(s32, a0, 0x6c)))) / ((f32)((M(s32, a0, 0x70)) - (M(s32, a0, 0x6c))))));
        return (1.0f - ((v8 * v8) * 0.5f));
        return;
    }
    if (a1 < M(s32, a0, 0x74)) {
        v8 = (((f32)(a1 - (M(s32, a0, 0x70)))) / ((f32)((M(s32, a0, 0x74)) - (M(s32, a0, 0x70)))));
        return (1.0f - (v8 * v8));
        return;
    }
    return 0.0f;
}
