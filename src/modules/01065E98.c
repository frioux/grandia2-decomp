#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlActingUnitPtr[];
extern u8 btlFlareStrengthPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_01065BD8(s32);
extern s32 func_01065E00(s32);
extern s32 BtlMod106CameraShot6();
extern s32 BtlMod106CameraShot7();
extern s32 BtlMod106CameraShot8();
extern s32 BtlMod106CameraShot9();

void BtlMod106Move87Proc(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    f32 v30;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!ActionPartyMoveBegin(a0)) return;
            CameraStart(0, 64, a0, BtlMod106CameraShot6);
            M(s32, a0, 0x118) = BattleAlloc(20);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0xc) = 0;
            M(s32, a0, 0x108) = 0;
            M(s32, a0, 0x4c) = 0;
            M(s32, v4, 0x10) = 1;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTarget(a0);
            func_01065BD8(a0);
            if (!(!(M(f32, a0, 0x38) == M(f32, a0, 0x40)) || (M(s32, a0, 0x28) != M(s32, v8, 0x40)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 3, 1.0f);
            } else if (!(M(s32, v4, 0x10) || (M(s32, a0, 0x28) != M(s32, v8, 0x44)))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                SePlayHeld(0x37c, 0);
                M(s32, a0, 0x4c) = -120;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, a0, 0x4c) < 0) {
                if (M(s32, a0, 0x4c) == -50) {
                    EnvStageSetFlags(0);
                    EnvSkySetColor(0.0f, 0.0f, 0.0f);
                    v10 = 0;
                    while (v10 < 12) {
                        M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v10]), 0x8) = ((M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v10]), 0x8)) & (-5));
                        v10 = (v10 + 1);
                    }
                    *(s32 *)(*(s32 *)btlFlareStrengthPtr) = 0;
                }
                BtlUnitTurnToTarget(a0);
                return;
            }
            CameraStart(0, 160, a0, BtlMod106CameraShot7);
            FxAfterimageStart(a0, 36, 3);
            M(s32, a0, 0xa8) = ((s32)((((double)atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
            M(s32, a0, 0x28) = M(s32, v8, 0x3c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x74);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x54)++;
            break;
        case 1:
            if (BtlUnitMoveToward(a0, (vC + 128), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), 1.5e+02f, 0)) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = M(s32, v8, 0x68);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0xa0);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x8);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            if (1e+02f < njSqrt((((M(f32, vC, 0x80) - M(f32, a0, 0x80)) * (M(f32, vC, 0x80) - M(f32, a0, 0x80))) + ((M(f32, vC, 0x88) - M(f32, a0, 0x88)) * (M(f32, vC, 0x88) - M(f32, a0, 0x88)))))) {
                M(f32, a0, 0x108) = ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f));
                if (12.0f < M(f32, a0, 0x108)) {
                    M(f32, a0, 0x108) = 12.0f;
                }
            }
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 1, 0)) {
                M(s32, v4, 0xc)++;
                UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 2e+01f, 3);
                if (M(s32, v4, 0xc) >= 4) {
                    M(f32, a0, 0x108) = ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f));
                    if (12.0f < M(f32, a0, 0x108)) {
                        M(f32, a0, 0x108) = 12.0f;
                    }
                    M(s32, a0, 0x50)++;
                    M(s32, a0, 0x54) = 0;
                    M(s32, a0, 0x4c) = 0;
                } else {
                    M(f32, a0, 0x108) = (((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)) * 0.5f);
                    if (9.0f < M(f32, a0, 0x108)) {
                        M(f32, a0, 0x108) = 9.0f;
                    }
                }
            }
            break;
        }
        break;
    case 3:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, a0, 0x4c) >= 8) {
                CameraStart(0, 96, a0, BtlMod106CameraShot8);
                FxTraceStopAll(*(s32 *)a0);
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 2:
            M(s32, a0, 0xa8) = ((s32)((((double)atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
            if (BtlMotionEventFind(a0, 1, 0)) {
                M(s32, v4, 0xc)++;
                if (M(s32, v4, 0xc) == 10) {
                    CameraStart(0, 64, a0, BtlMod106CameraShot9);
                    BtlHitResolve(a0, vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff));
                    M(s32, a0, 0x54)++;
                } else if (M(s32, v4, 0xc) == 8) {
                    UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 1.2e+02f, 3);
                } else {
                    UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 2e+01f, 3);
                }
            }
            break;
        case 3:
            if (BtlMotionEventFind(a0, 3, 0)) {
                EnvStageSetFlags(1);
                EnvSkySetColor(1.0f, 1.0f, 1.0f);
                v10 = 0;
                while (v10 < 12) {
                    M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v10]), 0x8) = ((M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v10]), 0x8)) | 4);
                    v10 = (v10 + 1);
                }
                *(f32 *)(*(s32 *)btlFlareStrengthPtr) = 1.0f;
            }
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                CameraStart(1, 64, 0, 0);
                FxTraceStopAll(*(s32 *)a0);
                FxAfterimageStop(a0);
                M(s32, a0, 0x28) = M(s32, v8, 0x38);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x70);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 4:
            if (M(s32, a0, 0x4c) < 32) {
                BtlUnitsSetSpeed(0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
                BtlUnitsSetSpeed(a0, 3, 1.0f);
            } else {
                BtlUnitsSetSpeed(0, 7, 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 4:
        if (M(s32, a0, 0x4c) >= 3) {
            if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                BtlFindOpenSpots(((u8 *)v20), 1);
                M(f32, a0, 0x8c) = v20[0];
                M(f32, a0, 0x94) = v20[1];
            }
            BtlChrStartRecovery(a0);
            func_01065E00(a0);
            return;
        }
        break;
    }
    if (0.0f < M(f32, a0, 0x108)) {
        BtlUnitMoveToward(a0, (vC + 128), M(f32, a0, 0x108), 0.0f, 0);
        M(f32, a0, 0x108) = (M(f32, a0, 0x108) - (((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)) / 32.0f));
    }
    if (M(s32, a0, 0x50) >= 2) {
        v10 = UnitPartPosition(*(s32 *)a0, 1);
        v30 = njSqrt((((*(f32 *)v10 - M(f32, vC, 0x80)) * (*(f32 *)v10 - M(f32, vC, 0x80))) + ((M(f32, v10, 0x8) - M(f32, vC, 0x88)) * (M(f32, v10, 0x8) - M(f32, vC, 0x88)))));
        if (((M(f32, vC, 0x70) + M(f32, a0, 0x70)) - 5e+01f) > v30) {
            M(f32, a0, 0x80) = (M(f32, a0, 0x80) + (njSin(((M(s32, a0, 0xa8)) + 0x8000)) * 6.0f));
            M(f32, a0, 0x88) = (M(f32, a0, 0x88) + (njCos(((M(s32, a0, 0xa8)) + 0x8000)) * 6.0f));
        }
    }
}
