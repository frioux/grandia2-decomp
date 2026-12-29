#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod102CameraShot(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    if (!M(s32, a1, 0x8)) {
        v8 = ((M(s32, a1, 0xc)) + 128);
        vC = ((s32)((((double)(atan2f((M(f32, (((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x80) - M(f32, M(s32, a1, 0xc), 0x80)), (M(f32, (((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x88) - M(f32, M(s32, a1, 0xc), 0x88))))) * 65536.0) / 6.283184));
        M(f32, a0, 0x58) = 2e+02f;
        M(f32, a0, 0x34) = (*(f32 *)v8 + (njSin(vC) * 2e+02f));
        M(f32, a0, 0x38) = 1.3e+02f;
        M(f32, a0, 0x3c) = (M(f32, v8, 0x8) + (njCos(vC) * 2e+02f));
        M(s32, a0, 0x4c) = 0x3500;
        M(s32, a0, 0x50) = ((vC + 0x7000) & 0xffff);
        M(s32, a0, 0x54) = -0x600;
        M(s32, a1, 0x8)++;
    }
}
