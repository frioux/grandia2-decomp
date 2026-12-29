#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod190CameraShot(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    if (!M(s32, a1, 0x8)) {
        v8 = ((*(s32 *)btlUnitsPtr) + 0x9d0);
        vC = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128);
        M(s32, a0, 0x50) = ((s32)((((double)(atan2f((*(f32 *)v8 - *(f32 *)vC), (M(f32, v8, 0x8) - M(f32, vC, 0x8))))) * 65536.0) / 6.283184));
        M(f32, a0, 0x58) = 6e+02f;
        M(s32, a0, 0x4c) = 0x4200;
        M(s32, a0, 0x54) = 0;
        M(f32, a0, 0x38) = 5.2e+02f;
        M(s32, a1, 0x8)++;
    }
    M(f32, a0, 0x34) = M(f32, M(s32, a1, 0xc), 0x80);
    M(f32, a0, 0x3c) = M(f32, M(s32, a1, 0xc), 0x88);
}
