#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_01441210(s32 a0) {
    if (M(s32, a0, 0x340) < 48) {
        M(f32, a0, 0x338) = (((f32)(48 - (M(s32, a0, 0x340)))) / 48.0f);
        M(f32, a0, 0x338) = (M(f32, a0, 0x338) * M(f32, a0, 0x338));
    } else {
        M(f32, a0, 0x33c) = M(f32, a0, 0x338) = 0.0f;
        return;
    }
    M(f32, a0, 0x33c) = (((1.0f - M(f32, a0, 0x338)) * 1.75f) + 0.25f);
    ModelTreeScrollUv(M(s32, a0, 0x2f8), 4, -4);
    M(s32, a0, 0x340)++;
}
