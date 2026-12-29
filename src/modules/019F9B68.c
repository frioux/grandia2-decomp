#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod19FCameraShot4(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    if (!M(s32, a1, 0x8)) {
        v8 = ((M(s32, a1, 0xc)) + 128);
        vC = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128);
        v10 = ((s32)((((double)(atan2f((*(f32 *)v8 - *(f32 *)vC), (M(f32, v8, 0x8) - M(f32, vC, 0x8))))) * 65536.0) / 6.283184));
        M(f32, a0, 0x58) = 1e+03f;
        M(f32, a0, 0x34) = (*(f32 *)v8 + (njSin((v10 - 0x4000)) * 5e+01f));
        M(f32, a0, 0x38) = 2e+02f;
        M(f32, a0, 0x3c) = (M(f32, v8, 0x8) + (njCos((v10 - 0x4000)) * 5e+01f));
        M(s32, a0, 0x4c) = 0x3c00;
        M(s32, a0, 0x50) = (v10 + 0x400);
        M(s32, a0, 0x54) = -0x400;
        M(s32, a1, 0x8)++;
    }
}
