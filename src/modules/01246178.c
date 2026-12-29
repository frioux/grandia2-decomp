#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod124CameraShot4(s32 a0, s32 a1) {
    s32 v8;
    if (!M(s32, a1, 0x8)) {
        v8 = M(s32, a1, 0xc);
        M(f32, a0, 0x58) = 1024.0f;
        M(f32, a0, 0x34) = (M(f32, v8, 0x80) + (njSin(M(s32, v8, 0xa8)) * 1e+02f));
        M(f32, a0, 0x38) = (M(f32, v8, 0x84) + 1e+02f);
        M(f32, a0, 0x3c) = (M(f32, v8, 0x88) + (njCos(M(s32, v8, 0xa8)) * 1e+02f));
        M(s32, a0, 0x4c) = 0x2400;
        M(s32, a0, 0x50) = 0x8000;
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
}
