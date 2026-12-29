#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void BtlMod100CameraShot4(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 2.2e+02f;
        M(f32, a0, 0x38) = 1e+02f;
        M(s32, a0, 0x4c) = 0x4000;
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
}
