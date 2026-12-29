#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlActingUnitPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_01054CE0(s32);
extern s32 func_01054EE0(s32);
extern s32 BtlMod105CameraShot4();

void BtlMod105Move81Proc(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10[4];
    f32 v20;
    f32 v24;
    f32 v28;
    s32 v2C;
    s32 pad30;
    s32 pad34;
    s32 pad38;
    s32 pad3C;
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
            M(s32, a0, 0x118) = BattleAlloc(12);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x8) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTarget(a0);
            func_01054CE0(a0);
            if (!(!(M(f32, a0, 0x38) == M(f32, a0, 0x40)) || (M(s32, a0, 0x28) != M(s32, v8, 0x40)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 3, 1.0f);
            } else if (!(M(s32, v4, 0x8) || (M(s32, a0, 0x28) != M(s32, v8, 0x44)))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                SePlayHeld(0x36a, 0);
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
            CameraStart(0, 64, a0, BtlMod105CameraShot4);
            M(s32, a0, 0x28) = M(s32, v8, 0x3c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x74);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            FxAfterimageStart(a0, 12, 2);
            v10[0] = v10[1] = v10[2] = v20 = v24 = v28 = 0.0f;
            *(s32 *)&v10[3] = 27;
            v2C = 28;
            FxTraceStart(a0, 0, ((u8 *)v10), 8, 8);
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
            }
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            if (BtlMotionEventFind(a0, 1, 0)) {
                UnitHitReaction(vC, ((M(s32, a0, 0xa8)) + 0x8000), 0.0f, 3);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 4:
            if (M(s32, a0, 0x4c) == 10) {
                SePlayHeld(0x36b, 0);
            }
            if (BtlMotionEventFind(a0, 1, 0)) {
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
            func_01054EE0(a0);
            break;
        }
        break;
    }
}
