#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod135CameraShot2(s32 a0, s32 a1) {
    s32 v8;
    if (!M(s32, a1, 0x8)) {
        v8 = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128);
        M(f32, a0, 0x58) = 8e+02f;
        M(f32, a0, 0x34) = *(f32 *)v8;
        M(f32, a0, 0x38) = 5e+01f;
        M(f32, a0, 0x3c) = M(f32, v8, 0x8);
        M(s32, a0, 0x4c) = 0x2f00;
        M(s32, a1, 0x8)++;
    }
}
