#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlCameraShotPtr[];
extern u8 btlMoviePlayerPtr[];
extern u8 btlCamMotionPtr[];
extern u8 D_015A29B8[];
extern s32 func_015A0478(s32, s32);
extern s32 func_015A0848(s32);
extern s32 FxMod15ADraw();
extern s32 FxMod15AMovieFrame();
extern s32 BtlMod15ACameraShot();

void FxMod15AUpdate(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    v4 = M(s32, a0, 0x18);
    v8 = M(s32, a0, 0x14);
    vC = (v8 + 48);
    switch (M(s32, a0, 0x8)) {
    case 0:
        IpPanelSetMode(4, 18, 1);
        IpGaugeSetShown(0);
        M(s32, v8, 0x1c) = 1;
        M(s32, v8, 0x20) = 0;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_015A0478(a0, v8);
        if (M(s32, a0, 0xc) < 33) {
            v10 = (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f));
            BtlUnitsSetSpeed(v4, 7, v10);
            BtlUnitsSetSpeed(v4, 1, 1.0f);
        } else if (!(M(s32, v8, 0x1c))) {
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x24) = FxMod15ADraw;
            CameraStart(0, 96, v4, BtlMod15ACameraShot);
            M(s32, v8, 0x20) = 1;
        }
        break;
    case 2:
        if (M(s32, a0, 0xc) == 32) {
            UnitEffectSetState(*(s32 *)v4, 5);
            BtlMovieInit();
        } else if (M(s32, a0, 0xc) == 80) {
            BtlMoviePlay(D_015A29B8, 2);
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
            movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), FxMod15AMovieFrame, a0);
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        if ((((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr)) == 2)) {
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
            M(s32, v4, 0x50)++;
            M(s32, v4, 0x54) = 0;
        }
        break;
    case 4:
    case 5:
        if (M(s32, a0, 0xc) == 30) {
            BtlCamMotionStart(*(s32 *)v8, M(s32, v8, 0x4), 60);
            M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, v8, 0x24);
            M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, v8, 0x28);
            M(s32, *(s32 *)btlCamMotionPtr, 0x28) = M(s32, *(s32 *)btlCameraShotPtr, 0x30);
        }
        if (M(s32, a0, 0xc) >= 30) {
            M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
        }
        if (((M(s32, a0, 0xc) >= 31) && (M(s32, a0, 0xc) < 61))) {
            v10 = (((f32)((M(s32, a0, 0xc)) - 30)) / 3e+01f);
            BtlUnitsSetSpeed(v4, 2, v10);
            BtlUnitsSetSpeed(v4, 1, (1.0f - v10));
        }
        if (M(s32, a0, 0xc) == 75) {
            M(s32, vC, 0x88) = 0;
            M(s32, vC, 0x84)++;
            SePlayHeld(0x609, 0);
        }
        if (M(s32, a0, 0xc) == 150) {
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 6:
        movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
        movSetBrightness(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 255);
        movSetDarkness(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
        movSetPosition(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0.0f, 0.0f);
        movSetSize(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 6.4e+02f, 4.8e+02f);
        movSetDepth(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3.0f);
        movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, 0.0f, 1.0f, 1.0f, 1.0f);
        movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, 0.0f, 1.0f, 1.0f, 1.0f);
        movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, 0.0f, 1.0f, 1.0f, 1.0f);
        movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, 0.0f, 1.0f, 1.0f, 1.0f);
        movSetVisible(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
        ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
        break;
    case 7:
        if (((M(s32, a0, 0xc) >= 33) && (M(s32, a0, 0xc) < 61))) {
            v10 = (((f32)((M(s32, a0, 0xc)) - 32)) / 28.0f);
            BtlUnitsSetSpeed(v4, 2, (1.0f - v10));
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, v10, 1.0f, 1.0f, 1.0f);
        }
        break;
    case 8:
        if (M(s32, a0, 0xc) == 48) {
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, 0.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, 0.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, 0.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, 0.0f, 1.0f, 1.0f, 1.0f);
            movSetVisible(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
            (*(s32 (**)(s32, s32, u32, s32))BtlFadeStartSlot)(1, 0xffffff, 0xc0ffffff, 12);
        }
        if (((M(s32, a0, 0xc) >= 49) && (M(s32, a0, 0xc) < 61))) {
            v10 = (((f32)((M(s32, a0, 0xc)) - 48)) / 12.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, v10, 1.0f, 1.0f, 1.0f);
        }
        if (M(s32, a0, 0xc) == 62) {
            BtlFadeStart(1, 0xc0ffffff, 0xffffff, 12);
            UnitHitReaction((((M(s32, v4, 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), (((M(s32, v4, 0xa8)) + 0x8000) & 0xffff), 0.0f, 0);
            BtlUnitsSetSpeed(v4, 2, 0.0f);
            M(s32, v8, 0x20)++;
        }
        break;
    case 9:
        if (*(s32 *)(*(s32 *)btlMoviePlayerPtr)) {
            v10 = (1.0f - (((f32)(M(s32, a0, 0xc))) / 6e+01f));
            if (v10 < 0.0f) {
                v10 = 0.0f;
            }
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, v10, 1.0f, 1.0f, 1.0f);
        } else {
            BtlMovieExit();
            M(s32, v4, 0x50)++;
            M(s32, v4, 0x54) = 0;
            M(s32, vC, 0x88) = 0;
            M(s32, vC, 0x84)++;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 10:
        if (M(s32, a0, 0xc) == 64) {
            CameraStart(1, 128, 0, 0);
        }
        if (((M(s32, a0, 0xc) >= 97) && (M(s32, a0, 0xc) < 129))) {
            BtlUnitsSetSpeed(v4, 7, (((f32)((M(s32, a0, 0xc)) - 96)) / 32.0f));
            BtlUnitsSetSpeed(v4, 2, 1.0f);
        }
        if (M(s32, a0, 0xc) >= 128) {
            *(s32 *)a0 = 0;
            M(s32, a0, 0x24) = 0;
            M(s32, v4, 0x50)++;
            M(s32, v4, 0x54) = 0;
            func_015A0848(v8);
            return;
        }
        break;
    }
    M(s32, vC, 0x88)++;
    M(s32, vC, 0x8c) = ((M(s32, vC, 0x8c)) + (M(s32, vC, 0x90)));
    switch (M(s32, vC, 0x84)) {
    case 1:
        if (M(s32, vC, 0x88) < 33) {
            M(f32, vC, 0x94) = (1.0f - ((njCos(((M(s32, vC, 0x88)) * 0x400)) * 0.5f) + 0.5f));
            if (M(s32, vC, 0x88) == 32) {
                M(s32, vC, 0x84)++;
            }
        }
        break;
    case 2:
        M(f32, vC, 0x94) = 1.0f;
        break;
    case 3:
        if (M(s32, vC, 0x88) < 60) {
            M(f32, vC, 0x94) = ((njCos((((M(s32, vC, 0x88)) * 0x8000) / 60)) * 0.5f) + 0.5f);
        } else {
            M(s32, vC, 0x94) = 0;
            M(s32, vC, 0x84)++;
        }
        break;
    default:
        M(s32, vC, 0x94) = 0;
        break;
    }
}
