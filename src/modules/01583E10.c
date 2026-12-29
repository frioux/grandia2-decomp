#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


f32 func_01583E10(s32 a0, s32 a1) {
    if (a1 < M(s32, a0, 0x38)) {
        return 1.0f;
    } else if (a1 < M(s32, a0, 0x3c)) {
        return ((((njCos((((a1 - (M(s32, a0, 0x38))) * 0x8000) / ((M(s32, a0, 0x3c)) - (M(s32, a0, 0x38))))) * 0.5f) + 0.5f) * 0.5f) + 0.5f);
    } else {
        return 0.5f;
    }
}
