#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod108CameraShot6(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 3.2e+02f;
        M(s32, a0, 0x4c) = 0x1800;
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x4) = 32;
        M(s32, a1, 0x8)++;
    }
    v8 = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128);
    vC = ((M(s32, a1, 0xc)) + 128);
    M(f32, a0, 0x34) = (((*(f32 *)v8 + *(f32 *)vC) / 2.0f) + (((njCos(((M(s32, a1, 0x4)) * 0x200)) - 0.2f) * njSin(M(s32, M(s32, a1, 0xc), 0xa8))) * 1e+02f));
    M(f32, a0, 0x38) = 1.2e+02f;
    M(f32, a0, 0x3c) = (((M(f32, v8, 0x8) + M(f32, vC, 0x8)) / 2.0f) + (((njCos(((M(s32, a1, 0x4)) * 0x200)) - 0.2f) * njCos(M(s32, M(s32, a1, 0xc), 0xa8))) * 1e+02f));
    M(s32, a0, 0x50) = ((M(s32, M(s32, a1, 0xc), 0xa8)) + 0x800);
    if (M(s32, a1, 0x4) > 0) {
        M(s32, a1, 0x4)--;
    }
}
