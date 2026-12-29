#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod100CameraShot9(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 3e+02f;
        M(f32, a0, 0x34) = (M(f32, M(s32, a1, 0xc), 0x80) + (njSin(M(s32, M(s32, a1, 0xc), 0xa8)) * M(f32, M(s32, a1, 0xc), 0x70)));
        M(f32, a0, 0x3c) = (M(f32, M(s32, a1, 0xc), 0x88) + (njCos(M(s32, M(s32, a1, 0xc), 0xa8)) * M(f32, M(s32, a1, 0xc), 0x70)));
        M(f32, a0, 0x38) = 1.7e+02f;
        M(s32, a0, 0x4c) = 0x5000;
        M(s32, a0, 0x50) = ((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x1800);
        M(s32, a0, 0x54) = -0x1800;
        M(s32, a1, 0x8)++;
    }
}
