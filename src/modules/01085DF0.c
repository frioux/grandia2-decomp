#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod108CameraShot4();

void BtlMod108CameraShot(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 8e+02f;
        M(s32, a1, 0x4) = 0;
        M(s32, a1, 0x8)++;
    }
    M(s32, a1, 0x4)++;
    if (M(s32, a1, 0x4) >= 24) {
        CameraStart(0, 96, M(s32, a1, 0xc), BtlMod108CameraShot4);
    }
}
