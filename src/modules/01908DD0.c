#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod190CameraShot3(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    if (!M(s32, a1, 0x8)) {
        v8 = ((*(s32 *)btlUnitsPtr) + 0x9d0);
        vC = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128);
        v10 = ((s32)((((double)(atan2f((*(f32 *)vC - *(f32 *)v8), (M(f32, vC, 0x8) - M(f32, v8, 0x8))))) * 65536.0) / 6.283184));
        M(f32, a0, 0x58) = 9e+02f;
        M(f32, a0, 0x34) = (*(f32 *)v8 + (njSin((v10 - 0x800)) * 6e+02f));
        M(f32, a0, 0x38) = 1e+02f;
        M(f32, a0, 0x3c) = (M(f32, v8, 0x8) + (njCos((v10 - 0x800)) * 6e+02f));
        M(s32, a0, 0x4c) = 0x3000;
        M(s32, a0, 0x50) = ((v10 + 0x9000) & 0xffff);
        M(s32, a0, 0x54) = 0x600;
        M(s32, a1, 0x8)++;
    }
}
