#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void BtlMod179CameraShot2(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 1.4e+03f;
        M(s32, a0, 0x4c) = 0x3000;
        M(s32, a1, 0x8)++;
    }
}
