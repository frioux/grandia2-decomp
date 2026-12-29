#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod161CameraShot2(s32 a0, s32 a1) {
    s32 v8;
    if (!M(s32, a1, 0x8)) {
        v8 = ((M(s32, a1, 0xc)) + 128);
        M(f32, a0, 0x58) = 128.0f;
        M(f32, a0, 0x34) = (*(f32 *)v8 + (njSin(M(s32, M(s32, a1, 0xc), 0xa8)) * 4e+01f));
        M(f32, a0, 0x38) = 1.4e+02f;
        M(f32, a0, 0x3c) = (M(f32, v8, 0x8) + (njCos(M(s32, M(s32, a1, 0xc), 0xa8)) * 4e+01f));
        M(s32, a0, 0x4c) = 0x2800;
        M(s32, a0, 0x50) = (((M(s32, M(s32, a1, 0xc), 0xa8)) + 0xa000) & 0xffff);
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
}
