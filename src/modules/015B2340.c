#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

f32 func_015B2340(s32 a0) {
    if (*(s32 *)a0 < M(s32, a0, 0x4)) {
        return (((((f32)(*(s32 *)a0)) / ((f32)(M(s32, a0, 0x4)))) * 0.5f) + 0.5f);
    } else if (*(s32 *)a0 < M(s32, a0, 0x8)) {
        return 1.0f;
    } else if (*(s32 *)a0 < M(s32, a0, 0xc)) {
        return (1.0f - (((f32)((*(s32 *)a0) - (M(s32, a0, 0x8)))) / ((f32)((M(s32, a0, 0xc)) - (M(s32, a0, 0x8))))));
    } else {
        return 0.0f;
    }
}
