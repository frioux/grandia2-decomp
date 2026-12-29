#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlMoviePlayerPtr[];
extern u8 btlFlareStrengthPtr[];
extern u8 btlCamMotionPtr[];
extern u8 D_015E17E0[];
extern s32 func_015E0070(s32, s32);
extern s32 func_015E0398(s32);
extern s32 FxMod15EMovieFrame();
extern s32 BtlMod15ECameraShot();

void FxMod15EUpdate(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    switch (M(s32, a0, 0x8)) {
    case 0:
        IpPanelSetMode(4, 18, 1);
        IpGaugeSetShown(0);
        M(s32, v4, 0x18) = 1;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_015E0070(a0, v4);
        if (M(s32, a0, 0xc) < 33) {
            BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f)));
            BtlUnitsSetSpeed(v8, 1, 1.0f);
        } else if (!(M(s32, v4, 0x18))) {
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
            BtlCamMotionStart(*(s32 *)v4, M(s32, v4, 0x4), 64);
            M(s32, *(s32 *)btlCamMotionPtr, 0x28) = 0x8000;
            M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = 2e+02f;
            M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, v8, 0x80);
            M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, v8, 0x88);
            M(f32, *(s32 *)btlCamMotionPtr, 0x14) = (M(f32, UnitPartPosition(*(s32 *)v8, 1), 0x4) - 1.2e+02f);
            if (M(f32, *(s32 *)btlCamMotionPtr, 0x14) < 0.0f) {
                M(s32, *(s32 *)btlCamMotionPtr, 0x14) = 0;
            }
            UnitEffectSetState(*(s32 *)v8, 5);
        }
        break;
    case 2:
        M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
        if (M(s32, a0, 0xc) == 64) {
            BtlMovieInit();
        } else if (M(s32, a0, 0xc) == 72) {
            BtlMoviePlay(D_015E17E0, 1);
            movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), FxMod15EMovieFrame, *(s32 *)(*(s32 *)btlMoviePlayerPtr));
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
        vC = ((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr));
        if (vC == 2) {
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 4:
        M(f32, *(s32 *)btlCamMotionPtr, 0x14) = (M(f32, *(s32 *)btlCamMotionPtr, 0x14) + (njSin(((M(s32, a0, 0xc)) * 0x111)) * 4.0f));
        if (M(s32, a0, 0xc) == 60) {
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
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
            SePlayHeld(0x1a0, 0);
            M(s32, a0, 0x8)++;
            M(s32, v4, 0x1c) = 0;
        }
        break;
    case 5:
        switch (M(s32, v4, 0x1c)) {
        case 0:
            M(f32, *(s32 *)btlCamMotionPtr, 0x14) = (M(f32, *(s32 *)btlCamMotionPtr, 0x14) + 4.0f);
            break;
        case 1:
            M(s32, a0, 0xc) = 0;
            M(s32, v4, 0x1c)++;
        case 2:
            if (M(s32, a0, 0xc) == 1) {
                BtlCamMotionStart(M(s32, v4, 0x8), M(s32, v4, 0xc), 0);
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = 0x8000;
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, (((M(s32, v8, 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x80);
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, (((M(s32, v8, 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x88);
            } else if (M(s32, a0, 0xc) == 2) {
                movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2);
                EnvSkySetColor(0.0f, 0.0f, 0.0f);
                *(s32 *)(*(s32 *)btlFlareStrengthPtr) = 0;
                BtlUnitsSetSpeed(0, 7, 0.0f);
                BtlUnitsSetSpeed(v8, 2, 1.0f);
            }
            break;
        case 3:
            M(s32, a0, 0xc) = 0;
            M(s32, v4, 0x1c)++;
        case 4:
            if (M(s32, a0, 0xc) == 1) {
                ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
                movSetVisible(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
                CameraStart(0, 0, M(s32, a0, 0x18), BtlMod15ECameraShot);
            } else if (M(s32, a0, 0xc) == 2) {
                *(f32 *)(*(s32 *)btlFlareStrengthPtr) = 1.0f;
                EnvSkySetColor(1.0f, 1.0f, 1.0f);
                BtlUnitsSetSpeed(0, 7, 0.0f);
                BtlUnitsSetSpeed(v8, 1, 1.0f);
                M(s32, M(s32, a0, 0x18), 0x50)++;
                M(s32, M(s32, a0, 0x18), 0x54) = 0;
                M(s32, v4, 0x1c)++;
            }
            break;
        case 5:
            break;
        }
        break;
    case 6:
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 7:
        if (M(s32, a0, 0xc) == 30) {
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
            movSetVisible(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
            movSetPosition(*(s32 *)(*(s32 *)btlMoviePlayerPtr), -26.666687f, -2e+01f);
            movSetSize(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 693.3334f, 5.2e+02f);
        } else if (M(s32, a0, 0xc) == 31) {
            BtlCamMotionStart(M(s32, v4, 0x10), M(s32, v4, 0x14), 0);
            M(s32, *(s32 *)btlCamMotionPtr, 0x28) = 0x8000;
            M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, (((M(s32, v8, 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x80);
            M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, (((M(s32, v8, 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x88);
        } else if (M(s32, a0, 0xc) == 32) {
            IpPanelSetMode(4, 16, 1);
            IpGaugeSetShown(1);
            BtlUnitsSetSpeed(0, 7, 0.0f);
            BtlUnitsSetSpeed(v8, 2, 1.0f);
            M(s32, a0, 0x8)++;
        }
        break;
    case 8:
        if (!(*(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
            BtlMovieExit();
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 9:
        if (M(s32, a0, 0xc) < 32) {
            BtlUnitsSetSpeed(0, 7, (((f32)(M(s32, a0, 0xc))) / 32.0f));
            BtlUnitsSetSpeed(v8, 2, 1.0f);
        } else {
            BtlUnitsSetSpeed(0, 7, 1.0f);
            *(s32 *)a0 = 0;
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            CameraStart(1, 64, 0, 0);
            BtlUnitsSetSpeed(0, 7, 1.0f);
            func_015E0398(a0);
            break;
        }
        break;
    }
}
