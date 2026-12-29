#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlActingUnitPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_01131E08(s32);
extern s32 BtlMod113Reaction();
extern s32 BtlMod113CameraShot();
extern s32 BtlMod113CameraShot2();

void func_011313A0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10[4];
    f32 v20[4];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlEnemyMoveBegin(a0))) return;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x118) = BattleAlloc(12);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x8) = 1;
            CameraStart(3, 64, a0, 0);
            M(s32, a0, 0x54)++;
        case 1:
            func_01131E08(a0);
            BtlUnitTurnToTarget(a0);
            if (!((M(s32, a0, 0x4c) < 65) || M(s32, v4, 0x8))) {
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
            M(f32, a0, 0x108) = 1.0f;
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 3, ((u8 *)v10))) {
                v10[0] = (v10[0] + 2);
                if (!(*(s16 *)v10[0])) {
                    M(s32, a0, 0x108) = 0;
                } else {
                    M(f32, a0, 0x108) = 1.0f;
                }
            }
            if (0.0f < M(f32, a0, 0x108)) {
                if (BtlUnitMoveToward(a0, (vC + 128), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), 2e+02f, 0)) {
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
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            CameraStart(0, 0, a0, BtlMod113CameraShot);
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 1, 0)) {
                v10[0] = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
                if (M(s8, v10[0], 0x33) > 0) {
                    UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 5.0f, ((((M(s8, v10[0], 0x32)) + 1) << 8) + 3));
                } else {
                    UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 5.0f, 3);
                }
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (BtlMotionEventFind(a0, 1, 0)) {
                if (((M(s32, vC, 0x60)) & 4)) {
                    BtlHitResolve(a0, vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff));
                    M(s32, a0, 0x54) = 10;
                } else {
                    v10[0] = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
                    if (M(s8, v10[0], 0x33) > 0) {
                        UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 5.0f, ((((M(s8, v10[0], 0x32)) + 1) << 8) + 3));
                    } else {
                        UnitHitReaction(vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 5.0f, 3);
                    }
                    BtlUnitSetReactionHandler(vC, BtlMod113Reaction);
                    M(s32, a0, 0x54)++;
                    M(s32, a0, 0x4c) = 0;
                }
            }
            break;
        case 3:
            if (!((M(s32, a0, 0x4c) < 8) || !(M(f32, vC, 0x84) == 0.0f))) {
                CameraStart(0, 0, a0, BtlMod113CameraShot2);
                BtlHitResolve(a0, vC, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff));
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 4:
            if (M(s32, a0, 0x4c) >= 49) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        case 10:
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
            BtlFindOpenSpots(((u8 *)v20), 1);
            M(f32, a0, 0x8c) = v20[0];
            M(f32, a0, 0x94) = v20[1];
        }
        BtlEnemyStartRecovery(a0);
        BattleFree(*(s32 *)v4);
        BattleFree(M(s32, v4, 0x4));
        BattleFree(M(s32, a0, 0x118));
        break;
    }
}
