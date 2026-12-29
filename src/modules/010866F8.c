#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlActingUnitPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_01086328(s32);
extern s32 func_01086658(s32);
extern s32 BtlMod108Move99Draw();
extern s32 FxMod108Spawn2(s32);
extern s32 func_01087EB8(s32);
extern s32 BtlMod108CameraShot5();
extern s32 BtlMod108CameraShot6();
extern s32 BtlMod108CameraShot7();
extern s32 BtlMod108CameraShot8();

void BtlMod108Move99Proc(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    f32 v30;
    f32 v34;
    f32 v38;
    s32 v3C;
    f32 v40[4];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!ActionPartyMoveBegin(a0)) return;
            CameraStart(4, 64, a0, 0);
            M(s32, a0, 0x118) = BattleAlloc(180);
            v4 = M(s32, a0, 0x118);
            v14 = (v4 + 32);
            M(s32, v4, 0x1c) = 0;
            v10 = 0;
            while (v10 < 4) {
                *(s32 *)v14 = 0;
                v10 = (v10 + 1);
                v14 = (v14 + 36);
            }
            M(s32, v4, 0xb0) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTarget(a0);
            func_01086328(a0);
            if (!(!(M(f32, a0, 0x38) == M(f32, a0, 0x40)) || (M(s32, a0, 0x28) != M(s32, v8, 0x40)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 3, 1.0f);
            } else if (!(M(s32, v4, 0xb0) || (M(s32, a0, 0x28) != M(s32, v8, 0x44)))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                SePlayHeld(0x3a4, 0);
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTarget(a0);
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            M(s32, a0, 0xa8) = ((s32)((((double)atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
            CameraStart(0, 64, a0, BtlMod108CameraShot5);
            EnvStageSetFlags(0);
            EnvSkySetColor(0.0f, 0.0f, 0.0f);
            v14 = 0;
            while (v14 < 12) {
                M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v14]), 0x8) = ((M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v14]), 0x8)) & (-5));
                v14 = (v14 + 1);
            }
            M(s32, a0, 0x28) = M(s32, v8, 0x3c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x74);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            FxAfterimageStart(a0, 12, 2);
            v20[0] = v20[1] = v20[2] = v30 = v34 = v38 = 0.0f;
            *(s32 *)&v20[3] = 29;
            v3C = 30;
            FxTraceStart(a0, 0, ((u8 *)v20), 8, 8);
            M(s32, a0, 0x54)++;
        case 3:
            if (BtlUnitMoveToward(a0, (vC + 128), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), 2.7e+02f, 0)) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x104) = BtlMod108Move99Draw;
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            BtlMotionSetTime(a0, (BtlMotionKeyTime(a0, 3, 0) + 0.5f));
            if (2.2e+02f < njSqrt((((M(f32, vC, 0x80) - M(f32, a0, 0x80)) * (M(f32, vC, 0x80) - M(f32, a0, 0x80))) + ((M(f32, vC, 0x88) - M(f32, a0, 0x88)) * (M(f32, vC, 0x88) - M(f32, a0, 0x88)))))) {
                M(f32, a0, 0x108) = ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f));
                if (12.0f < M(f32, a0, 0x108)) {
                    M(f32, a0, 0x108) = 12.0f;
                }
            } else {
                M(s32, a0, 0x108) = 0;
            }
            M(s32, a0, 0x54)++;
        case 1:
        case 2:
            if (0.0f < M(f32, a0, 0x108)) {
                BtlUnitMoveToward(a0, (vC + 128), M(f32, a0, 0x108), 0.0f, 0);
                M(f32, a0, 0x108) = (M(f32, a0, 0x108) - (((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)) / 2e+01f));
            }
            if (BtlMotionEventFind(a0, 1, 0)) {
                UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 0.0f, 3);
                FxMod108Spawn2(a0);
                if (M(s32, a0, 0x54) == 2) {
                    SePlayHeld(0x3a5, 0);
                }
            }
            if (BtlMotionEventFind(a0, 3, 0)) {
                if (M(s32, a0, 0x54) == 1) {
                    CameraStart(0, 0, a0, BtlMod108CameraShot6);
                } else {
                    CameraStart(0, 0, a0, BtlMod108CameraShot7);
                }
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            if (BtlMotionEventFind(a0, 1, 0)) {
                UnitHitReaction(vC, ((M(s32, a0, 0xa8)) + 0x8000), 0.0f, 3);
                EnvStageSetFlags(1);
                EnvSkySetColor(1.0f, 1.0f, 1.0f);
                v14 = 0;
                while (v14 < 12) {
                    M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v14]), 0x8) = ((M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v14]), 0x8)) | 4);
                    v14 = (v14 + 1);
                }
                FxMod108Spawn2(a0);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 4:
            if (BtlMotionEventFind(a0, 1, 0)) {
                CameraStart(0, 0, a0, BtlMod108CameraShot8);
                FxMod108Spawn2(a0);
                BtlHitResolve(a0, vC, ((M(s32, a0, 0xa8)) + 0x8000));
                M(s32, a0, 0x54)++;
            }
            break;
        case 7:
            BtlUnitMoveDir(a0, ((M(s32, a0, 0xa8)) + 0x8000), 2.0f, 3);
        case 5:
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, a0, 0x54)++;
            }
            break;
        case 6:
        case 8:
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, a0, 0x54) = 7;
                FxAfterimageStop(a0);
                FxTraceStopAll(*(s32 *)a0);
            }
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                FxAfterimageStop(a0);
                FxTraceStopAll(*(s32 *)a0);
                M(s32, a0, 0x28) = M(s32, v8, 0x38);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x70);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 3:
        if (M(s32, a0, 0x4c) < 32) {
            BtlUnitsSetSpeed(0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
            BtlUnitsSetSpeed(a0, 3, 1.0f);
        } else {
            M(s32, a0, 0x104) = 0;
            CameraStart(1, 64, 0, 0);
            BtlUnitsSetSpeed(0, 7, 1.0f);
            M(s32, a0, 0x50)++;
            M(s32, a0, 0x54) = 0;
            M(s32, a0, 0x4c) = 0;
        }
        break;
    case 4:
        if (M(s32, a0, 0x4c) >= 3) {
            if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                BtlFindOpenSpots(((u8 *)v40), 1);
                M(f32, a0, 0x8c) = v40[0];
                M(f32, a0, 0x94) = v40[1];
            }
            BtlChrStartRecovery(a0);
            func_01086658(a0);
            return;
        }
        break;
    }
    func_01087EB8(a0);
}
