#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


f32 func_01584560(s32 a0, s32 a1) {
    if (a1 < M(s32, a0, 0xa8)) {
        return 0.0f;
    } else if (a1 < M(s32, a0, 0xac)) {
        return 1.0f;
    } else if (a1 < M(s32, a0, 0xb0)) {
        return ((njCos((((a1 - (M(s32, a0, 0xac))) * 0x8000) / ((M(s32, a0, 0xb0)) - (M(s32, a0, 0xac))))) * 0.5f) + 0.5f);
    } else {
        return 0.0f;
    }
}
