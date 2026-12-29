#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


f32 func_01584050(s32 a0, s32 a1) {
    if (a1 < M(s32, a0, 0x58)) {
        return 0.0f;
        return;
    }
    if (a1 < M(s32, a0, 0x5c)) {
        return (((f32)(a1 - (M(s32, a0, 0x58)))) / ((f32)((M(s32, a0, 0x5c)) - (M(s32, a0, 0x58)))));
        return;
    }
    if (a1 < M(s32, a0, 0x60)) {
        return 1.0f;
        return;
    }
    if (a1 < M(s32, a0, 0x64)) {
        return ((njCos((((a1 - (M(s32, a0, 0x60))) * 0x8000) / ((M(s32, a0, 0x64)) - (M(s32, a0, 0x60))))) * 0.5f) + 0.5f);
        return;
    }
    return 0.0f;
}
