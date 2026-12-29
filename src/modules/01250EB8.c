#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_01250AE0(s32);
extern s32 func_01250BA8(s32);
extern s32 func_01251DE0(s32, s32);
extern s32 BtlMod125Move1Draw();
extern s32 BtlMod125CameraShot();

void BtlMod125Move1Proc(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    v4 = M(s32, a0, 0x120);
    v8 = M(s32, a0, 0x118);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!BtlEnemyMoveBegin(a0)) {
                return;
            } else {
                CameraStart(5, 96, a0, 0);
                M(s32, a0, 0x118) = BattleAlloc(76);
                v8 = M(s32, a0, 0x118);
                M(s32, v8, 0x14) = M(s32, a0, 0x58);
                M(s32, v8, 0x10) = 1;
                M(s32, v8, 0x3c) = -1;
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
        case 1:
            func_01250BA8(a0);
            BtlUnitTurnToTarget(a0);
            if (!((M(s32, a0, 0x4c) < 65) || M(s32, v8, 0x10))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = M(s32, v4, 0x2c);
            M(s32, a0, 0x2c) = M(s32, v4, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x54);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlUnitMoveToward(a0, ((s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]) + 128), 1e+01f, 3.5e+02f, 0)) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = *(s32 *)v8;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 3, 0)) {
                vC = UnitPartPosition(M(s32, v8, 0x14), 1);
                M(Block12, v8, 24) = M(Block12, a0, 128);
                M(s32, v8, 0x30) = 0;
                M(f32, v8, 0x34) = ((1.0f / (BtlMotionKeyTime(a0, 3, 0) - M(f32, a0, 0x38))) * 0.5f);
                M(f32, v8, 0x24) = (*(f32 *)vC - M(f32, a0, 0x80));
                M(f32, v8, 0x28) = ((BtlUnitTop(M(s32, v8, 0x14)) - 2.3e+02f) + 0.0f);
                M(f32, v8, 0x2c) = (M(f32, vC, 0x8) - M(f32, a0, 0x88));
                CameraStart(0, 128, a0, BtlMod125CameraShot);
                BtlCamShakeStart(32, 8.0f, 0.0f, 8.0f, 0.0f, 0);
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            M(f32, v8, 0x30) = (M(f32, v8, 0x30) + M(f32, v8, 0x34));
            M(f32, a0, 0x80) = (M(f32, v8, 0x18) + (M(f32, v8, 0x24) * M(f32, v8, 0x30)));
            M(f32, a0, 0x84) = (M(f32, v8, 0x1c) + (M(f32, v8, 0x28) * M(f32, v8, 0x30)));
            M(f32, a0, 0x88) = (M(f32, v8, 0x20) + (M(f32, v8, 0x2c) * M(f32, v8, 0x30)));
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, a0, 0x104) = BtlMod125Move1Draw;
                M(s32, v8, 0x40) = 1;
                M(s32, v8, 0x48) = 0;
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            func_01251DE0(a0, v8);
            if (BtlMotionEventFind(a0, 3, 0)) {
                vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v8, 0x14)]);
                v10 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
                v14 = (M(s8, v10, 0x33) > 0 ? (((M(s8, v10, 0x32)) + 1) << 8) : 0);
                UnitHitReaction(vC, M(s32, vC, 0xa8), 0.0f, (v14 | 1));
                BtlCamShakeStart(30, 0.0f, 6.0f, 0.0f, 6.0f, 1);
                M(s32, v8, 0x38) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 4:
            func_01251DE0(a0, v8);
            v14 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v8, 0x14)]);
            v10 = UnitPartPosition(M(s32, v8, 0x14), 1);
            M(f32, a0, 0x80) = *(f32 *)v10;
            M(f32, a0, 0x84) = ((((BtlUnitTop(M(s32, v8, 0x14)) - 2.3e+02f) + ((((f32)syRand()) / 32768.0f) * 2e+01f)) - 1e+01f) + 0.0f);
            M(f32, a0, 0x88) = M(f32, v10, 0x8);
            if ((((f32)syRand()) / 32768.0f) < 0.13333334f) {
                UnitHitReaction(v14, M(s32, v14, 0xa8), 0.0f, ((((f32)syRand()) / 32768.0f) < 0.25f ? 1 : 0));
            }
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, v8, 0x38)++;
                if (M(s32, v8, 0x38) == 2) {
                    BtlMotionSetTime(a0, (M(f32, a0, 0x44) + 0.5f));
                    M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                    M(f32, a0, 0x40) = M(f32, a0, 0x44);
                    M(s32, a0, 0x34) = 0;
                    M(s32, v8, 0x40)++;
                    BtlCamShakeStart(60, 6.0f, 0.0f, 6.0f, 0.0f, 1);
                    M(f32, v8, 0x30) = 1.0f;
                    M(f32, v8, 0x34) = ((1.0f / (BtlMotionKeyTime(a0, 3, 0) - M(f32, a0, 0x38))) * 0.5f);
                    M(f32, v8, 0x24) = (M(f32, a0, 0x80) - M(f32, v8, 0x18));
                    M(f32, v8, 0x28) = (BtlUnitTop(M(s32, v8, 0x14)) - M(f32, v8, 0x1c));
                    M(f32, v8, 0x2c) = (M(f32, a0, 0x88) - M(f32, v8, 0x20));
                    BtlUnitHitAreaTargets(a0, 0);
                    M(s32, a0, 0x54)++;
                } else {
                    BtlMotionSetTime(a0, M(f32, a0, 0x40));
                }
            }
            break;
        case 5:
            func_01251DE0(a0, v8);
            M(f32, v8, 0x30) = (M(f32, v8, 0x30) - M(f32, v8, 0x34));
            M(f32, a0, 0x80) = (M(f32, v8, 0x18) + (M(f32, v8, 0x24) * M(f32, v8, 0x30)));
            M(f32, a0, 0x84) = (M(f32, v8, 0x1c) + (M(f32, v8, 0x28) * M(f32, v8, 0x30)));
            M(f32, a0, 0x88) = (M(f32, v8, 0x20) + (M(f32, v8, 0x2c) * M(f32, v8, 0x30)));
            if (BtlMotionEventFind(a0, 3, 0)) {
                BtlCamShakeStart(32, 8.0f, 0.0f, 8.0f, 0.0f, 0);
                M(s32, a0, 0x54)++;
            }
            break;
        case 6:
            if (M(f32, a0, 0x38) == M(f32, a0, 0x44)) {
                M(s32, a0, 0x104) = 0;
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, a0, 0x4c) == 32) {
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
            CameraStart(1, 64, 0, 0);
            M(s32, a0, 0x28) = M(s32, v4, 0x2c);
            M(s32, a0, 0x2c) = M(s32, v4, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x54);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                BtlFindOpenSpots(((u8 *)v20), 1);
                M(f32, a0, 0x8c) = v20[0];
                M(f32, a0, 0x94) = v20[1];
            }
            BtlEnemyStartRecovery(a0);
            func_01250AE0(a0);
            break;
        }
        break;
    }
}
