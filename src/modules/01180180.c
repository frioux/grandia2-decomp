#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_011809D0(s32);
extern s32 BtlMod118Draw();
extern s32 func_01180DE0(s32);
extern s32 BtlMod118CameraShot();

void func_01180180(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10[4];
    f32 v20;
    s32 pad24;
    s32 pad28;
    s32 pad2C;
    f32 v30[4];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlEnemyMoveBegin(a0))) return;
            CameraStart(0, 64, a0, BtlMod118CameraShot);
            M(s32, a0, 0x118) = BattleAlloc(56);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x10) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            func_011809D0(a0);
            BtlUnitTurnToTarget(a0);
            if (!(M(s32, v4, 0x10))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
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
            if ((BtlMotionKeyTime(a0, 3, 0) <= (M(f32, a0, 0x38) + 0.5f))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(f32, v4, 0x34) = 1.0f;
            v10[0] = v10[1] = v10[2] = 0.0f;
            *(s32 *)&v10[3] = 19;
            BtlUnitCalcModelPoints(a0, ((u8 *)v10), 1);
            M(Block12, v4, 24) = *(Block12 *)((u8 *)v10);
            M(s32, v4, 0x24) = 0;
            v20 = (njSqrt((((M(f32, vC, 0x80) - M(f32, v4, 0x18)) * (M(f32, vC, 0x80) - M(f32, v4, 0x18))) + ((M(f32, vC, 0x88) - M(f32, v4, 0x20)) * (M(f32, vC, 0x88) - M(f32, v4, 0x20))))) / 2e+01f);
            M(f32, v4, 0x28) = ((M(f32, vC, 0x80) - M(f32, v4, 0x18)) / v20);
            M(f32, v4, 0x2c) = ((((M(f32, vC, 0x84) + M(f32, M(s32, M(s32, vC, 0x20), 0x2c), 0xc)) - M(f32, v4, 0x1c)) / v20) - ((v20 / 2.0f) * -1.0f));
            M(f32, v4, 0x30) = ((M(f32, vC, 0x88) - M(f32, v4, 0x20)) / v20);
            M(s32, v4, 0x14) = FxTrailCreate((v4 + 24), (v4 + 52), 16, 8, (M(f32, M(s32, M(s32, v4, 0x8), 0x4), 0x14) * 0.5f), 0.0f);
            PointTrailSetColors(M(s32, v4, 0x14), 0xff806000, 0x806000);
            M(s32, a0, 0x104) = BtlMod118Draw;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            func_01180DE0(a0);
            if (M(f32, v4, 0x34) <= 0.0f) {
                PointTrailFree(M(s32, v4, 0x14));
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
        CameraStart(1, 64, 0, 0);
        M(s32, a0, 0x28) = M(s32, v8, 0x28);
        M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
        M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
        M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
        M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
        if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
            BtlFindOpenSpots(((u8 *)v30), 1);
            M(f32, a0, 0x8c) = v30[0];
            M(f32, a0, 0x94) = v30[1];
        }
        BtlEnemyStartRecovery(a0);
        BattleFree(*(s32 *)v4);
        BattleFree(M(s32, v4, 0x8));
        BattleFree(M(s32, v4, 0x4));
        BattleFree(M(s32, a0, 0x118));
        break;
    }
}
