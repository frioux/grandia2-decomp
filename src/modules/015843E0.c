#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00100598[];

f32 func_015843E0(s32 a0, s32 a1) {
    if (*(s32 *)a1 < M(s32, a0, 0x80)) {
        return 0.0f;
        return;
    }
    if (*(s32 *)a1 < M(s32, a0, 0x84)) {
        return (((f32)((*(s32 *)a1) - (M(s32, a0, 0x80)))) / ((f32)((M(s32, a0, 0x84)) - (M(s32, a0, 0x80)))));
        return;
    }
    if (*(s32 *)a1 < M(s32, a0, 0x88)) {
        return (((*(f32 (**)(s32))D_00100598)(((((*(s32 *)a1) - (M(s32, a0, 0x84))) * 0x8000) / ((M(s32, a0, 0x88)) - (M(s32, a0, 0x84))))) * 0.5f) + 0.5f);
        return;
    }
    return 0.0f;
}
