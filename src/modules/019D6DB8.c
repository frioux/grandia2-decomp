#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void BtlMod19DCameraShot(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 1.8e+03f;
        M(s32, a0, 0x34) = 0;
        M(f32, a0, 0x38) = 2e+02f;
        M(s32, a0, 0x3c) = 0;
        M(s32, a0, 0x4c) = 0x3500;
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
}
