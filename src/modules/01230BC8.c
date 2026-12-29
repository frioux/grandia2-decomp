#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_01230108(s32);
extern s32 func_01230818(s32);
extern s32 func_01230938(s32, s32);
extern s32 func_012315D0(s32, s32);
extern s32 BtlMod123Draw();
extern s32 BtlMod123CameraShot();
extern s32 BtlMod123CameraShot2();

void func_01230BC8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    f32 v14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlEnemyMoveBegin(a0))) return;
            M(s32, a0, 0x118) = BattleAlloc(0x133c);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x310) = M(s32, a0, 0x58);
            CameraStart(0, 64, a0, BtlMod123CameraShot);
            M(s32, v4, 0x8) = 1;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTarget(a0);
            func_01230108(a0);
            if (!(M(s32, v4, 0x8))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
            M(s32, a0, 0xa8) = ((s32)((((double)(atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 3, 0)) {
                func_01230938(a0, v4);
                CameraStart(0, 64, a0, BtlMod123CameraShot2);
                M(s32, a0, 0x104) = BtlMod123Draw;
                M(s32, a0, 0x54)++;
                SePlayHeld(0x579, 0);
            }
            break;
        case 2:
            func_012315D0(a0, v4);
            M(f32, v4, 0x334) = (((((f32)(syRand())) / 32768.0f) * 0.25f) + 0.75f);
            if (0.0f < M(f32, v4, 0x314)) {
                M(f32, v4, 0x318) = (M(f32, v4, 0x318) + (M(f32, v4, 0x324) * 3e+01f));
                M(f32, v4, 0x31c) = (M(f32, v4, 0x31c) + (M(f32, v4, 0x328) * 3e+01f));
                M(f32, v4, 0x320) = (M(f32, v4, 0x320) + (M(f32, v4, 0x32c) * 3e+01f));
                M(f32, v4, 0x314) = (M(f32, v4, 0x314) - 3e+01f);
            } else {
                BtlUnitHitAreaTargets(a0, 0);
                M(s32, v4, 0x308) = 1;
                njUnitVector((v4 + 0x324));
                M(s32, v4, 0x338) = EnvLightAlloc(0x50000);
                v10 = UnitPartPosition(M(s32, v4, 0x310), 1);
                EnvLightSetPosition(M(s32, v4, 0x338), *(f32 *)v10, M(f32, v10, 0x4), M(f32, v10, 0x8));
                EnvLightSetIntensity(M(s32, v4, 0x338), 0.0f);
                EnvShadowSetLightSlot(M(s32, v4, 0x338));
                SePlayHeld(0x57a, 0);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            func_012315D0(a0, v4);
            M(f32, v4, 0x334) = (((((f32)(syRand())) / 32768.0f) * 0.25f) + 0.75f);
            if (M(s32, a0, 0x4c) == 60) {
                CameraStart(1, 64, 0, 0);
                M(s32, v4, 0x308) = 2;
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 4:
            if (M(s32, a0, 0x4c) < 33) {
                v14 = ((njCos(((M(s32, a0, 0x4c)) * 0x400)) * 0.5f) + 0.5f);
                M(f32, v4, 0x334) = ((((((f32)(syRand())) / 32768.0f) * 0.25f) + 0.75f) * v14);
                EnvShadowSetLightBlend((v14 * 0.9f));
                EnvLightBlendDirection(0.0f, -1.0f, 0.0f, v14);
            }
            if (!(func_012315D0(a0, v4) || !(M(f32, a0, 0x38) == M(f32, a0, 0x40)))) {
                M(s32, a0, 0x104) = 0;
                EnvShadowSetLightBlend(0.0f);
                EnvLightFree(M(s32, v4, 0x330));
                EnvLightFree(M(s32, v4, 0x338));
                EnvLightBlendDirection(1.0f, 0.0f, 0.0f, 0.0f);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        if (M(s32, a0, 0x4c) >= 4) {
            M(s32, a0, 0x28) = M(s32, v8, 0x2c);
            M(s32, a0, 0x2c) = M(s32, v8, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x54);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                BtlFindOpenSpots(((u8 *)v20), 1);
                M(f32, a0, 0x8c) = v20[0];
                M(f32, a0, 0x94) = v20[1];
            }
            BtlEnemyStartRecovery(a0);
            func_01230818(a0);
            break;
        }
        break;
    }
}
