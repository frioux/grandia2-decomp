#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlActingUnitPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_011C0158(s32);
extern s32 func_011C01F0(s32);
extern s32 func_011C0F90(s32, s32, s32, f32);
extern s32 BtlMod11CDraw();

void func_011C04B8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlEnemyMoveBegin(a0))) {
                return;
            } else {
                M(s32, a0, 0x118) = BattleAlloc(0x49c);
                v4 = M(s32, a0, 0x118);
                M(Block12, v4, 16) = M(Block12, vC, 128);
                M(s32, v4, 0x14) = 0;
                v10 = (v4 + 28);
                v14 = (v4 + 0x49c);
                while (((u32)v10 < v14)) {
                    M(s32, v10, 0x20) = 0;
                    v10 = (v10 + 36);
                }
                CameraStart(5, 96, a0, 0);
                *(s32 *)v4 = 1;
                M(s32, a0, 0x54)++;
            }
        case 1:
            BtlUnitTurnToTarget(a0);
            func_011C01F0(a0);
            if (!(*(s32 *)v4)) {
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
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlUnitMoveToward(a0, (vC + 128), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), 2e+02f, 0)) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
            M(s32, a0, 0xa8) = ((s32)((((double)(atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
            M(s32, a0, 0x28) = M(s32, v4, 0x4);
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x8);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x104) = BtlMod11CDraw;
            M(s32, a0, 0x54)++;
        case 1:
        case 2:
        case 3:
        case 4:
            if (BtlMotionEventFind(a0, 1, 0)) {
                v14 = ((s32)((((double)(atan2f((M(f32, a0, 0x80) - M(f32, vC, 0x80)), (M(f32, a0, 0x88) - M(f32, vC, 0x88))))) * 65536.0) / 6.283184));
                v10 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
                if (M(s8, v10, 0x33) > 0) {
                    UnitHitReaction(vC, v14, 0.0f, ((((M(s8, v10, 0x32)) + 1) << 8) + 3));
                } else {
                    UnitHitReaction(vC, v14, 0.0f, 3);
                }
                BtlCamShakeStart(8, 3.0f, 0.0f, 3.0f, 0.0f, 1);
                func_011C0F90(a0, v4, 5, 1.0f);
                M(s32, a0, 0x54)++;
            } else {
                func_011C0F90(a0, v4, 0, 0.0f);
            }
            break;
        case 5:
            if (BtlMotionEventFind(a0, 1, 0)) {
                BtlHitResolve(a0, vC, ((s32)((((double)(atan2f((M(f32, a0, 0x80) - M(f32, vC, 0x80)), (M(f32, a0, 0x88) - M(f32, vC, 0x88))))) * 65536.0) / 6.283184)));
                BtlCamShakeStart(32, 5.0f, 0.0f, 5.0f, 0.0f, 1);
                func_011C0F90(a0, v4, 10, 1.2f);
                M(s32, a0, 0x54)++;
            }
            func_011C0F90(a0, v4, 0, 0.0f);
            break;
        case 6:
            if (!(func_011C0F90(a0, v4, 0, 0.0f) || !(M(f32, a0, 0x38) == M(f32, a0, 0x40)))) {
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 7:
            if (M(s32, a0, 0x4c) == 32) {
                M(s32, a0, 0x104) = 0;
                CameraStart(1, 64, 0, 0);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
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
            func_011C0158(a0);
            break;
        }
        break;
    }
}
