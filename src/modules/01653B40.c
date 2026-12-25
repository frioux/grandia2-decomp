#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

f32 func_01653B40(s32 a0, s32 a1) {
    if (a1 < M(s32, a0, 0x60)) {
        return 2.0f;
        return;
    }
    if (a1 < M(s32, a0, 0x64)) {
        return (2.0f - ((((f32)(a1 - (M(s32, a0, 0x60)))) / ((f32)((M(s32, a0, 0x64)) - (M(s32, a0, 0x60))))) * 2.0f));
        return;
    }
    return 0.0f;
}
