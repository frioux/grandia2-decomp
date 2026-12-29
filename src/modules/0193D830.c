#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void BtlMod193CameraShot9(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 1.2e+03f;
        M(s32, a0, 0x34) = 0;
        M(f32, a0, 0x38) = 2e+01f;
        M(f32, a0, 0x3c) = 3e+02f;
        M(s32, a0, 0x4c) = 0x2e00;
        M(s32, a0, 0x50) = 0xa000;
        M(s32, a0, 0x54) = 0x800;
        M(s32, a1, 0x8)++;
    }
}
