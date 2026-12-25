#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];

f32 func_01583F30(s32 a0, s32 a1) {
    if (a1 < M(s32, a0, 0x38)) {
        return 1.0f;
    } else if (a1 < M(s32, a0, 0x3c)) {
        return ((1.0f - (((*(f32 (**)(s32))D_00100598)((((a1 - (M(s32, a0, 0x38))) * 0x8000) / ((M(s32, a0, 0x3c)) - (M(s32, a0, 0x38))))) * 0.5f) + 0.5f)) + 1.0f);
    } else {
        return 2.0f;
    }
}
