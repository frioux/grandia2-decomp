#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

typedef struct { s32 w[13]; } Block52;

extern u8 btlMoviePlayerPtr[];
extern u8 btlCamMotionPtr[];
extern u8 D_0107ADD0[];
extern u8 D_0107AE10[];
extern s32 func_01077B88(s32);
extern s32 func_01077E98(s32);
extern s32 BtlMod107Move94Draw();
extern s32 BtlMod107Move94MovieFrame();

void BtlMod107Move94Proc(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10[4];
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(ActionPartyMoveBegin(a0))) return;
            IpPanelSetMode(4, 18, 1);
            IpGaugeSetShown(0);
            *(s32 *)D_0107AE10 = a0;
            M(s32, a0, 0x118) = BattleAlloc(108);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x64) = 0;
            M(s32, v4, 0x68) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTarget(a0);
            func_01077B88(a0);
            if (!(!(M(f32, a0, 0x38) == M(f32, a0, 0x40)) || (M(s32, a0, 0x28) != M(s32, v8, 0x40)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 1, 1.0f);
            } else if (!(M(s32, v4, 0x68) || (M(s32, a0, 0x28) != M(s32, v8, 0x44)))) {
                BtlCamMotionStart(M(s32, v4, 0x8), M(s32, v4, 0xc), 64);
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, a0, 0x80);
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = 4e+01f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, a0, 0x88);
                M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = 2e+02f;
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
                BtlMoviePlay(D_0107ADD0, 2);
                movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), BtlMod107Move94MovieFrame, *(s32 *)(*(s32 *)btlMoviePlayerPtr));
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
            vC = ((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr));
            if (vC == 2) {
                SePlayHeld(0x396, 0);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            SePlayHeld(0xa48, 0);
            SePlayHeld(0xa49, 0);
            movSetBrightness(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 255);
            movSetDarkness(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
            movSetPosition(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0.0f, 0.0f);
            movSetSize(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 6.4e+02f, 4.8e+02f);
            movSetDepth(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, 1.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, 1.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, 1.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, 1.0f, 1.0f, 1.0f, 1.0f);
            movSetVisible(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
            M(s32, a0, 0x50)++;
            M(s32, a0, 0x54) = 0;
            break;
        }
        break;
    case 2:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, a0, 0x4c) == 170) {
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
        case 1:
            if (BtlMotionEventFind(a0, 1, 0)) {
                vC = M(s32, a0, 0x120);
                v10[0] = M(s32, vC, 0x28);
                M(Block52, v4, 24) = *(Block52 *)(ModelNodeGet(M(s32, a0, 0x20), ((u8 *)v10)));
                M(s32, v4, 0x48) = 0;
                M(s32, v4, 0x18) = ((M(s32, v4, 0x18)) & 0xfffffff8);
                M(f32, v4, 0x20) = M(f32, v4, 0x24) = M(f32, v4, 0x28) = 0.0f;
                M(s32, v4, 0x2c) = M(s32, v4, 0x30) = M(s32, v4, 0x34) = 0;
                M(f32, v4, 0x4c) = ((M(f32, a0, 0x80) + (njSin(M(s32, a0, 0xa8)) * 1e+02f)) + (njSin(((M(s32, a0, 0xa8)) - 0x4000)) * 1e+01f));
                M(f32, v4, 0x50) = 1.6e+02f;
                M(f32, v4, 0x54) = ((M(f32, a0, 0x88) + (njCos(M(s32, a0, 0xa8)) * 1e+02f)) + (njCos(((M(s32, a0, 0xa8)) - 0x4000)) * 1e+01f));
                M(s32, v4, 0x5c) = ((M(s32, a0, 0xa8)) + 0x4000);
                M(s32, v4, 0x60) = 0x900;
                M(s32, v4, 0x58) = 0x7a00;
                M(s32, a0, 0x104) = BtlMod107Move94Draw;
            }
            if (BtlMotionEventFind(a0, 3, 0)) {
                M(s32, a0, 0x3c) = 0;
            }
            break;
        case 2:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 3:
            if (M(s32, a0, 0x4c) == 1) {
                movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
            } else if (M(s32, a0, 0x4c) == 2) {
                BtlUnitsSetSpeed(0, 7, 0.0f);
            }
            break;
        case 4:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 5:
            if (M(s32, a0, 0x4c) == 1) {
                BtlCamMotionStart(M(s32, v4, 0x10), M(s32, v4, 0x14), 0);
                M(f32, *(s32 *)btlCamMotionPtr, 0x8) = 0.25f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = 1e+03f;
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = 0x8000;
                movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2);
            } else if (M(s32, a0, 0x4c) == 2) {
                IpPanelSetMode(4, 16, 1);
                IpGaugeSetShown(1);
                BtlUnitsSetSpeed(0, 7, 0.0f);
                BtlUnitsSetSpeed(a0, 2, 1.0f);
            }
            break;
        case 6:
            M(f32, a0, 0x3c) = 0.5f;
            M(s32, v4, 0x64) = 1;
            BtlUnitHitAreaTargets(a0, 0);
            M(s32, a0, 0x54)++;
            break;
        case 7:
            if (!(*(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
                BtlMovieExit();
                CameraStart(1, 64, 0, 0);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 8:
            if (M(s32, a0, 0x4c) < 32) {
                BtlUnitsSetSpeed(0, 7, (((f32)(M(s32, a0, 0x4c))) / 32.0f));
                BtlUnitsSetSpeed(a0, 2, 1.0f);
            } else {
                BtlUnitsSetSpeed(0, 7, 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
        if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
            M(s32, a0, 0x28) = M(s32, v8, 0x38);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x70);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(Block12, a0, 140) = M(Block12, a0, 128);
            BtlChrStartRecovery(a0);
            func_01077E98(a0);
        }
        break;
    }
    if (M(s32, v4, 0x64)) {
        if (BtlMotionEventFind(a0, 1, 0)) {
            M(s32, a0, 0x104) = 0;
            M(s32, v4, 0x64) = 0;
        }
    }
}
