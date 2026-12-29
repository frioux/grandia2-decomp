#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_01190AF8(s32);
extern s32 func_01190CB0(s32);

void func_01190108(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    f32 v30[4];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlEnemyMoveBegin(a0))) return;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x118) = BattleAlloc(20);
            v4 = M(s32, a0, 0x118);
            *(s32 *)v4 = 1;
            M(s32, a0, 0x54)++;
        case 1:
            func_01190AF8(a0);
            BtlUnitTurnToTarget(a0);
            if (!((M(s32, a0, 0x4c) < 65) || *(s32 *)v4)) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = M(s32, v8, 0x2c);
            M(s32, a0, 0x2c) = M(s32, v8, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x54);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(Block12, a0, 140) = M(Block12, a0, 128);
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlUnitMoveToward(a0, (vC + 128), 1e+01f, 1e+02f, 0)) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x28) = M(s32, v4, 0x4);
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x8);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0xa8) = ((s32)((((double)(atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
            M(f32, v4, 0xc) = (M(f32, vC, 0x80) - M(f32, a0, 0x80));
            M(f32, v4, 0x10) = (M(f32, vC, 0x88) - M(f32, a0, 0x88));
            M(s32, a0, 0x54)++;
        case 1:
            if (((M(s32, a0, 0x60)) & 2)) {
                PtclBtlDustSpawn(128, M(f32, a0, 0x80), M(f32, a0, 0x88), 0);
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            M(f32, a0, 0x80) = (M(f32, a0, 0x80) + (M(f32, v4, 0xc) * 0.03846154f));
            M(f32, a0, 0x88) = (M(f32, a0, 0x88) + (M(f32, v4, 0x10) * 0.03846154f));
            if (!((M(s32, a0, 0x60)) & 2)) {
                UnitHitReaction(vC, ((M(s32, a0, 0xa8)) + 0x8000), 0.0f, 0);
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            if (((M(s32, a0, 0x60)) & 2)) {
                M(s32, a0, 0x54)++;
            }
        case 4:
            if (M(s32, a0, 0x54) == 4) {
                M(f32, a0, 0x80) = (M(f32, a0, 0x80) - (M(f32, v4, 0xc) * 0.055555556f));
                M(f32, a0, 0x88) = (M(f32, a0, 0x88) - (M(f32, v4, 0x10) * 0.055555556f));
                if (!((M(s32, a0, 0x60)) & 2)) {
                    PtclBtlDustSpawn(128, M(f32, a0, 0x80), M(f32, a0, 0x88), 0);
                    M(s32, a0, 0x54)++;
                }
            } else {
                v10 = UnitPartPosition(M(s32, a0, 0x58), 1);
                M(f32, a0, 0x80) = *(f32 *)v10;
                M(f32, a0, 0x88) = M(f32, v10, 0x8);
            }
            if (BtlMotionEventFind(a0, 3, 0)) {
                *(Block12 *)((u8 *)v20) = *(Block12 *)(UnitPartPosition(*(s32 *)a0, 1));
                v20[1] = (v20[1] - 2e+01f);
                FxHitSpawn(1, *(s32 *)a0, ((u8 *)v20), 0);
                UnitHitReaction(vC, ((M(s32, a0, 0xa8)) + 0x8000), 0.0f, 2);
            }
            if (BtlMotionEventFind(a0, 1, 0)) {
                BtlHitResolve(a0, vC, ((M(s32, a0, 0xa8)) + 0x8000));
            }
            break;
        case 5:
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
        CameraStart(1, 64, 0, 0);
        M(s32, a0, 0x28) = M(s32, v8, 0x2c);
        M(s32, a0, 0x2c) = M(s32, v8, 0x40);
        M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x54);
        M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
        M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
        if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
            BtlFindOpenSpots(((u8 *)v30), 1);
            M(f32, a0, 0x8c) = v30[0];
            M(f32, a0, 0x94) = v30[1];
        }
        BtlEnemyStartRecovery(a0);
        func_01190CB0(a0);
        break;
    }
}
