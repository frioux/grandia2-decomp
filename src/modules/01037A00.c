#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_01037630(s32);
extern s32 func_01037960(s32);
extern s32 BtlMod103Move74Draw();
extern s32 BtlMod103CameraShot3();
extern s32 BtlMod103CameraShot5();
extern s32 BtlMod103CameraShot4();

void BtlMod103Move74Proc(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10[4];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(ActionPartyMoveBegin(a0))) return;
            IpPanelSetMode(4, 18, 1);
            IpGaugeSetShown(0);
            M(s32, a0, 0x118) = BattleAlloc(80);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x28) = 0;
            M(s32, v4, 0x3c) = -1;
            M(s32, a0, 0x4c) = 0;
            M(s32, v4, 0x4c) = 1;
            M(s32, a0, 0x54)++;
        case 1:
            if (((M(f32, a0, 0x38) == M(f32, a0, 0x40)) && (M(s32, a0, 0x28) == M(s32, v8, 0x40)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            func_01037630(a0);
            if (!(M(s32, v4, 0x4c))) {
                if ((njSqrt(((M(f32, vC, 0x80) * M(f32, vC, 0x80)) + (M(f32, vC, 0x88) * M(f32, vC, 0x88)))) < 1.0f)) {
                    M(s32, v4, 0x38) = ((s32)((((double)(atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
                } else {
                    M(s32, v4, 0x38) = ((s32)((((double)(atan2f(M(f32, vC, 0x80), M(f32, vC, 0x88)))) * 65536.0) / 6.283184));
                }
                M(f32, a0, 0x8c) = M(f32, v4, 0x2c) = (M(f32, vC, 0x80) - (njSin(M(s32, v4, 0x38)) * ((M(f32, vC, 0x70) * 0.4f) + 4e+02f)));
                M(f32, a0, 0x90) = M(f32, v4, 0x30) = 0.0f;
                M(f32, a0, 0x94) = M(f32, v4, 0x34) = (M(f32, vC, 0x88) - (njCos(M(s32, v4, 0x38)) * ((M(f32, vC, 0x70) * 0.4f) + 4e+02f)));
                CameraStart(0, 0, a0, BtlMod103CameraShot3);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) == 1) {
                SePlayHeld(0xb6d, 0);
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                BtlUnitsSetSpeed(0, 7, 0.0f);
                BtlUnitsSetSpeed(a0, 1, 1.0f);
                M(Block12, a0, 128) = M(Block12, v4, 44);
                M(s32, a0, 0xa8) = M(s32, v4, 0x38);
                M(s32, vC, 0xa8) = (((M(s32, v4, 0x38)) + 0x8000) & 0xffff);
                M(f32, v4, 0x40) = 1.0f;
                M(s32, v4, 0x44) = 0;
                M(s32, v4, 0x48) = 0;
                M(s32, a0, 0x104) = BtlMod103Move74Draw;
                M(s32, v4, 0x3c) = EnvLightAlloc(((0xffff - (1 << (*(s32 *)a0))) | 0x10000));
                EnvLightSetColor(M(s32, v4, 0x3c), 1.0f, 1.5f, 1.5f, 1.5f);
                EnvLightSetRange(M(s32, v4, 0x3c), 128.0f, 512.0f);
            }
            M(f32, v4, 0x44) = ((((f32)(M(s32, a0, 0x4c))) / 128.0f) * 4e+02f);
            if (M(s32, a0, 0x4c) >= 96) {
                M(s32, a0, 0x28) = *(s32 *)v4;
                M(s32, a0, 0x2c) = 0;
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, a0, 0x4c) < 129) {
                M(f32, v4, 0x44) = ((((f32)(M(s32, a0, 0x4c))) / 128.0f) * 4e+02f);
            } else {
                if (M(s32, a0, 0x4c) == 144) {
                    if (*(s32 *)(*(s32 *)gSpecialBattlePtr) == 5) {
                        CameraStart(0, 64, a0, BtlMod103CameraShot4);
                    } else {
                        CameraStart(0, 64, a0, BtlMod103CameraShot5);
                    }
                    M(s32, a0, 0x108) = 0;
                }
                if (((M(s32, a0, 0x4c) >= 224) && (M(s32, a0, 0x4c) < 0x101))) {
                    BtlUnitsSetSpeed(a0, 2, (((f32)((M(s32, a0, 0x4c)) - 224)) / 32.0f));
                }
            }
            if (0.0f < M(f32, a0, 0x40)) {
                M(f32, a0, 0x80) = (M(f32, a0, 0x80) + (njSin(M(s32, v4, 0x38)) * 2.0f));
                M(f32, a0, 0x88) = (M(f32, a0, 0x88) + (njCos(M(s32, v4, 0x38)) * 2.0f));
                if (3.7e+02f <= njSqrt((((M(f32, a0, 0x80) - M(f32, a0, 0x8c)) * (M(f32, a0, 0x80) - M(f32, a0, 0x8c))) + ((M(f32, a0, 0x88) - M(f32, a0, 0x94)) * (M(f32, a0, 0x88) - M(f32, a0, 0x94)))))) {
                    BtlMotionSetTime(a0, BtlMotionKeyTime(a0, 3, 0));
                    M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                    M(f32, a0, 0x40) = M(f32, a0, 0x44);
                    M(s32, a0, 0x34) = 0;
                    M(s32, a0, 0x3c) = 0;
                    M(s32, a0, 0x54)++;
                }
            }
            break;
        case 1:
            M(f32, v4, 0x48) = (M(f32, v4, 0x48) + 1.0f);
            M(f32, a0, 0x84) = M(f32, v4, 0x48);
            if (M(f32, v4, 0x48) >= ((M(f32, UnitPartPosition(M(s32, a0, 0x58), 1), 0x4) + BtlUnitTop(M(s32, a0, 0x58))) * 0.42f)) {
                IpPanelSetMode(4, 16, 1);
                IpGaugeSetShown(1);
                SePlayHeld(0x232, 0);
                M(f32, a0, 0x3c) = 0.5f;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (BtlMotionEventFind(a0, 1, 0)) {
                M(s32, v4, 0x28)++;
                if (M(s32, v4, 0x28) < 3) {
                    UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 3);
                    M(f32, a0, 0x108) = 15.0f;
                } else {
                    BtlHitResolve(a0, vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff));
                    M(s32, vC, 0x68) = 0;
                    M(f32, a0, 0x108) = 4e+01f;
                    M(s32, a0, 0x50)++;
                    M(s32, a0, 0x54) = 0;
                }
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (((M(s32, a0, 0x60)) & 2)) {
                CameraStart(1, 64, 0, 0);
                M(f32, a0, 0x108) = 6.0f;
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, a0, 0x3c) = 0;
            }
            M(f32, a0, 0x80) = (M(f32, a0, 0x80) - (njSin(M(s32, v4, 0x38)) * 6.0f));
            M(f32, a0, 0x88) = (M(f32, a0, 0x88) - (njCos(M(s32, v4, 0x38)) * 6.0f));
            M(f32, a0, 0x84) = (M(f32, a0, 0x84) + M(f32, a0, 0x108));
            if (M(f32, a0, 0x84) <= 0.0f) {
                M(s32, a0, 0x84) = 0;
                M(f32, a0, 0x3c) = 0.5f;
                M(s32, a0, 0x54)++;
            } else {
                M(f32, a0, 0x108) = (M(f32, a0, 0x108) - 0.5f);
            }
            break;
        case 2:
            if (((M(f32, a0, 0x38) == M(f32, a0, 0x40)) && (M(f32, v4, 0x40) <= 0.0f))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x38);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x70);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0x104) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        if (((M(s32, a0, 0x54) > 0) && (0.0f < M(f32, v4, 0x40)))) {
            M(f32, v4, 0x40) = (M(f32, v4, 0x40) - 0.015625f);
            if (M(f32, v4, 0x40) <= 0.0f) {
                M(s32, v4, 0x40) = 0;
            }
            BtlUnitsSetSpeed(0, 7, (1.0f - M(f32, v4, 0x40)));
            BtlUnitsSetSpeed(a0, 3, 1.0f);
        }
        break;
    case 3:
        if (M(s32, a0, 0x4c) >= 9) {
            BtlUnitsSetSpeed(0, 7, 1.0f);
            EnvLightFree(M(s32, v4, 0x3c));
            if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                BtlFindOpenSpots(((u8 *)v10), 1);
                M(f32, a0, 0x8c) = v10[0];
                M(f32, a0, 0x94) = v10[1];
            }
            BtlChrStartRecovery(a0);
            func_01037960(a0);
        }
        break;
    }
    if (((M(s32, v4, 0x3c) >= 0) && (0.0f < M(f32, v4, 0x40)))) {
        EnvLightSetPosition(M(s32, v4, 0x3c), M(f32, a0, 0x80), (M(f32, a0, 0x84) - 1e+01f), M(f32, a0, 0x88));
        EnvLightSetIntensity(M(s32, v4, 0x3c), M(f32, v4, 0x40));
    }
}
