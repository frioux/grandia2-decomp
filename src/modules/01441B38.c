#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlCameraShotPtr[];
extern s32 FxMod144Spawn(s32, s32, s32, s32);
extern s32 func_014407D8(s32);
extern s32 func_01440A08(s32);
extern s32 func_01440BE0(s32);
extern s32 func_01440E90(s32);
extern s32 func_01441210(s32);
extern s32 func_01441480(s32, s32);
extern s32 func_01441A70(s32);
extern s32 func_01442E88();
extern s32 BtlMod144CameraShot();
extern s32 BtlMod144CameraShot3();
extern s32 BtlMod144CameraShot2();

void FxMod144Update(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20;
    f32 v24;
    f32 v28;
    s32 pad2C;
    f32 v30;
    f32 v34;
    f32 v38;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    switch (M(s32, a0, 0x8)) {
    case 0:
        vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v8, 0x58)]);
        *(s32 *)v4 = 1;
        M(s32, a0, 0xc) = 0;
        M(s32, *(s32 *)btlCameraShotPtr, 0x10) = v4;
        CameraStart(0, 128, v8, BtlMod144CameraShot);
        M(f32, v4, 0x300) = M(f32, v8, 0x80);
        M(f32, v4, 0x304) = (BtlUnitTop(*(s32 *)v8) + 32.0f);
        M(f32, v4, 0x308) = M(f32, v8, 0x88);
        M(f32, v4, 0x30c) = -0.3f;
        M(f32, v4, 0x320) = M(f32, v4, 0x338) = M(f32, v4, 0x33c) = 0.0f;
        M(f32, v4, 0x310) = (M(f32, vC, 0x80) - M(f32, v4, 0x300));
        M(f32, v4, 0x314) = (M(f32, UnitPartPosition(M(s32, v8, 0x58), 1), 0x4) - M(f32, v4, 0x304));
        M(f32, v4, 0x318) = (M(f32, vC, 0x88) - M(f32, v4, 0x308));
        M(f32, v4, 0x334) = njSqrt((((M(f32, v4, 0x310) * M(f32, v4, 0x310)) + (M(f32, v4, 0x314) * M(f32, v4, 0x314))) + (M(f32, v4, 0x318) * M(f32, v4, 0x318))));
        njUnitVector((v4 + 0x310));
        M(f32, v4, 0x310) = (M(f32, v4, 0x310) * 2e+01f);
        M(f32, v4, 0x314) = (M(f32, v4, 0x314) * 2e+01f);
        M(f32, v4, 0x318) = (M(f32, v4, 0x318) * 2e+01f);
        M(Block12, v4, 0x324) = M(Block12, vC, 128);
        M(s32, v4, 0x330) = M(s32, v8, 0x58);
        M(s32, v4, 0x31c) = -1;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_01441480(a0, v4);
        if (!(*(s32 *)v4)) {
            M(s32, a0, 0x24) = func_01442E88;
            M(s32, a0, 0x8)++;
        }
        break;
    case 2:
        M(s32, a0, 0xc) = 0;
        M(s32, v4, 0x31c) = EnvLightAlloc(0x70000);
        EnvLightSetPosition(M(s32, v4, 0x31c), M(f32, v4, 0x300), M(f32, v4, 0x304), M(f32, v4, 0x308));
        EnvLightSetColor(M(s32, v4, 0x31c), 1.0f, 5.0f, 2.0f, 0.8f);
        EnvShadowSetLightSlot(M(s32, v4, 0x31c));
        SePlayHeld(0x578, (v4 + 0x300));
        M(s32, a0, 0x8)++;
    case 3:
        FxMod144Spawn(1, 0, 0, a0);
        M(f32, v4, 0x30c) = (M(f32, v4, 0x30c) + 0.015625f);
        EnvShadowSetLightBlend(M(f32, v4, 0x30c));
        if (1.0f <= M(f32, v4, 0x30c)) {
            if ((njSqrt((((M(f32, v8, 0x80) - M(f32, v4, 0x324)) * (M(f32, v8, 0x80) - M(f32, v4, 0x324))) + ((M(f32, v8, 0x88) - M(f32, v4, 0x32c)) * (M(f32, v8, 0x88) - M(f32, v4, 0x32c))))) < 512.0f)) {
                CameraStart(0, 0, v8, BtlMod144CameraShot2);
            } else {
                M(s32, *(s32 *)btlCameraShotPtr, 0x10) = v4;
                CameraStart(0, 0, v8, BtlMod144CameraShot3);
            }
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            M(s32, a0, 0x8)++;
        }
        M(f32, v4, 0x320) = ((((((f32)(syRand())) / 32768.0f) * 0.25f) + 0.75f) * M(f32, v4, 0x30c));
        break;
    case 4:
        M(f32, v4, 0x320) = (((((f32)(syRand())) / 32768.0f) * 0.25f) + 0.75f);
        FxMod144Spawn(1, 0, 0, a0);
        break;
    case 5:
        M(s32, a0, 0xc) = 0;
        SePlayHeld(0x579, (((s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v4, 0x330)])) + 128));
        M(s32, a0, 0x8)++;
    case 6:
        M(f32, v4, 0x300) = (M(f32, v4, 0x300) + M(f32, v4, 0x310));
        M(f32, v4, 0x304) = (M(f32, v4, 0x304) + M(f32, v4, 0x314));
        M(f32, v4, 0x308) = (M(f32, v4, 0x308) + M(f32, v4, 0x318));
        EnvLightSetPosition(M(s32, v4, 0x31c), M(f32, v4, 0x300), M(f32, v4, 0x304), M(f32, v4, 0x308));
        vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v4, 0x330)]);
        M(f32, v4, 0x334) = (M(f32, v4, 0x334) - 2e+01f);
        if (M(f32, v4, 0x334) <= 0.0f) {
            M(s32, a0, 0x8) = 16;
            SePlayHeld(0x57a, (vC + 128));
            BtlHitResolve(v8, vC, ((M(s32, v8, 0xa8)) + 0x8000));
        }
        M(f32, v4, 0x320) = (((((f32)(syRand())) / 32768.0f) * 0.25f) + 0.75f);
        if (!((M(s32, a0, 0xc)) & 3)) {
            vC = ((M(s32, a0, 0xc)) * 0x400);
            FxMod144Spawn(2, 0, vC, a0);
            vC = (vC + 0x5555);
            FxMod144Spawn(2, 0, vC, a0);
            vC = (vC + 0x5555);
            FxMod144Spawn(2, 0, vC, a0);
        }
        break;
    case 16:
        M(f32, M(s32, v4, 0x2f8), 0x8) = M(f32, v4, 0x300);
        M(f32, M(s32, v4, 0x2f8), 0xc) = M(f32, v4, 0x304);
        M(f32, M(s32, v4, 0x2f8), 0x10) = M(f32, v4, 0x308);
        M(s32, M(s32, v4, 0x2f8), 0x14) = ((s32)((((double)(acosf(((-(M(f32, v4, 0x314))) / njSqrt((((M(f32, v4, 0x310) * M(f32, v4, 0x310)) + (M(f32, v4, 0x314) * M(f32, v4, 0x314))) + (M(f32, v4, 0x318) * M(f32, v4, 0x318)))))))) * 65536.0) / 6.283184));
        M(s32, M(s32, v4, 0x2f8), 0x18) = ((s32)((((double)(atan2f((-(M(f32, v4, 0x310))), (-(M(f32, v4, 0x318)))))) * 65536.0) / 6.283184));
        M(f32, v4, 0x33c) = 0.25f;
        M(s32, v4, 0x340) = 0;
        M(Block12, v4, 0x344) = M(Block12, v4, 0x310);
        njUnitVector((v4 + 0x344));
        M(s32, a0, 0xc) = 0;
        M(s32, v4, 0x30c) = 0;
        M(s32, a0, 0x8)++;
    case 17:
        M(f32, v4, 0x310) = (M(f32, v4, 0x310) * 0.9f);
        M(f32, v4, 0x314) = (M(f32, v4, 0x314) * 0.9f);
        M(f32, v4, 0x318) = (M(f32, v4, 0x318) * 0.9f);
        M(f32, v4, 0x300) = (M(f32, v4, 0x300) + M(f32, v4, 0x310));
        M(f32, v4, 0x304) = (M(f32, v4, 0x304) + M(f32, v4, 0x314));
        M(f32, v4, 0x308) = (M(f32, v4, 0x308) + M(f32, v4, 0x318));
        if (M(s32, a0, 0xc) < 64) {
            M(f32, v4, 0x320) = (((((f32)(syRand())) / 32768.0f) * 0.25f) + 0.75f);
            if (!((M(s32, a0, 0xc)) & 3)) {
                FxMod144Spawn(3, 0, ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f)), a0);
            }
        } else {
            if (M(s32, a0, 0xc) < 96) {
                EnvShadowSetLightBlend((((f32)(96 - (M(s32, a0, 0xc)))) / 32.0f));
                M(f32, v4, 0x320) = ((((((f32)(syRand())) / 32768.0f) * 0.25f) + 0.75f) * (((f32)(96 - (M(s32, a0, 0xc)))) / 32.0f));
            } else if (M(s32, a0, 0xc) == 96) {
                M(s32, M(s32, a0, 0x18), 0x50)++;
                M(s32, M(s32, a0, 0x18), 0x54) = 0;
                EnvShadowSetLightBlend(0.0f);
                M(s32, v4, 0x320) = 0;
            }
            if (M(s32, a0, 0xc) >= 160) {
                M(s32, a0, 0x8)++;
            }
        }
        vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v4, 0x330)]);
        EnvLightSetPosition(M(s32, v4, 0x31c), M(f32, vC, 0x80), (M(f32, vC, 0x84) + M(f32, M(s32, M(s32, vC, 0x20), 0x2c), 0xc)), M(f32, vC, 0x88));
        break;
    case 18:
        EnvLightFree(M(s32, v4, 0x31c));
        *(s32 *)a0 = 0;
        M(s32, a0, 0x24) = 0;
        M(s32, M(s32, a0, 0x18), 0x50)++;
        M(s32, M(s32, a0, 0x18), 0x54) = 0;
        CameraStart(1, 64, 0, 0);
        func_01441A70(v4);
        BattleFree(M(s32, a0, 0x14));
        break;
    }
    if (*(s32 *)a0) {
        EnvLightSetIntensity(M(s32, v4, 0x31c), M(f32, v4, 0x320));
        EnvLightSetRange(M(s32, v4, 0x31c), 128.0f, ((M(f32, v4, 0x320) * 128.0f) + 3.2e+02f));
        v10 = (v4 + 0x350);
        vC = 0;
        while (vC < 128) {
            if (*(s32 *)v10 > 0) {
                switch (((*(s32 *)v10) & 255)) {
                case 1:
                    func_014407D8(v10);
                    break;
                case 2:
                    func_01440A08(v10);
                    if (((((f32)(syRand())) / 32768.0f) < 0.05f)) {
                        v20 = (M(f32, v10, 0x8) + (((((f32)(syRand())) / 32768.0f) - 0.5f) * 64.0f));
                        v24 = (M(f32, v10, 0xc) + 32.0f);
                        v28 = (M(f32, v10, 0x10) + (((((f32)(syRand())) / 32768.0f) - 0.5f) * 64.0f));
                        FxMod144Spawn(4, ((u8 *)&v20), 0, a0);
                    }
                    break;
                case 3:
                    func_01440BE0(v10);
                    if (((((f32)(syRand())) / 32768.0f) < 0.15f)) {
                        v30 = (M(f32, v10, 0x8) + (((((f32)(syRand())) / 32768.0f) - 0.5f) * 128.0f));
                        v34 = ((M(f32, v10, 0xc) + M(f32, v10, 0x18)) + (((((f32)(syRand())) / 32768.0f) - 0.5f) * 64.0f));
                        v38 = (M(f32, v10, 0x10) + (((((f32)(syRand())) / 32768.0f) - 0.5f) * 128.0f));
                        FxMod144Spawn(4, ((u8 *)&v30), 0, a0);
                    }
                    break;
                case 4:
                    func_01440E90(v10);
                    break;
                }
            }
            vC = (vC + 1);
            v10 = (v10 + 32);
        }
        if (0.0f < M(f32, v4, 0x33c)) {
            func_01441210(v4);
        }
    }
}
