#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod15ACameraShot3(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    f32 v1C;
    f32 v20;
    f32 v24;
    v8 = M(s32, a1, 0x10);
    vC = M(s32, v8, 0x14);
    v10 = ((M(s32, a1, 0xc)) + 128);
    M(s32, a1, 0x4)++;
    switch (M(s32, a1, 0x8)) {
    case 0:
        M(f32, a0, 0x58) = 6.4e+02f;
        M(f32, a0, 0x34) = *(f32 *)v10;
        M(f32, a0, 0x38) = M(f32, UnitPartPosition(*(s32 *)(M(s32, a1, 0xc)), 1), 0x4);
        M(f32, a0, 0x3c) = M(f32, v10, 0x8);
        M(s32, a0, 0x4c) = 0x3800;
        M(s32, a0, 0x50) = M(s32, vC, 0x2c);
        M(s32, a0, 0x54) = 0;
        M(s32, a1, 0x4) = 0;
        M(s32, a1, 0x8)++;
        break;
    case 1:
        v14 = 60;
        v18 = (v14 + 96);
        v1C = (M(s32, a1, 0x4) <= v14 ? ((njCos((((M(s32, a1, 0x4)) * 0x8000) / v14)) * 0.5f) + 0.5f) : 0.0f);
        v20 = (M(s32, a1, 0x4) <= v18 ? ((njCos((((M(s32, a1, 0x4)) * 0x8000) / v18)) * 0.5f) + 0.5f) : 0.0f);
        v24 = ((v1C + v20) * 0.5f);
        M(f32, a0, 0x34) = ((((((f32)syRand()) / 32768.0f) * 16.0f) * v24) + *(f32 *)v10);
        M(f32, a0, 0x38) = ((((((f32)syRand()) / 32768.0f) * 16.0f) * v24) + M(f32, UnitPartPosition(*(s32 *)(M(s32, a1, 0xc)), 1), 0x4));
        M(f32, a0, 0x3c) = ((((((f32)syRand()) / 32768.0f) * 16.0f) * v24) + M(f32, v10, 0x8));
        break;
    }
}
