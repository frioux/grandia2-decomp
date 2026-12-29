#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod193CameraShot10(s32 a0, s32 a1) {
    s32 v8;
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 5e+02f;
        M(f32, a0, 0x38) = 1e+02f;
        M(s32, a0, 0x4c) = 0x3200;
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
    v8 = UnitPartPosition(*(s32 *)(M(s32, a1, 0xc)), 1);
    M(f32, a0, 0x34) = *(f32 *)v8;
    M(f32, a0, 0x3c) = M(f32, v8, 0x8);
}
