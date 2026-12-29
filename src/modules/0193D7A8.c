#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void BtlMod193CameraShot8(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 3e+02f;
        M(s32, a0, 0x4c) = 0x3c00;
        M(s32, a0, 0x50) = 0x9000;
        M(s32, a0, 0x54) = 0x100;
        M(s32, a1, 0x8)++;
    }
}
