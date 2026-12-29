#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod100CameraShot8();

void BtlMod100CameraShot2(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        M(s32, a1, 0x4) = 0;
        M(s32, a1, 0x8)++;
    }
    M(s32, a1, 0x4)++;
    M(f32, a0, 0x58) = ((njSin(((M(s32, a1, 0x4)) * 0x2aa)) * 4e+02f) + 3.3e+02f);
    if (M(s32, a1, 0x4) >= 24) {
        CameraStart(0, 48, M(s32, a1, 0xc), BtlMod100CameraShot8);
    }
}
