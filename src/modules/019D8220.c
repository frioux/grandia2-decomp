#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void BtlMod19DCameraShot3(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 3.5e+02f;
        M(f32, a0, 0x34) = M(f32, M(s32, a1, 0xc), 0x80);
        M(f32, a0, 0x38) = 5e+01f;
        M(f32, a0, 0x3c) = M(f32, M(s32, a1, 0xc), 0x88);
        M(s32, a0, 0x4c) = 0x2e00;
        M(s32, a1, 0x8)++;
    }
}
