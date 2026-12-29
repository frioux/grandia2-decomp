#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod13DCameraShot(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    if (!M(s32, a1, 0x8)) {
        v8 = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128);
        vC = M(s32, M(s32, a1, 0xc), 0x118);
        M(f32, a0, 0x58) = ((M(f32, vC, 0x68) / 9e+02f) * 1.8e+03f);
        M(f32, a0, 0x34) = *(f32 *)v8;
        M(f32, a0, 0x38) = 1.5e+02f;
        M(f32, a0, 0x3c) = M(f32, v8, 0x8);
        M(s32, a0, 0x4c) = 0x3000;
        M(s32, a0, 0x50) = 0x8000;
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
}
