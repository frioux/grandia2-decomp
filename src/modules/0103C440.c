#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlMoviePlayerPtr[];
extern u8 btlFlareStrengthPtr[];
extern u8 btlCamMotionPtr[];
extern u8 D_01045F10[];
extern u8 D_01046044[];
extern s32 func_0103BEC0(s32);
extern s32 func_0103C300(s32);
extern s32 BtlMod103Move76Draw();
extern s32 BtlMod103Move76MovieFrame();

void BtlMod103Move76Proc(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10[256];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!ActionPartyMoveBegin(a0)) return;
            IpPanelSetMode(4, 18, 1);
            IpGaugeSetShown(0);
            *(s32 *)D_01046044 = a0;
            M(s32, a0, 0x118) = BattleAlloc(48);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x2c) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTarget(a0);
            func_0103BEC0(a0);
            if (!(!(M(f32, a0, 0x38) == M(f32, a0, 0x40)) || (M(s32, a0, 0x28) != M(s32, v8, 0x40)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 1, 1.0f);
                *(f32 *)(*(s32 *)btlFlareStrengthPtr) = (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f));
            } else if (!(M(s32, v4, 0x2c) || (M(s32, a0, 0x28) != M(s32, v8, 0x44)))) {
                BtlCamMotionStart(M(s32, v4, 0x8), M(s32, v4, 0xc), 64);
                M(f32, *(s32 *)btlCamMotionPtr, 0x8) = 0.25f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, a0, 0x80);
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, a0, 0x88);
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = ((M(s32, a0, 0xa8)) + 0x8000);
                M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = 3e+02f;
                BtlMovieInit();
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, a0, 0x4c) == 50) {
                M(s32, a0, 0x28) = *(s32 *)v4;
                M(s32, a0, 0x2c) = 0;
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
                M(s32, a0, 0x104) = BtlMod103Move76Draw;
                BtlMoviePlay(D_01045F10, 4);
                movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), BtlMod103Move76MovieFrame, *(s32 *)(*(s32 *)btlMoviePlayerPtr));
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
            vC = ((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr));
            if (vC == 2) {
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (BtlMotionEventFind(a0, 3, 0)) {
                ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
                movSetBrightness(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 255);
                movSetDarkness(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
                movSetPosition(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0.0f, 0.0f);
                movSetSize(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 6.4e+02f, 4.8e+02f);
                movSetDepth(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, 1.0f, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, 1.0f, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, 1.0f, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, 1.0f, 1.0f, 1.0f, 1.0f);
                movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 4);
                vC = 0;
                while (vC < 8) {
                    v10[vC] = 0;
                    vC = (vC + 1);
                }
                vC = 8;
                while (vC < 16) {
                    v10[vC] = (((f32)(vC - 8)) / 8.0f);
                    vC = (vC + 1);
                }
                vC = 16;
                while (vC < 0x100) {
                    v10[vC] = 1.0f;
                    vC = (vC + 1);
                }
                func_00256A78(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, ((u8 *)v10));
                movSetVisible(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
            break;
        case 1:
            break;
        case 2:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 3:
            if (M(s32, a0, 0x4c) == 1) {
                BtlCamMotionStart(M(s32, v4, 0x10), M(s32, v4, 0x14), 0);
                M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = 1.2e+03f;
            } else if (M(s32, a0, 0x4c) == 2) {
                movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2);
                BtlUnitsSetSpeed(a0, 7, 0.0f);
                BtlUnitsSetSpeed(a0, 2, 1.0f);
                vC = 0;
                while (vC < 12) {
                    (((struct { s32 h[12]; } *)v10)->h[vC]) = M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), 0x134);
                    vC = (vC + 1);
                }
                BtlUnitHitAreaTargets(a0, 0);
                M(s32, v4, 0x28) = 0;
                vC = 0;
                while (vC < 12) {
                    if ((((struct { s32 h[12]; } *)v10)->h[vC]) >= M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), 0x134)) {
                        M(s32, v4, 0x28) = ((M(s32, v4, 0x28)) + (((((struct { s32 h[12]; } *)v10)->h[vC])) - (M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), 0x134))));
                    } else {
                        M(s32, v4, 0x28) = ((M(s32, v4, 0x28)) + ((((struct { s32 h[12]; } *)v10)->h[vC])));
                    }
                    vC = (vC + 1);
                }
            }
            break;
        case 4:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x28) = M(s32, v8, 0x38);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x70);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(s32, a0, 0x104) = 0;
            M(s32, a0, 0x54)++;
        case 5:
            M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
            if (M(s32, a0, 0x4c) == 1) {
                BtlCamMotionStart(M(s32, v4, 0x18), M(s32, v4, 0x1c), 0);
                M(f32, *(s32 *)btlCamMotionPtr, 0x8) = 0.1725f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, a0, 0x80);
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = ((M(f32, UnitPartPosition(*(s32 *)a0, 1), 0x4) - 1.5e+02f) + 1e+03f);
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, a0, 0x88);
                M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = 3e+02f;
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = ((M(s32, a0, 0xa8)) + 0x8000);
            } else if (M(s32, a0, 0x4c) == 2) {
                BtlUnitsSetSpeed(a0, 7, 0.0f);
                BtlUnitsSetSpeed(a0, 1, 1.0f);
                EnvSkySetColor(0.0f, 0.0f, 0.0f);
            }
            break;
        case 6:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 7:
            if (M(s32, a0, 0x4c) < 87) {
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = ((M(f32, UnitPartPosition(*(s32 *)a0, 1), 0x4) - 1.5e+02f) + ((1.0f - (((f32)(M(s32, a0, 0x4c))) / 86.0f)) * 1e+03f));
            }
            if (!(*(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
                CameraStart(1, 64, 0, 0);
                (*(void (**)(void))BtlMovieExitSlot)();
                if (M(s32, v4, 0x28) >= 0x3e8) {
                    FxHitSpawn(2, *(s32 *)a0, UnitPartPosition(*(s32 *)a0, 1), (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff));
                } else {
                    FxHitSpawn(4, *(s32 *)a0, UnitPartPosition(*(s32 *)a0, 1), (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff));
                }
                if (M(s32, v4, 0x28) > 0) {
                    BtlUnitChangeHp(a0, (-(M(s32, v4, 0x28))), 1);
                }
                EnvSkySetColor(1.0f, 1.0f, 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, a0, 0x4c) < 32) {
                BtlUnitsSetSpeed(0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
                BtlUnitsSetSpeed(a0, 1, 1.0f);
                *(f32 *)(*(s32 *)btlFlareStrengthPtr) = (((f32)(M(s32, a0, 0x4c))) / 32.0f);
            } else {
                BtlUnitsSetSpeed(0, 7, 1.0f);
                *(f32 *)(*(s32 *)btlFlareStrengthPtr) = 1.0f;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 4:
        if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
            M(s32, a0, 0x28) = M(s32, v8, 0x38);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x70);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(Block12, a0, 140) = M(Block12, a0, 128);
            BtlChrStartRecovery(a0);
            func_0103C300(a0);
            break;
        }
        break;
    }
}
