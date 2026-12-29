#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod106CameraShot4(s32 a0, s32 a1) {
    s32 v8;
    v8 = ((M(s32, a1, 0xc)) + 128);
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 2.8e+02f;
        M(f32, a0, 0x34) = (*(f32 *)v8 + (njSin(M(s32, M(s32, a1, 0xc), 0xa8)) * 1e+02f));
        M(f32, a0, 0x38) = 1e+02f;
        M(f32, a0, 0x3c) = (M(f32, v8, 0x8) + (njCos(M(s32, M(s32, a1, 0xc), 0xa8)) * 1e+02f));
        M(s32, a0, 0x4c) = 0x3200;
        M(s32, a0, 0x50) = (((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x6200) & 0xffff);
        M(s32, a0, 0x54) = 0x400;
        M(s32, a1, 0x8)++;
    }
}
