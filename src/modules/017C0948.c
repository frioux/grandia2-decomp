#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void BtlMod17CCameraShot(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 1536.0f;
        M(s32, a0, 0x34) = 0;
        M(f32, a0, 0x38) = 1.6e+02f;
        M(s32, a0, 0x3c) = 0;
        M(s32, a0, 0x4c) = 0x3800;
        M(s32, a0, 0x50) = 0x8000;
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
}
