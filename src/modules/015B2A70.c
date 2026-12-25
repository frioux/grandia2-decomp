#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

f32 func_015B2A70(s32 a0, s32 a1) {
    if (a1 < M(s32, a0, 0x54)) {
        return 2.0f;
    } else if (a1 < M(s32, a0, 0x58)) {
        return (2.0f - ((((f32)(a1 - (M(s32, a0, 0x54)))) / ((f32)((M(s32, a0, 0x58)) - (M(s32, a0, 0x54))))) * 2.0f));
    } else {
        return 0.0f;
    }
}
