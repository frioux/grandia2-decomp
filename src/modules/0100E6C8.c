#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void BtlMod100CameraShot26(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 3.5e+02f;
        M(s32, a0, 0x34) = 0;
        M(f32, a0, 0x38) = 6e+01f;
        M(s32, a0, 0x3c) = 0;
        M(s32, a0, 0x4c) = 0x3500;
        M(s32, a1, 0x8)++;
    }
    M(f32, a0, 0x58) = (M(f32, a0, 0x58) + 0.4f);
}
