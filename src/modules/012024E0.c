#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_01201EC0(s32);
extern s32 func_01202018(s32);
extern s32 func_01202C38(s32, s32);
extern s32 BtlMod120Move1Draw();

void BtlMod120Move1Proc(s32 a0) {
    s32 v4;
    s32 v8;
    s32 padC;
    f32 v10[4];
    v4 = M(s32, a0, 0x120);
    v8 = M(s32, a0, 0x118);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlEnemyMoveBegin(a0))) {
                return;
            } else {
                CameraStart(5, 64, a0, 0);
                M(s32, a0, 0x118) = BattleAlloc(80);
                v8 = M(s32, a0, 0x118);
                M(s32, v8, 0x20) = 1;
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
        case 1:
            func_01202018(a0);
            BtlUnitTurnToTarget(a0);
            if (!((M(s32, a0, 0x4c) < 65) || M(s32, v8, 0x20))) {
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
            if (BtlUnitMoveToward(a0, (((s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)])) + 128), 1e+01f, 1.7e+02f, 0)) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x104) = BtlMod120Move1Draw;
            M(f32, M(s32, v8, 0x8), 0x8) = M(f32, M(s32, v8, 0x10), 0x8) = M(f32, a0, 0x80);
            M(f32, M(s32, v8, 0x8), 0xc) = M(f32, M(s32, v8, 0x10), 0xc) = (M(f32, a0, 0x84) + -45.0f);
            M(f32, M(s32, v8, 0x8), 0x10) = M(f32, M(s32, v8, 0x10), 0x10) = M(f32, a0, 0x88);
            M(s32, M(s32, v8, 0x8), 0x18) = M(s32, M(s32, v8, 0x10), 0x18) = M(s32, a0, 0xa8);
            M(f32, v8, 0x28) = M(f32, v8, 0x2c) = M(f32, v8, 0x30) = 0.0f;
            M(s32, v8, 0x44) = EnvLightAlloc(0x10000);
            EnvLightSetColor(M(s32, v8, 0x44), 1.0f, 1.0f, 0.0f, 0.3f);
            EnvLightSetRange(M(s32, v8, 0x44), 2e+02f, 3e+02f);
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
            func_01202C38(a0, v8);
            break;
        case 2:
            if (M(s32, a0, 0x4c) == 40) {
                EnvLightFree(M(s32, v8, 0x44));
                BtlUnitHitAreaTargets(a0, 0);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
        if (M(s32, a0, 0x4c) >= 4) {
            CameraStart(1, 64, 0, 0);
            M(s32, a0, 0x28) = M(s32, v4, 0x2c);
            M(s32, a0, 0x2c) = M(s32, v4, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x54);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                BtlFindOpenSpots(((u8 *)v10), 1);
                M(f32, a0, 0x8c) = v10[0];
                M(f32, a0, 0x94) = v10[1];
            }
            BtlEnemyStartRecovery(a0);
            func_01201EC0(a0);
        }
        break;
    }
}
