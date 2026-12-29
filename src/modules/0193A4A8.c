#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void BtlMod193CameraShot2(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 3.5e+02f;
        M(f32, a0, 0x34) = M(f32, M(s32, a1, 0xc), 0x80);
        M(f32, a0, 0x38) = 1e+02f;
        M(f32, a0, 0x3c) = M(f32, M(s32, a1, 0xc), 0x88);
        M(s32, a0, 0x4c) = 0x3a00;
        M(s32, a0, 0x50) = (((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x8000) & 0xffff);
        M(s32, a0, 0x54) = -0x300;
        M(s32, a1, 0x8)++;
    }
}
