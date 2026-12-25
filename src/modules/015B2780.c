#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

f32 func_015B2780(s32 a0, s32 a1) {
    f32 v8;
    if (a1 < M(s32, a0, 0x10)) {
        if (a1 < M(s32, a0, 0x4)) {
            return 0.0f;
        } else if (a1 < M(s32, a0, 0x8)) {
            v8 = (((f32)(a1 - (M(s32, a0, 0x4)))) / ((f32)((M(s32, a0, 0x8)) - (M(s32, a0, 0x4)))));
            return ((v8 * v8) * 0.5f);
        } else if (a1 < M(s32, a0, 0xc)) {
            v8 = (1.0f - (((f32)(a1 - (M(s32, a0, 0x8)))) / ((f32)((M(s32, a0, 0xc)) - (M(s32, a0, 0x8))))));
            return (1.0f - ((v8 * v8) * 0.5f));
        } else {
            return 1.0f;
        }
    } else if (a1 < M(s32, a0, 0x14)) {
        v8 = (((f32)(a1 - (M(s32, a0, 0x10)))) / ((f32)((M(s32, a0, 0x14)) - (M(s32, a0, 0x10)))));
        return (((1.0f - (v8 * v8)) * 0.5f) + 0.5f);
    } else if (a1 < M(s32, a0, 0x18)) {
        v8 = (1.0f - (((f32)(a1 - (M(s32, a0, 0x14)))) / ((f32)((M(s32, a0, 0x18)) - (M(s32, a0, 0x14))))));
        return ((v8 * v8) * 0.5f);
    } else {
        return 0.0f;
    }
}
