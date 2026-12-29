#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


f32 func_015841F0(s32 a0, s32 a1) {
    if (a1 < M(s32, a0, 0x6c)) {
        return 0.0f;
    } else if (a1 < M(s32, a0, 0x70)) {
        return ((njCos((((a1 - (M(s32, a0, 0x6c))) * 0x8000) / ((M(s32, a0, 0x70)) - (M(s32, a0, 0x6c))))) * 0.5f) + 0.5f);
    } else {
        return 0.0f;
    }
}
