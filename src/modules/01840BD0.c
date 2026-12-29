#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlFlareStrengthPtr[];
extern s32 func_018408D0(s32);
extern s32 func_01840B48(s32);
extern s32 BtlMod184Attack1Draw();
extern s32 func_01842798(s32, s32);
extern s32 func_018430A8(s32);
extern s32 FxMod184Spawn(s32);
extern s32 func_01844658(s32);
extern s32 BtlMod184CameraShot();

void func_01840BD0(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            vC = ((*(s32 *)btlUnitsPtr) + 0x950);
            v14 = 0;
            v10 = 4;
            while (v10 < 12) {
                if (!((M(s32, vC, 0x48) < 64) || (*(s32 *)(M(s32, vC, 0x120)) != *(s32 *)v8))) {
                    v14 = (v14 + 1);
                }
                v10 = (v10 + 1);
                vC = (vC + 0x254);
            }
            if (v14 < 4) {
                v18 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)]);
                M(s32, a0, 0xc0) = 1;
                M(f32, a0, 0xc8) = (((f32)(M(s16, v18, 0x28))) * 0.0001f);
                M(Block12, a0, 140) = M(Block12, a0, 128);
                BtlUnitSetState(a0, 128);
                return;
            }
            if (!(BtlEnemyMoveBegin(a0))) return;
            M(s32, a0, 0x118) = BattleAlloc(0xefc);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0xef4) = 4;
            v14 = (v4 + 0xd74);
            v18 = 0;
            while (v18 < 4) {
                *(s32 *)v14 = 0;
                v18 = (v18 + 1);
                v14 = (v14 + 96);
            }
            M(s32, v4, 0xd68) = 0;
            v18 = 0;
            while (v18 < 72) {
                ((struct { u8 pad[0x108]; struct { s32 a; u8 p[40]; } e[1]; } *)v4)->e[v18].a = 0;
                v18 = (v18 + 1);
            }
            M(s32, v4, 0xfc) = M(s32, a0, 0x58);
            M(s32, v4, 0xef8) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            func_018408D0(a0);
            BtlUnitTurnToTarget(a0);
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 3, 1.0f);
                v18 = ((*(s32 *)btlUnitsPtr) + 0x950);
                v14 = 4;
                while (v14 < 12) {
                    if (!((M(s32, v18, 0x48) < 64) || (*(s32 *)(M(s32, v18, 0x120)) != *(s32 *)v8))) {
                        M(s32, v18, 0x8) = ((M(s32, v18, 0x8)) | 16);
                        M(f32, v18, 0xc) = 1.0f;
                    }
                    v14 = (v14 + 1);
                    v18 = (v18 + 0x254);
                }
            } else if (!(M(s32, v4, 0xef8))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            SePlayHeld(0xaac, (((s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)])) + 128));
            M(s32, a0, 0x4c) = 0;
            func_01842798(a0, 0);
            func_01842798(a0, 1);
            func_01842798(a0, 2);
            func_01842798(a0, 3);
            EnvStageSetFlags(0);
            EnvSkySetColor(0.0f, 0.0f, 0.0f);
            *(s32 *)(*(s32 *)btlFlareStrengthPtr) = 0;
            v18 = 0;
            while (v18 < 12) {
                M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v18]), 0x8) = ((M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v18]), 0x8)) & (-5));
                v18 = (v18 + 1);
            }
            M(s32, a0, 0x104) = BtlMod184Attack1Draw;
            CameraStart(0, 224, a0, BtlMod184CameraShot);
            M(s32, a0, 0x54)++;
        case 1:
            break;
        case 2:
            SePlayHeld(0xaad, 0);
            BtlFadeStart(1, 0xfffff0e0, 0xfff0e0, 16);
            M(s32, v4, 0x100) = EnvLightAlloc(0x30000);
            EnvLightSetPosition(M(s32, v4, 0x100), M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v4, 0xfc)]), 0x80), 1.2e+02f, M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v4, 0xfc)]), 0x88));
            EnvLightSetColor(M(s32, v4, 0x100), 1.0f, 2.0f, 0.5f, 0.2f);
            EnvLightSetRange(M(s32, v4, 0x100), 2e+02f, 1e+03f);
            EnvShadowSetLightSlot(M(s32, v4, 0x100));
            M(s32, v4, 0x104) = 0;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 3:
            if (M(s32, a0, 0x4c) < 13) {
                v18 = 0;
                while (v18 < 6) {
                    FxMod184Spawn(a0);
                    v18 = (v18 + 1);
                }
                M(f32, v4, 0x104) = (((f32)(M(s32, a0, 0x4c))) / 12.0f);
            } else if (M(s32, a0, 0x4c) >= 33) {
                M(f32, v4, 0x104) = (M(f32, v4, 0x104) - 0.015625f);
                if (M(s32, a0, 0x4c) >= 97) {
                    EnvLightFree(M(s32, v4, 0x100));
                    M(s32, v4, 0x100) = -1;
                    M(s32, v4, 0x104) = 0;
                    M(s32, a0, 0x54)++;
                }
            }
            EnvLightSetIntensity(M(s32, v4, 0x100), M(f32, v4, 0x104));
            EnvShadowSetLightBlend(M(f32, v4, 0x104));
            break;
        case 4:
            v18 = 0;
            while (v18 < M(s32, v4, 0xef4)) {
                if (((struct { u8 pad[0xd74]; struct { s32 a; u8 p[92]; } e[1]; } *)v4)->e[v18].a) break;
                v18 = (v18 + 1);
            }
            if (v18 >= M(s32, v4, 0xef4)) {
                CameraStart(1, 64, 0, 0);
                EnvStageSetFlags(1);
                EnvSkySetColor(1.0f, 1.0f, 1.0f);
                *(f32 *)(*(s32 *)btlFlareStrengthPtr) = 1.0f;
                v18 = 0;
                while (v18 < 12) {
                    M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v18]), 0x8) = ((M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v18]), 0x8)) | 4);
                    v18 = (v18 + 1);
                }
                M(s32, a0, 0x54)++;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        case 5:
            if (M(s32, a0, 0x4c) < 32) {
                BtlUnitsSetSpeed(0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
                BtlUnitsSetSpeed(a0, 3, 1.0f);
                v18 = ((*(s32 *)btlUnitsPtr) + 0x950);
                v14 = 4;
                while (v14 < 12) {
                    if (!((M(s32, v18, 0x48) < 64) || (*(s32 *)(M(s32, v18, 0x120)) != *(s32 *)v8))) {
                        M(f32, v18, 0xc) = 1.0f;
                    }
                    v14 = (v14 + 1);
                    v18 = (v18 + 0x254);
                }
            } else {
                BtlUnitsSetSpeed(0, 7, 1.0f);
                M(s32, a0, 0x104) = 0;
                M(s32, a0, 0x28) = M(s32, v8, 0x28);
                M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 2:
        if (M(s32, a0, 0x4c) >= 4) {
            M(Block12, a0, 140) = M(Block12, a0, 128);
            BtlEnemyStartRecovery(a0);
            func_01840B48(a0);
        }
        return;
    }
    func_018430A8(a0);
    func_01844658(a0);
}
