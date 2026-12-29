#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void BtlMod15ACameraShot2(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    v8 = M(s32, a1, 0x10);
    vC = M(s32, v8, 0x14);
    M(s32, a1, 0x4)++;
    switch (M(s32, a1, 0x8)) {
    case 0:
        v10 = ((M(s32, a1, 0xc)) + 128);
        M(f32, a0, 0x58) = 5.88e+03f;
        M(f32, a0, 0x34) = *(f32 *)v10;
        M(f32, a0, 0x38) = (M(f32, v10, 0x4) + 1e+02f);
        M(f32, a0, 0x3c) = M(f32, v10, 0x8);
        M(s32, a0, 0x4c) = 0x1000;
        M(s32, a0, 0x50) = (((M(s32, vC, 0x2c)) + 0x8000) & 0xffff);
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x8)++;
        M(s32, a1, 0x4) = 0;
        break;
    case 1:
        M(f32, a0, 0x58) = (M(f32, a0, 0x58) - 9e+01f);
        break;
    }
}
