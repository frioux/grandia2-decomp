#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void BtlMod148CameraShot(s32 a0, s32 a1) {
    s32 v8;
    v8 = ((M(s32, a1, 0xc)) + 128);
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x34) = *(f32 *)v8;
        M(f32, a0, 0x38) = (M(f32, v8, 0x4) + 1e+02f);
        M(f32, a0, 0x3c) = M(f32, v8, 0x8);
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x4) = 64;
        M(s32, a1, 0x8)++;
    }
    if (M(s32, a1, 0x4) > 0) {
        M(s32, a1, 0x4)--;
    }
    M(f32, a0, 0x58) = 6.4e+02f;
}
