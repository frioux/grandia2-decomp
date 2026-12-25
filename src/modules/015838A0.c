#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];

f32 func_015838A0(s32 a0, s32 a1) {
    if (a1 < *(s32 *)a0) {
        return 0.0f;
    } else if (a1 < M(s32, a0, 0x4)) {
        return (1.0f - (((*(f32 (**)(s32))D_00100598)((((a1 - (*(s32 *)a0)) * 0x8000) / ((M(s32, a0, 0x4)) - (*(s32 *)a0)))) * 0.5f) + 0.5f));
    } else if (a1 < M(s32, a0, 0x8)) {
        return 1.0f;
    } else if (a1 < M(s32, a0, 0xc)) {
        return (((*(f32 (**)(s32))D_00100598)((((a1 - (M(s32, a0, 0x8))) * 0x8000) / ((M(s32, a0, 0xc)) - (M(s32, a0, 0x8))))) * 0.5f) + 0.5f);
    } else {
        return 0.0f;
    }
}
