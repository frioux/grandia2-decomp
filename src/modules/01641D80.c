#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];

f32 func_01641D80(s32 a0, s32 a1) {
    if (a1 < M(s32, a0, 0x48)) {
        return 0.0f;
        return;
    }
    if (a1 < M(s32, a0, 0x4c)) {
        return (((*(f32 (**)(s32))D_00100598)(((s32)((((f32)(a1 - (M(s32, a0, 0x48)))) / ((f32)((M(s32, a0, 0x4c)) - (M(s32, a0, 0x48))))) * 32768.0f))) * -0.5f) + 0.5f);
        return;
    }
    if (a1 < M(s32, a0, 0x50)) {
        return (((*(f32 (**)(s32))D_00100598)(((s32)((((f32)(a1 - (M(s32, a0, 0x4c)))) / ((f32)((M(s32, a0, 0x50)) - (M(s32, a0, 0x4c))))) * 32768.0f))) * 0.5f) + 0.5f);
        return;
    }
    return 0.0f;
}
