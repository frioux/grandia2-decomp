#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlActingUnitPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_01071BD8(s32);
extern s32 func_01071F08(s32);
extern s32 BtlMod107Move91Draw();
extern s32 FxMod107Spawn(s32);
extern s32 func_010730F8(s32);

void BtlMod107Move91Proc(s32 a0) {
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
            if (!ActionPartyMoveBegin(a0)) return;
            CameraStart(5, 64, a0, 0);
            M(s32, a0, 0x118) = BattleAlloc(116);
            v4 = M(s32, a0, 0x118);
            v14 = (v4 + 28);
            v10 = 0;
            while (v10 < 3) {
                *(s32 *)v14 = 0;
                v10 = (v10 + 1);
                v14 = (v14 + 28);
            }
            M(s32, v4, 0x70) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTarget(a0);
            func_01071BD8(a0);
            if (!(!(M(f32, a0, 0x38) == M(f32, a0, 0x40)) || (M(s32, a0, 0x28) != M(s32, v8, 0x40)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 3, 1.0f);
            } else if (!(M(s32, v4, 0x70) || (M(s32, a0, 0x28) != M(s32, v8, 0x44)))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0xa8) = ((s32)((((double)atan2f((M(f32, vC, 0x80) - M(f32, a0, 0x80)), (M(f32, vC, 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
            M(s32, a0, 0x28) = M(s32, v8, 0x3c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x74);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x54)++;
        case 1:
            if (BtlUnitMoveToward(a0, (vC + 128), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), 3.5e+02f, 0)) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x104) = BtlMod107Move91Draw;
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            if (3e+02f < njSqrt((((M(f32, vC, 0x80) - M(f32, a0, 0x80)) * (M(f32, vC, 0x80) - M(f32, a0, 0x80))) + ((M(f32, vC, 0x88) - M(f32, a0, 0x88)) * (M(f32, vC, 0x88) - M(f32, a0, 0x88)))))) {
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
                BtlHitResolve(a0, vC, ((M(s32, a0, 0xa8)) + 0x8000));
                FxMod107Spawn(a0);
                BtlCamShakeStart(20, 3e+01f, 0.0f, 1e+01f, 0.0f, 0);
            }
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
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
        }
        break;
    case 3:
        if (M(s32, a0, 0x4c) >= 4) {
            M(s32, a0, 0x28) = M(s32, v8, 0x38);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x70);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                BtlFindOpenSpots(((u8 *)v20), 1);
                M(f32, a0, 0x8c) = v20[0];
                M(f32, a0, 0x94) = v20[1];
            }
            BtlChrStartRecovery(a0);
            func_01071F08(a0);
            return;
        }
        break;
    }
    func_010730F8(a0);
}
