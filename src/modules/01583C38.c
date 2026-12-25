#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];

f32 func_01583C38(s32 a0, s32 a1) {
    if (a1 < M(s32, a0, 0x28)) {
        return 0.0f;
    } else if (a1 < M(s32, a0, 0x2c)) {
        return (1.0f - (((*(f32 (**)(s32))D_00100598)((((a1 - (M(s32, a0, 0x28))) * 0x8000) / ((M(s32, a0, 0x2c)) - (M(s32, a0, 0x28))))) * 0.5f) + 0.5f));
    } else if (a1 < M(s32, a0, 0x30)) {
        return 1.0f;
    } else if (a1 < M(s32, a0, 0x34)) {
        return (((*(f32 (**)(s32))D_00100598)((((a1 - (M(s32, a0, 0x30))) * 0x8000) / ((M(s32, a0, 0x34)) - (M(s32, a0, 0x30))))) * 0.5f) + 0.5f);
    } else {
        return 0.0f;
    }
}
