#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

f32 func_015842F0(s32 a0, s32 a1) {
    if (a1 < M(s32, a0, 0x74)) {
        return 1.0f;
        return;
    }
    if (a1 < M(s32, a0, 0x78)) {
        return (((((f32)(a1 - (M(s32, a0, 0x74)))) / ((f32)((M(s32, a0, 0x78)) - (M(s32, a0, 0x74))))) * 3.0f) + 1.0f);
        return;
    }
    return 4.0f;
}
