#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod179CameraShot(s32 a0, s32 a1) {
    s32 v8;
    if (!M(s32, a1, 0x8)) {
        v8 = ((*(s32 *)btlUnitsPtr) + ((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254));
        M(f32, a0, 0x58) = 4e+02f;
        M(f32, a0, 0x34) = M(f32, v8, 0x80);
        M(f32, a0, 0x38) = 1e+02f;
        M(f32, a0, 0x3c) = M(f32, v8, 0x88);
        M(s32, a0, 0x4c) = 0x3a00;
        M(s32, a0, 0x54) = 0x200;
        M(s32, a1, 0x8)++;
    }
}
