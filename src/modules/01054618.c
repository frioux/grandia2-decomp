#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod105CameraShot(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    if (!M(s32, a1, 0x8)) {
        v8 = ((M(s32, a1, 0xc)) + 128);
        vC = ((s32)((((double)(atan2f((M(f32, (((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x80) - M(f32, M(s32, a1, 0xc), 0x80)), (M(f32, (((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x88) - M(f32, M(s32, a1, 0xc), 0x88))))) * 65536.0) / 6.283184));
        M(f32, a0, 0x58) = 256.0f;
        M(f32, a0, 0x34) = (*(f32 *)v8 + (njSin(vC) * 1e+02f));
        M(f32, a0, 0x38) = 1.1e+02f;
        M(f32, a0, 0x3c) = (M(f32, v8, 0x8) + (njCos(vC) * 1e+02f));
        M(s32, a0, 0x4c) = 0x4700;
        M(s32, a0, 0x50) = ((vC + 0x6c00) & 0xffff);
        M(s32, a0, 0x54) = 0x400;
        M(s32, a1, 0x8)++;
    }
}
