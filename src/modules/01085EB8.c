#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod108CameraShot4(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    f32 v10;
    f32 v14;
    if (!M(s32, a1, 0x8)) {
        v8 = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128);
        vC = ((M(s32, a1, 0xc)) + 128);
        v10 = njDistanceP2P(vC, v8);
        v14 = (v10 / 3.2e+02f);
        M(f32, a0, 0x58) = ((v10 / 2.0f) + 6.4e+02f);
        M(f32, a0, 0x34) = (((*(f32 *)v8 * v14) + *(f32 *)vC) / (v14 + 1.0f));
        M(f32, a0, 0x3c) = (((M(f32, v8, 0x8) * v14) + M(f32, vC, 0x8)) / (v14 + 1.0f));
        M(f32, a0, 0x38) = (((M(f32, UnitPartPosition(*(s32 *)(M(s32, a1, 0xc)), 1), 0x4) + M(f32, UnitPartPosition(M(s32, M(s32, a1, 0xc), 0x58), 1), 0x4)) * 0.5f) + 5e+01f);
        M(s32, a0, 0x4c) = 0x3500;
        M(s32, a0, 0x50) = (((M(s32, M(s32, a1, 0xc), 0xa8)) - 0x2000) & 0xffff);
        M(s32, a0, 0x54) = 0x300;
        M(s32, a1, 0x8)++;
    }
}
