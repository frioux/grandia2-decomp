#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod124CameraShot3(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    if (!M(s32, a1, 0x8)) {
        v8 = M(s32, M(s32, a1, 0xc), 0x118);
        vC = ((((M(s32, v8, 0x174)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128);
        M(f32, a0, 0x58) = 1.2e+03f;
        M(f32, a0, 0x34) = *(f32 *)vC;
        M(f32, a0, 0x38) = 1.5e+02f;
        M(f32, a0, 0x3c) = M(f32, vC, 0x8);
        M(s32, a0, 0x4c) = 0x3000;
        M(s32, a0, 0x54) = 0xf800;
        M(s32, a1, 0x8)++;
    }
}
