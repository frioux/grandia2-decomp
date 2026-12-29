#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void BtlMod19DCameraShot2(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 9e+02f;
        M(f32, a0, 0x38) = 1e+02f;
        M(s32, a0, 0x4c) = 0x3300;
        M(s32, a1, 0x8)++;
    }
}
