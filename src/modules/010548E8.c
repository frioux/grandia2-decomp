#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod105CameraShot3(s32 a0, s32 a1) {
    s32 v8;
    if (!M(s32, a1, 0x8)) {
        v8 = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128);
        M(f32, a0, 0x58) = 2.4e+03f;
        M(s32, a0, 0x34) = 0;
        M(f32, a0, 0x38) = 4.5e+02f;
        M(s32, a0, 0x3c) = 0;
        M(s32, a0, 0x4c) = 0x3000;
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
    }
}
