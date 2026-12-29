#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod193CameraShot15(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 5e+02f;
        M(f32, a0, 0x34) = (M(f32, M(s32, a1, 0xc), 0x80) + (njSin(M(s32, M(s32, a1, 0xc), 0xa8)) * 2e+02f));
        M(f32, a0, 0x3c) = (M(f32, M(s32, a1, 0xc), 0x88) + (njCos(M(s32, M(s32, a1, 0xc), 0xa8)) * 2e+02f));
        M(f32, a0, 0x38) = 1.2e+02f;
        M(s32, a0, 0x4c) = 0x3f00;
        M(s32, a1, 0x8)++;
    }
}
