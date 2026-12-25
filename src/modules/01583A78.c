#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];

f32 func_01583A78(s32 a0, s32 a1) {
    if (a1 < M(s32, a0, 0x10)) {
        return 0.0f;
    } else if (a1 < M(s32, a0, 0x14)) {
        return (1.0f - (((*(f32 (**)(s32))D_00100598)((((a1 - (M(s32, a0, 0x10))) * 0x8000) / ((M(s32, a0, 0x14)) - (M(s32, a0, 0x10))))) * 0.5f) + 0.5f));
    } else if (a1 < M(s32, a0, 0x18)) {
        return 1.0f;
    } else if (a1 < M(s32, a0, 0x1c)) {
        return (((((f32)(a1 - (M(s32, a0, 0x18)))) / ((f32)((M(s32, a0, 0x1c)) - (M(s32, a0, 0x18))))) * 9.0f) + 1.0f);
    } else {
        return 0.0f;
    }
}
