#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

f32 func_01641AC0(s32 a0, s32 a1) {
    if (*(s32 *)a0 < M(s32, a1, 0x20)) {
        return 0.0f;
        return;
    }
    if (*(s32 *)a0 < M(s32, a1, 0x24)) {
        return (((f32)((*(s32 *)a0) - (M(s32, a1, 0x20)))) / ((f32)((M(s32, a1, 0x24)) - (M(s32, a1, 0x20)))));
        return;
    }
    if (*(s32 *)a0 < M(s32, a1, 0x28)) {
        return 1.0f;
        return;
    }
    if (*(s32 *)a0 < M(s32, a1, 0x2c)) {
        return (1.0f - (((f32)((*(s32 *)a0) - (M(s32, a1, 0x28)))) / ((f32)((M(s32, a1, 0x2c)) - (M(s32, a1, 0x28))))));
        return;
    }
    return 0.0f;
}
