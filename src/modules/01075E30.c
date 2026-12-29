#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 FxTraceSetColorsSlot[];
extern u8 btlUnitsPtr[];
extern u8 btlActingUnitPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_01075A00(s32);
extern s32 func_01075D38(s32);
extern s32 BtlMod107Move93Draw();
extern s32 func_01077240(s32);
extern s32 func_010772F0(s32);
extern s32 func_01077A00(s32);

void BtlMod107Move93Proc(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    f32 v14;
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
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!ActionPartyMoveBegin(a0)) return;
                CameraStart(5, 64, a0, 0);
                M(s32, a0, 0x118) = BattleAlloc(0x1038);
                v4 = M(s32, a0, 0x118);
                M(s32, v4, 0x18) = 0;
                vC = (v4 + 48);
                v10 = 0;
                while (v10 < 64) {
                    *(s32 *)vC = 0;
                    v10 = (v10 + 1);
                    vC = (vC + 64);
                }
                M(s32, v4, 0x1034) = 1;
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTarget(a0);
            func_01075A00(a0);
            if (!(!(M(f32, a0, 0x38) == M(f32, a0, 0x40)) || (M(s32, a0, 0x28) != M(s32, v8, 0x40)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 3, 1.0f);
            } else if (!(M(s32, v4, 0x1034) || (M(s32, a0, 0x28) != M(s32, v8, 0x44)))) {
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            M(s32, a0, 0xa8) = ((s32)((((double)atan2f((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]), 0x80) - M(f32, a0, 0x80)), (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]), 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
            v10 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
            v14 = (njSqrt((((M(f32, v10, 0x80) - M(f32, a0, 0x80)) * (M(f32, v10, 0x80) - M(f32, a0, 0x80))) + ((M(f32, v10, 0x88) - M(f32, a0, 0x88)) * (M(f32, v10, 0x88) - M(f32, a0, 0x88))))) - 3e+02f);
            M(s32, a0, 0x4c) = ((s32)(-(v14 / ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)))));
            if (M(s32, a0, 0x4c) >= 0) {
                M(s32, a0, 0x54) = 4;
                SePlayHeld(0x394, 0);
                M(s32, a0, 0x4c) = -60;
            } else {
                M(s32, a0, 0x54) = 3;
                if (M(s32, a0, 0x4c) < -60) {
                    M(s32, a0, 0x28) = M(s32, v8, 0x3c);
                    M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x74);
                    M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                    M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                    M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x8);
                    M(s32, v4, 0x1030) = -1;
                } else {
                    SePlayHeld(0x394, 0);
                    M(s32, v4, 0x1030) = ((M(s32, a0, 0x4c)) + 60);
                }
            }
            break;
        case 3:
            if (M(s32, v4, 0x1030) >= 0) {
                M(s32, a0, 0x4c)--;
                M(s32, v4, 0x1030)--;
                if (M(s32, v4, 0x1030) < 0) {
                    M(s32, a0, 0x28) = M(s32, v8, 0x3c);
                    M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x74);
                    M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                    M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                    M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x8);
                }
            } else {
                BtlUnitMoveDir(a0, M(s32, a0, 0xa8), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), 0);
                if (M(s32, a0, 0x4c) == -60) {
                    SePlayHeld(0x394, 0);
                } else if (M(s32, a0, 0x4c) >= 0) {
                    M(s32, a0, 0x50)++;
                    M(s32, a0, 0x54) = 0;
                }
            }
            break;
        case 4:
            if (M(s32, a0, 0x4c) >= 0) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            SePlayHeld(0x395, 0);
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            v20[0] = v20[1] = v20[2] = v30 = v34 = v38 = 0.0f;
            *(s32 *)&v20[3] = 23;
            v3C = 22;
            FxTraceStart(a0, 0, ((u8 *)v20), 8, 8);
            (*(s32 (**)(s32, s32, u32, s32))FxTraceSetColorsSlot)(*(s32 *)a0, 0, 0xffffd080, 0x601000);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
        case 2:
            if ((M(s32, a0, 0x60)) & 2) {
                v10 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
                BtlUnitMoveToward(a0, (v10 + 128), 1e+01f, 0.0f, 0);
                v14 = njSqrt((((M(f32, a0, 0x80) - M(f32, v10, 0x80)) * (M(f32, a0, 0x80) - M(f32, v10, 0x80))) + ((M(f32, a0, 0x88) - M(f32, v10, 0x88)) * (M(f32, a0, 0x88) - M(f32, v10, 0x88)))));
                if (((M(f32, v10, 0x70) + M(f32, a0, 0x70)) + 1e+01f) > v14) {
                    if (v14 == 0.0f) {
                        M(f32, a0, 0x88) = (M(f32, a0, 0x88) + 12.0f);
                    } else {
                        M(f32, a0, 0x80) = (M(f32, a0, 0x80) + (((M(f32, a0, 0x80) - M(f32, v10, 0x80)) / v14) * 12.0f));
                        M(f32, a0, 0x88) = (M(f32, a0, 0x88) + (((M(f32, a0, 0x88) - M(f32, v10, 0x88)) / v14) * 12.0f));
                    }
                }
            }
            if (BtlMotionEventFind(a0, 1, 0)) {
                M(s32, a0, 0x54)++;
                func_01077240(a0);
                if (M(s32, a0, 0x54) == 3) {
                    BtlUnitHitAreaTargets(a0, 0);
                    BtlCamShakeStart(40, 6e+01f, 0.0f, 4e+01f, 0.0f, 0);
                } else {
                    M(s32, a0, 0x104) = BtlMod107Move93Draw;
                    UnitHitReaction((s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]), (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff), 1.5e+02f, 3);
                    BtlCamShakeStart(26, 15.0f, 0.0f, 1e+01f, 0.0f, 0);
                }
            }
            break;
        case 3:
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                CameraStart(1, 64, 0, 0);
                FxTraceStopAll(*(s32 *)a0);
                M(s32, a0, 0x28) = M(s32, v8, 0x38);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x70);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 4:
            if (M(s32, a0, 0x4c) < 32) {
                BtlUnitsSetSpeed(0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
                BtlUnitsSetSpeed(a0, 3, 1.0f);
            } else {
                M(s32, a0, 0x104) = 0;
                BtlUnitsSetSpeed(0, 7, 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 2:
        if (M(s32, a0, 0x4c) >= 4) {
            if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                BtlFindOpenSpots(((u8 *)v40), 1);
                M(f32, a0, 0x8c) = v40[0];
                M(f32, a0, 0x94) = v40[1];
            }
            BtlChrStartRecovery(a0);
            func_01075D38(a0);
        }
        return;
    }
    func_010772F0(a0);
    func_01077A00(a0);
}
