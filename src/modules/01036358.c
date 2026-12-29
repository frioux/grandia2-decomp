#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_01036358(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 0xe28);
    *(f32 *)v8 = 1.0f;
    vC = UnitPartPosition(*(s32 *)a0, M(s32, M(s32, a0, 0x120), 0x2c));
    M(f32, v8, 0x8) = *(f32 *)vC;
    M(f32, v8, 0xc) = M(f32, vC, 0x4);
    M(f32, v8, 0x10) = M(f32, vC, 0x8);
    vC = UnitPartPosition(M(s32, a0, 0x58), 1);
    M(f32, v8, 0x14) = (*(f32 *)vC - M(f32, v8, 0x8));
    M(f32, v8, 0x18) = (M(f32, vC, 0x4) - M(f32, v8, 0xc));
    M(f32, v8, 0x1c) = (M(f32, vC, 0x8) - M(f32, v8, 0x10));
    M(s32, v8, 0x4) = ((s32)((njScalor((v8 + 20)) - M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]), 0x70)) * 0.025f));
    njUnitVector((v8 + 20));
    M(s32, v8, 0x24) = ((s32)((((double)acosf(M(f32, v8, 0x18))) * 65536.0) / 6.283184));
    M(s32, v8, 0x20) = ((s32)((((double)atan2f(M(f32, v8, 0x14), M(f32, v8, 0x1c))) * 65536.0) / 6.283184));
    M(f32, v8, 0x14) = (M(f32, v8, 0x14) * 4e+01f);
    M(f32, v8, 0x18) = (M(f32, v8, 0x18) * 4e+01f);
    M(f32, v8, 0x1c) = (M(f32, v8, 0x1c) * 4e+01f);
    M(s32, v8, 0x28) = FxTrailCreate((v8 + 8), v8, 32, 4, 1e+01f, 0.0f);
    PointTrailSetColors(M(s32, v8, 0x28), 0xc0ffffff, 0xff0000);
    vC = ((M(s32, a0, 0x11c)) + 0x1c0);
    v10 = 0;
    while (v10 < 4) {
        if (*(f32 *)vC <= 0.0f) break;
        v10 = (v10 + 1);
        vC = (vC + 24);
    }
    if (v10 >= 4) return;
    *(f32 *)vC = 1.0f;
    M(f32, vC, 0x8) = 3.0f;
    M(s32, vC, 0x4) = ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f));
    M(f32, vC, 0xc) = (M(f32, v8, 0x8) + (M(f32, v8, 0x14) * 0.5f));
    M(f32, vC, 0x10) = (M(f32, v8, 0xc) + (M(f32, v8, 0x18) * 0.5f));
    M(f32, vC, 0x14) = (M(f32, v8, 0x10) + (M(f32, v8, 0x1c) * 0.5f));
    v10 = M(s32, a0, 0x11c);
    vC = 0;
    while (vC < 16) {
        *(f32 *)v10 = 1.2f;
        M(f32, v10, 0x4) = (M(f32, v8, 0x8) + (M(f32, v8, 0x14) * 0.5f));
        M(f32, v10, 0x8) = (M(f32, v8, 0xc) + (M(f32, v8, 0x18) * 0.5f));
        M(f32, v10, 0xc) = (M(f32, v8, 0x10) + (M(f32, v8, 0x1c) * 0.5f));
        M(f32, v10, 0x10) = ((((((f32)syRand()) / 32768.0f) * 8.0f) + 3.0f) * (((((f32)syRand()) / 32768.0f) < 0.5f) ? 1.0f : -1.0f));
        M(f32, v10, 0x14) = ((((((f32)syRand()) / 32768.0f) * 8.0f) + 3.0f) * (((((f32)syRand()) / 32768.0f) < 0.5f) ? 1.0f : -1.0f));
        M(f32, v10, 0x18) = ((((((f32)syRand()) / 32768.0f) * 8.0f) + 3.0f) * (((((f32)syRand()) / 32768.0f) < 0.5f) ? 1.0f : -1.0f));
        M(f32, v10, 0x10) = (M(f32, v10, 0x10) + (M(f32, v8, 0x14) * 0.2f));
        M(f32, v10, 0x14) = (M(f32, v10, 0x14) + (M(f32, v8, 0x18) * 0.2f));
        M(f32, v10, 0x18) = (M(f32, v10, 0x18) + (M(f32, v8, 0x1c) * 0.2f));
        vC = (vC + 1);
        v10 = (v10 + 28);
    }
}
