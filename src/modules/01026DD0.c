#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlMoviePlayerPtr[];
extern u8 btlCamMotionPtr[];
extern u8 D_010298B0[];
extern u8 D_01029904[];
extern s32 func_010269E0(s32);
extern s32 func_01026CF0(s32);
extern s32 BtlMod102Move70MovieFrame();

void BtlMod102Move70Proc(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(ActionPartyMoveBegin(a0))) return;
            IpPanelSetMode(4, 18, 1);
            IpGaugeSetShown(0);
            *(s32 *)D_01029904 = a0;
            M(s32, a0, 0x118) = BattleAlloc(28);
            v4 = M(s32, a0, 0x118);
            CameraStart(4, 64, a0, 0);
            M(s32, v4, 0x18) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTarget(a0);
            func_010269E0(a0);
            if (!(!(M(f32, a0, 0x38) == M(f32, a0, 0x40)) || (M(s32, a0, 0x28) != M(s32, v8, 0x40)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(a0, 6, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
            } else if (!(M(s32, v4, 0x18) || (M(s32, a0, 0x28) != M(s32, v8, 0x44)))) {
                BtlMovieInit();
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            BtlMoviePlay(D_010298B0, 2);
            movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), BtlMod102Move70MovieFrame, *(s32 *)(*(s32 *)btlMoviePlayerPtr));
            M(s32, a0, 0x54)++;
            break;
        case 1:
            vC = ((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr));
            if (vC == 2) {
                M(s32, a0, 0x28) = M(s32, v8, 0x48);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x80);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) >= 16) {
                if (M(s32, a0, 0x4c) == 16) {
                    BtlCamMotionStart(M(s32, v4, 0x8), M(s32, v4, 0xc), 0);
                    M(f32, *(s32 *)btlCamMotionPtr, 0x8) = 0.25f;
                } else {
                    ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
                    movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2);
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
                    BtlUnitsSetSpeed(0, 7, 0.0f);
                    BtlUnitsSetSpeed(a0, 2, 1.0f);
                    M(s32, a0, 0x50)++;
                    M(s32, a0, 0x54) = 0;
                }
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
            if (M(s32, a0, 0x4c) == 1) {
                movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
                BtlUnitsSetSpeed(a0, 7, 0.0f);
            }
            break;
        case 3:
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
            M(s32, a0, 0x28) = *(s32 *)v4;
            M(s32, a0, 0x2c) = 0;
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44) = BtlMotionKeyTime(a0, 3, 0);
            M(s32, a0, 0x34) = 0;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 4:
            if (M(s32, a0, 0x4c) == 63) {
                ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
                movSetVisible(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
                movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2);
            } else if (M(s32, a0, 0x4c) == 64) {
                BtlCamMotionStart(M(s32, v4, 0x10), M(s32, v4, 0x14), 0);
                M(f32, *(s32 *)btlCamMotionPtr, 0x8) = 0.25f;
                BtlUnitsSetSpeed(a0, 7, 0.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(*(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
                BtlMovieExit();
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
            if (M(s32, a0, 0x4c) == 1) {
                BtlFadeStart(1, 0xffc0c0c0, 0xc0c0c0, 64);
                BtlUnitsSetSpeed(0, 7, 1.0f);
                BtlUnitHitAreaTargets(a0, 0);
                BtlCamShakeStart(40, 1.2e+02f, 0.0f, 6e+01f, 0.0f, 0);
            } else if (M(s32, a0, 0x4c) >= 32) {
                CameraStart(1, 64, 0, 0);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 4:
        M(s32, a0, 0x28) = M(s32, v8, 0x38);
        M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x70);
        M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
        M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
        M(Block12, a0, 140) = M(Block12, a0, 128);
        BtlChrStartRecovery(a0);
        func_01026CF0(a0);
        break;
    }
}
