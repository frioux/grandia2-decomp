#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

f32 func_016539A8(s32 a0, s32 a1) {
    f32 v8;
    if (a1 < M(s32, a0, 0x18)) {
        return 0.0f;
    } else if (a1 < M(s32, a0, 0x1c)) {
        v8 = (((f32)(a1 - (M(s32, a0, 0x18)))) / ((f32)((M(s32, a0, 0x1c)) - (M(s32, a0, 0x18)))));
        return (v8 * v8);
    } else if (a1 < M(s32, a0, 0x20)) {
        return 1.0f;
    } else if (a1 < M(s32, a0, 0x24)) {
        v8 = (((f32)(a1 - (M(s32, a0, 0x20)))) / ((f32)((M(s32, a0, 0x24)) - (M(s32, a0, 0x20)))));
        return (1.0f - (v8 * v8));
    } else {
        return 0.0f;
    }
}
