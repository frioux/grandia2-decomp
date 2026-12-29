#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];

void func_01A01AC0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    v4 = M(s32, a0, 0x118);
    v8 = ((M(s32, a0, 0x118)) + 52);
    if (*(f32 *)v8 <= 0.0f) return;
    switch (M(s32, v8, 0x4)) {
    case 0:
        M(f32, v8, 0x14) = njSin(((M(s32, v8, 0x8)) * 0x800));
        M(f32, v8, 0x24) = (((f32)(M(s32, v8, 0x8))) / 8.0f);
        EnvShadowSetLightBlend(M(f32, v8, 0x24));
        if (M(s32, v8, 0x8) >= 8) {
            M(s32, v8, 0x4)++;
            M(s32, v8, 0x8) = 0;
        }
        break;
    case 1:
        M(f32, v8, 0x14) = (((((f32)(syRand())) / 32768.0f) * 0.2f) + 0.9f);
        M(f32, v8, 0x24) = (M(f32, v8, 0x14) - 0.1f);
        M(f32, v8, 0x24) = (M(f32, v8, 0x24) * M(f32, v8, 0x24));
        if (M(s32, v8, 0x8) >= 240) {
            BtlCamShakeStart(40, 2e+01f, 0.0f, 15.0f, 0.0f, 0);
            M(s32, v8, 0x4)++;
        }
        break;
    case 2:
        M(f32, v8, 0x14) = (M(f32, v8, 0x14) + 0.015625f);
        *(f32 *)v8 = (*(f32 *)v8 - 0.03125f);
        M(f32, v8, 0x24) = *(f32 *)v8;
        if (*(f32 *)v8 <= 0.0f) {
            EnvLightFree(M(s32, v8, 0x20));
            M(s32, v8, 0x20) = -1;
            EnvShadowSetLightBlend(0.0f);
            M(s32, v8, 0x4) = 0;
        } else {
            EnvShadowSetLightBlend(M(f32, v8, 0x24));
        }
        break;
    }
    M(f32, v8, 0x18) = (M(f32, v8, 0x18) + 0.00625f);
    if (1.0f < M(f32, v8, 0x18)) {
        M(f32, v8, 0x18) = (M(f32, v8, 0x18) - 1.0f);
    }
    M(f32, v8, 0x1c) = (M(f32, v8, 0x1c) - 0.020833334f);
    if (M(f32, v8, 0x1c) < 0.0f) {
        M(f32, v8, 0x1c) = (M(f32, v8, 0x1c) + 1.0f);
    }
    M(s32, v8, 0x8)++;
    if (M(s32, v8, 0x20) >= 0) {
        EnvLightSetIntensity(M(s32, v8, 0x20), M(f32, v8, 0x24));
    }
    vC = 1;
    v10 = 0;
    while (v10 < 12) {
        if (((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & vC)) {
            if (((M(s32, ((v10 * 0x254) + (*(s32 *)btlUnitsPtr)), 0x60)) & 4)) {
                BtlUnitMoveDir(((v10 * 0x254) + (*(s32 *)btlUnitsPtr)), M(s32, a0, 0xa8), 0.5f, 3);
            } else {
                BtlUnitMoveDir(((v10 * 0x254) + (*(s32 *)btlUnitsPtr)), M(s32, a0, 0xa8), 1.5f, 3);
            }
        }
        v10 = (v10 + 1);
        vC = (vC << 1);
    }
}
