#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlActingUnitPtr[];
extern u8 gSpecialBattlePtr[];
extern s32 func_019E1B28(s32);
extern s32 func_019E1DD0(s32);
extern s32 func_019E28E0();
extern s32 func_019E2B00(s32);
extern s32 func_019E2E28(s32);

void func_019E1E70(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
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
            if (!(BtlEnemyMoveBegin(a0))) return;
            M(s32, a0, 0x118) = BattleAlloc(0xd6c);
            v4 = M(s32, a0, 0x118);
            v10 = 0;
            while (v10 < 72) {
                ((struct { u8 pad[0x108]; struct { s32 a; u8 p[40]; } e[1]; } *)v4)->e[v10].a = 0;
                v10 = (v10 + 1);
            }
            M(s32, v4, 0xd68) = 1;
            CameraStart(5, 64, a0, 0);
            M(s32, a0, 0x54)++;
        case 1:
            func_019E1B28(a0);
            BtlUnitTurnToTarget(a0);
            if (!(M(s32, v4, 0xd68))) {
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
            if (BtlUnitMoveToward(a0, (vC + 128), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), 7e+01f, 0)) {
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
            M(s32, a0, 0x54)++;
        case 1:
            if (((M(f32, a0, 0x84) + 3e+01f) < M(f32, UnitPartPosition(M(s32, a0, 0x58), 1), 0x4))) {
                M(f32, a0, 0x84) = (M(f32, a0, 0x84) + 1.0f);
            }
            if (M(f32, a0, 0x40) < M(f32, a0, 0x44)) {
                UnitHitReaction(vC, ((M(s32, a0, 0xa8)) + 0x8000), 0.0f, 3);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) >= 48) {
                SePlayHeld(0x162, 0);
                M(s32, a0, 0x104) = func_019E28E0;
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
                BtlFadeStart(1, 0xfffff0e0, 0xfff0e0, 16);
                BtlCamShakeStart(30, 5.0f, 0.0f, 5.0f, 0.0f, 0);
                M(s32, v4, 0x100) = EnvLightAlloc(0x30000);
                EnvLightSetPosition(M(s32, v4, 0x100), M(f32, a0, 0x80), 1.2e+02f, M(f32, a0, 0x88));
                EnvLightSetColor(M(s32, v4, 0x100), 1.0f, 2.0f, 0.5f, 0.2f);
                EnvLightSetRange(M(s32, v4, 0x100), 2e+02f, 1e+03f);
                EnvShadowSetLightSlot(M(s32, v4, 0x100));
                M(s32, v4, 0x104) = 0;
            }
            break;
        case 3:
            if (M(s32, a0, 0x4c) < 13) {
                v10 = 0;
                while (v10 < 6) {
                    func_019E2B00(a0);
                    v10 = (v10 + 1);
                }
                if (M(s32, a0, 0x4c) == 4) {
                    M(s32, a0, 0xc) = 0;
                    BtlUnitHitAreaTargets(a0, 0);
                }
                M(f32, v4, 0x104) = (((f32)(M(s32, a0, 0x4c))) / 12.0f);
            } else if (M(s32, a0, 0x4c) >= 33) {
                M(f32, v4, 0x104) = (M(f32, v4, 0x104) - 0.015625f);
                if (M(s32, a0, 0x4c) >= 97) {
                    M(s32, a0, 0x104) = 0;
                    CameraStart(1, 64, 0, 0);
                    EnvLightFree(M(s32, v4, 0x100));
                    M(s32, v4, 0x100) = -1;
                    M(s32, v4, 0x104) = 0;
                    M(s32, a0, 0x50)++;
                    M(s32, a0, 0x54) = 0;
                    M(s32, a0, 0x4c) = 0;
                }
            }
            EnvLightSetIntensity(M(s32, v4, 0x100), M(f32, v4, 0x104));
            EnvShadowSetLightBlend(M(f32, v4, 0x104));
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
            BtlUnitChangeHp(a0, 0x1869f, 0);
            if (!(M(s32, a0, 0x134))) {
                M(s32, a0, 0xc) = 0;
            }
            func_019E1DD0(a0);
        }
        return;
    }
    func_019E2E28(a0);
}
