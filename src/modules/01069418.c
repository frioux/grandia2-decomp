#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod106CameraShot10(s32 a0, s32 a1) {
    s32 v8;
    v8 = ((M(s32, a1, 0xc)) + 128);
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 5e+02f;
        M(f32, a0, 0x34) = *(f32 *)v8;
        M(f32, a0, 0x38) = 2.5e+02f;
        M(f32, a0, 0x3c) = M(f32, v8, 0x8);
        M(s32, a0, 0x4c) = 0x4780;
        M(s32, a0, 0x50) = ((s32)((((double)(atan2f((-(*(f32 *)v8)), (-(M(f32, v8, 0x8)))))) * 65536.0) / 6.283184));
        M(s32, a0, 0x54) = -0x400;
        M(s32, a1, 0x8)++;
        M(s32, a1, 0x4) = 0;
    }
    if (M(f32, a0, 0x58) < 6e+02f) {
        M(f32, a0, 0x58) = (M(f32, a0, 0x58) + 0.5f);
    }
}
