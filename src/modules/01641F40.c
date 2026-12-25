#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];

f32 func_01641F40(s32 a0, s32 a1) {
    if (a1 < M(s32, a0, 0x3c)) {
        return 0.0f;
    } else if (a1 < M(s32, a0, 0x40)) {
        return (((*(f32 (**)(s32))D_00100598)(((s32)((((f32)(a1 - (M(s32, a0, 0x3c)))) / ((f32)((M(s32, a0, 0x40)) - (M(s32, a0, 0x3c))))) * 32768.0f))) * -0.5f) + 0.5f);
    } else if (a1 < M(s32, a0, 0x44)) {
        return (((*(f32 (**)(s32))D_00100598)(((s32)((((f32)(a1 - (M(s32, a0, 0x40)))) / ((f32)((M(s32, a0, 0x44)) - (M(s32, a0, 0x40))))) * 32768.0f))) * 0.5f) + 0.5f);
    } else {
        return 0.0f;
    }
}
