#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void BtlMod151CameraShot(s32 a0, s32 a1) {
    s32 v8;
    if (!M(s32, a1, 0x8)) {
        v8 = M(s32, M(s32, a1, 0x10), 0x14);
        M(f32, a0, 0x58) = (M(f32, v8, 0x10) + 512.0f);
        M(f32, a0, 0x34) = M(f32, v8, 0x4);
        M(f32, a0, 0x38) = (M(f32, v8, 0x8) * 0.5f);
        M(f32, a0, 0x3c) = M(f32, v8, 0xc);
        M(s32, a0, 0x4c) = 0x3400;
        M(s32, a0, 0x50) = 0x8000;
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
}
