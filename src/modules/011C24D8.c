#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlUnitMaskPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_011C1970(s32);
extern s32 func_011C1F58(s32);
extern s32 func_011C20A0(s32, s32);
extern s32 func_011C2BC8(s32, s32);
extern s32 BtlMod11CDraw2();
extern s32 BtlMod11CCameraShot();
extern s32 BtlMod11CCameraShot2();

void func_011C24D8(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10[4];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlEnemyMoveBegin(a0))) {
                return;
            } else {
                M(s32, a0, 0x118) = BattleAlloc(0x323c);
                v4 = M(s32, a0, 0x118);
                M(s32, v4, 0x148) = 0;
                M(s32, v4, 0x14c) = M(s32, a0, 0x58);
                M(s32, v4, 0x150) = *(s32 *)(*(s32 *)btlUnitMaskPtr);
                M(f32, v4, 0x154) = ((f32)(M(s16, v8, 0x178)));
                M(s32, v4, 0x158) = -1;
                M(s32, v4, 0x15c) = -1;
                CameraStart(0, 64, a0, BtlMod11CCameraShot);
                *(s32 *)v4 = 1;
                M(s32, a0, 0x54)++;
            }
        case 1:
            BtlUnitTurnToTarget(a0);
            func_011C1970(a0);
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
            vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
            M(s32, a0, 0xa8) = ((s32)((((double)(atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88))))) * 65536.0) / 6.283184));
            M(s32, a0, 0x28) = M(s32, v4, 0x4);
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x8);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlMotionEventFind(a0, 3, 0)) {
                func_011C20A0(a0, v4);
                M(s32, a0, 0x104) = BtlMod11CDraw2;
                CameraStart(0, 64, a0, BtlMod11CCameraShot2);
                M(s32, v4, 0x160)++;
                M(s32, v4, 0x158) = SePlayHeld(0x7cb, (v4 + 0x168));
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, a0, 0x3c) = 0;
                M(s32, v4, 0x164) = 0;
                M(s32, v4, 0x160)++;
                if (M(s32, v4, 0x158) != -1) {
                    sdStop(M(s32, v4, 0x158));
                }
            }
            func_011C2BC8(a0, v4);
            break;
        case 3:
            M(f32, a0, 0x3c) = 0.5f;
            M(s32, a0, 0x104) = 0;
            CameraStart(1, 64, 0, 0);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x50)++;
            M(s32, a0, 0x54) = 0;
            break;
        }
        break;
    case 2:
        if (!((M(s32, a0, 0x4c) < 4) || !(M(f32, a0, 0x38) == M(f32, a0, 0x44)))) {
            M(s32, a0, 0x28) = M(s32, v8, 0x2c);
            M(s32, a0, 0x2c) = M(s32, v8, 0x40);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x54);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                BtlFindOpenSpots(((u8 *)v10), 1);
                M(f32, a0, 0x8c) = v10[0];
                M(f32, a0, 0x94) = v10[1];
            }
            BtlEnemyStartRecovery(a0);
            func_011C1F58(a0);
            break;
        }
        break;
    }
}
