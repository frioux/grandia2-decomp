#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod167CameraShot4(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    if (!M(s32, a1, 0x8)) {
        v8 = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128);
        vC = ((M(s32, a1, 0xc)) + 128);
        M(f32, a0, 0x58) = 9e+02f;
        M(f32, a0, 0x34) = ((*(f32 *)v8 * 0.8f) + (*(f32 *)vC * 0.2f));
        M(f32, a0, 0x38) = 1e+02f;
        M(f32, a0, 0x3c) = ((M(f32, v8, 0x8) * 0.8f) + (M(f32, vC, 0x8) * 0.2f));
        M(s32, a0, 0x4c) = 0x3c00;
        M(s32, a0, 0x50) = ((M(s32, M(s32, a1, 0xc), 0xa8)) - 0x6000);
        M(s32, a1, 0x8)++;
    }
}
