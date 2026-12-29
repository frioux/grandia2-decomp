#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_01252BB8(s32);
extern s32 func_01252D70(s32);

void BtlMod125Move2Proc(s32 a0) {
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
            if (!BtlEnemyMoveBegin(a0)) return;
            CameraStart(5, 96, a0, 0);
            M(s32, a0, 0x118) = BattleAlloc(12);
            v8 = M(s32, a0, 0x118);
            M(s32, v8, 0x8) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            func_01252BB8(a0);
            BtlUnitTurnToTarget(a0);
            if (!((M(s32, a0, 0x4c) < 65) || M(s32, v8, 0x8))) {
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
            if (BtlUnitMoveToward(a0, ((s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]) + 128), 1e+01f, 2e+02f, 0)) {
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
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
        case 2:
        case 3:
            if (BtlMotionEventFind(a0, 1, 0)) {
                vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
                v10 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
                v14 = (M(s8, v10, 0x33) > 0 ? ((((M(s8, v10, 0x32)) + 1) << 8) + 3) : 3);
                UnitHitReaction(vC, ((s32)((((double)atan2f((M(f32, a0, 0x80) - M(f32, vC, 0x80)), (M(f32, a0, 0x88) - M(f32, vC, 0x88)))) * 65536.0) / 6.283184)), 0.0f, v14);
                M(s32, a0, 0x54)++;
            }
            break;
        case 4:
            if (BtlMotionEventFind(a0, 1, 0)) {
                BtlUnitHitAreaTargets(a0, 0);
            }
            if (2.4e+02f < ((f32)(M(s32, a0, 0x4c)))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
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
        func_01252D70(a0);
        break;
    }
}
