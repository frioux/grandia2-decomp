#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void BtlMod100CameraShot22(s32 a0, s32 a1) {
    s32 v8;
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 4e+02f;
        M(s32, a0, 0x4c) = 0x5000;
        M(s32, a1, 0x8)++;
    }
    v8 = ((M(s32, M(s32, a1, 0xc), 0x118)) + 120);
    M(f32, a0, 0x34) = M(f32, v8, 0xc);
    M(f32, a0, 0x38) = M(f32, v8, 0x10);
    M(f32, a0, 0x3c) = M(f32, v8, 0x14);
}
