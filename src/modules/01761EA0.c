#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void BtlMod176CameraShot3(s32 a0, s32 a1) {
    s32 v8;
    if (!M(s32, a1, 0x8)) {
        v8 = ((M(s32, a1, 0xc)) + 0x108);
        M(f32, a0, 0x58) = 1.5e+03f;
        M(s32, a0, 0x34) = 0;
        M(s32, a0, 0x38) = 0;
        M(s32, a0, 0x3c) = 0;
        M(s32, a0, 0x4c) = 0x2800;
        M(s32, a0, 0x50) = 0x8000;
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
}
