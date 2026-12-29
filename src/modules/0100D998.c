#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void func_0100D998(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    v4 = M(s32, a0, 0x118);
    v8 = (v4 + 120);
    if (*(s32 *)v8 <= 0) return;
    switch (*(s32 *)v8) {
    case 1:
        if (0.0f <= M(f32, v8, 0x18)) {
            M(f32, v8, 0x10) = (M(f32, v8, 0x10) + M(f32, v8, 0x18));
            M(f32, v8, 0x18) = (M(f32, v8, 0x18) - 0.15f);
        }
        M(f32, v8, 0x20) = (M(f32, v8, 0x20) - 4352.0f);
        if (M(s32, v8, 0x8) >= 25) {
            M(f32, v8, 0x58) = (M(f32, v8, 0x58) + 0.020833334f);
            if (1.0f <= M(f32, v8, 0x58)) {
                M(s32, v8, 0x4) = 0;
                M(f32, v8, 0x58) = 1.0f;
            }
            M(f32, v8, 0x60) = M(f32, v8, 0x58);
        }
        break;
    case 2:
        M(s32, v8, 0xc) = 0;
        M(f32, v8, 0x14) = -1e+01f;
        M(f32, v8, 0x10) = 9.5e+02f;
        M(s32, v8, 0x4) = 0;
        M(f32, v8, 0x18) = -1e+01f;
        M(s32, v8, 0x68) = EnvLightAlloc(0x30000);
        EnvLightSetColor(M(s32, v8, 0x68), 1.0f, 0.8f, 0.8f, 0.8f);
        EnvLightSetRange(M(s32, v8, 0x68), 3e+02f, 1.2e+03f);
        EnvShadowSetLightSlot(M(s32, v8, 0x68));
        (*(s32 *)v8)++;
    case 3:
        M(f32, v8, 0x10) = (M(f32, v8, 0x10) + M(f32, v8, 0x18));
        M(f32, v8, 0x18) = (M(f32, v8, 0x18) - 0.5f);
        break;
    case 4:
        vC = M(s32, a0, 0x120);
        v10 = UnitPartPosition(*(s32 *)a0, M(s32, vC, 0x28));
        M(f32, v8, 0xc) = *(f32 *)v10;
        M(f32, v8, 0x10) = M(f32, v10, 0x4);
        M(f32, v8, 0x14) = M(f32, v10, 0x8);
        break;
    case 5:
        M(f32, v8, 0x1c) = ((f32)(M(s32, a0, 0xa8)));
        M(f32, v8, 0x20) = 16384.0f;
        M(f32, v8, 0xc) = M(f32, v8, 0x14) = 0.0f;
        M(f32, v8, 0x10) = 3e+01f;
        M(s32, v8, 0x4) = 1;
        M(s32, v8, 0x8) = 0;
        (*(s32 *)v8)++;
    case 6:
        if (0.0f < M(f32, v8, 0x58)) {
            M(f32, v8, 0x58) = (M(f32, v8, 0x58) - 0.020833334f);
            if (M(f32, v8, 0x58) <= 0.0f) {
                EnvLightFree(M(s32, v8, 0x68));
                M(s32, v8, 0x68) = -1;
                EnvShadowSetLightBlend(0.0f);
                v10 = 4;
                while (v10 < 12) {
                    M(s32, ((v10 * 0x254) + (*(s32 *)btlUnitsPtr)), 0x8) = ((M(s32, ((v10 * 0x254) + (*(s32 *)btlUnitsPtr)), 0x8)) & (-5));
                    v10 = (v10 + 1);
                }
            } else {
                M(f32, v8, 0x60) = ((njSin(((M(s32, v8, 0x8)) * 0x155)) * 1.5f) + 1.0f);
            }
        }
        break;
    }
    M(f32, v8, 0x5c) = (((((f32)(syRand())) / 32768.0f) * 0.3f) + 0.7f);
    M(s32, v8, 0x64) = ((M(s32, v8, 0x64)) - 0x200);
    if (M(s32, v8, 0x68) >= 0) {
        EnvLightSetPosition(M(s32, v8, 0x68), M(f32, v8, 0xc), (M(f32, v8, 0x10) - 15.0f), M(f32, v8, 0x14));
        EnvLightSetIntensity(M(s32, v8, 0x68), ((M(f32, v8, 0x58) * M(f32, v8, 0x5c)) * 0.8f));
        EnvShadowSetLightBlend(M(f32, v8, 0x58));
    }
    M(s32, v8, 0x8)++;
}
