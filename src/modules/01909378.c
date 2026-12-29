#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlMoviePlayerPtr[];
extern u8 btlFlareStrengthPtr[];
extern u8 btlCamMotionPtr[];
extern u8 D_0190EF80[];
extern u8 D_0190EFE0[];
extern s32 BtlMod190MovePay(s32);
extern s32 BtlMod190MoveRelease(s32);
extern s32 BtlMod190MoveFinish(s32);
extern s32 func_01908FB0(s32);
extern s32 func_01909298(s32);
extern s32 BtlMod190MovieCallback();
extern s32 BtlMod190Unit4Attack2Reaction();

void func_01909378(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(BtlMod190MovePay(a0))) return;
            IpPanelSetMode(4, 18, 1);
            IpGaugeSetShown(0);
            *(s32 *)D_0190EFE0 = a0;
            M(s32, a0, 0x118) = BattleAlloc(28);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x18) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTargetAt(a0, 32, 0x100);
            func_01908FB0(a0);
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 1, 1.0f);
            } else if (!(M(s32, v4, 0x18))) {
                BtlCamMotionStart(M(s32, v4, 0x8), M(s32, v4, 0xc), 64);
                M(f32, *(s32 *)btlCamMotionPtr, 0x8) = 0.25f;
                M(s32, *(s32 *)btlCamMotionPtr, 0x30) = 1;
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, a0, 0x80);
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = 1.5e+02f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, a0, 0x88);
                M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = 1.5e+02f;
                M(s32, *(s32 *)btlCamMotionPtr, 0x24) = 0x1a00;
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = ((M(s32, a0, 0xa8)) + 0x8000);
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
                BtlMoviePlay(D_0190EF80, 2);
                movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), BtlMod190MovieCallback, *(s32 *)(*(s32 *)btlMoviePlayerPtr));
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
            vC = ((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr));
            if (vC == 2) {
                M(s32, a0, 0x28) = *(s32 *)v4;
                M(s32, a0, 0x2c) = 0;
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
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
                movSetDepth(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1.4e+03f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, 1.0f, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, 1.0f, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, 1.0f, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, 1.0f, 1.0f, 1.0f, 1.0f);
                movSetVisible(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
                M(s32, a0, 0x54)++;
            }
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            break;
        case 1:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 2:
            if (M(s32, a0, 0x4c) == 2) {
                vC = UnitPartPosition(M(s32, a0, 0x58), 1);
                BtlCamMotionStart(M(s32, v4, 0x10), M(s32, v4, 0x14), 0);
                M(f32, *(s32 *)btlCamMotionPtr, 0x8) = 0.25f;
                M(s32, *(s32 *)btlCamMotionPtr, 0x30) = 1;
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = *(f32 *)vC;
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = M(f32, vC, 0x4);
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, vC, 0x8);
                if (M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]), 0x4)) {
                    M(s32, *(s32 *)btlCamMotionPtr, 0x28) = ((M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]), 0x4)]), 0xa8)) + 0x8000);
                } else {
                    M(s32, *(s32 *)btlCamMotionPtr, 0x28) = ((M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]), 0xa8)) + 0x8000);
                }
                M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = 2e+02f;
            } else if (M(s32, a0, 0x4c) == 3) {
                movSetDepth(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3.0f);
                BtlUnitsSetSpeed(0, 7, 0.0f);
                BtlUnitsSetSpeed(a0, 2, 1.0f);
                *(s32 *)(*(s32 *)btlFlareStrengthPtr) = 0;
                EnvStageSetFlags(0);
                EnvSkySetColor(0.0f, 0.0f, 0.0f);
                M(s32, a0, 0x28) = M(s32, v8, 0x28);
                M(s32, a0, 0x2c) = M(s32, v8, 0x3c);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x50);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            if (!(*(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
                BtlMovieExit();
                M(s32, a0, 0x54)++;
            }
            break;
        case 4:
            BtlUnitsSetSpeed(0, 7, 1.0f);
            *(f32 *)(*(s32 *)btlFlareStrengthPtr) = 1.0f;
            EnvStageSetFlags(1);
            EnvSkySetColor(1.0f, 1.0f, 1.0f);
            vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
            if ((((M(s32, vC, 0x64)) & 2) || M(s32, vC, 0x4))) {
                BtlCamShakeStart(30, 6e+01f, 0.0f, 3e+01f, 0.0f, 0);
                BtlHitResolve(a0, vC, M(s32, vC, 0xa8));
                M(s32, a0, 0x54)++;
            } else {
                UnitHitReaction(vC, M(s32, vC, 0xa8), 0.0f, 0);
                BtlUnitSetReactionHandler(vC, BtlMod190Unit4Attack2Reaction);
            }
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
            break;
        case 5:
            vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
            if (M(f32, vC, 0x84) == 0.0f) {
                BtlCamShakeStart(30, 6e+01f, 0.0f, 3e+01f, 0.0f, 0);
                PtclBtlDustSpawn(128, M(f32, vC, 0x80), M(f32, vC, 0x88), 0);
                BtlHitResolve(a0, vC, M(s32, vC, 0xa8));
                M(s32, vC, 0xa4) = 0;
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 6:
            if (M(s32, a0, 0x4c) >= 33) {
                CameraStart(1, 64, 0, 0);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 3:
        if (M(s32, a0, 0x4c) >= 4) {
            M(Block12, a0, 140) = M(Block12, a0, 128);
            M(s32, a0, 0xc0) = 1;
            M(f32, a0, 0xc8) = (((f32)(((struct { u8 pad[0x104]; struct { s16 a; u8 p[58]; } e[1]; } *)v8)->e[M(s32, a0, 0x74)].a)) * 0.0001f);
            BtlMod190MoveFinish(a0);
            BtlMod190MoveRelease(a0);
            func_01909298(a0);
        }
        break;
    }
}
