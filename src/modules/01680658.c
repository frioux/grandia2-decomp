#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlMoviePlayerPtr[];
extern u8 btlUnitMaskPtr[];
extern u8 btlFlareStrengthPtr[];
extern u8 btlCamMotionPtr[];
extern u8 D_01681608[];
extern s32 func_01680270(s32, s32);
extern s32 func_01680598(s32);
extern s32 FxMod168Draw();
extern s32 BtlMod168MovieCallback();

void FxMod168Update(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    f32 v14;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    switch (M(s32, a0, 0x8)) {
    case 0:
        IpPanelSetMode(4, 18, 1);
        IpGaugeSetShown(0);
        M(s32, v4, 0x18) = 1;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
        M(s32, a0, 0x24) = FxMod168Draw;
    case 1:
        func_01680270(a0, v4);
        if (M(s32, a0, 0xc) < 33) {
            BtlUnitsSetSpeed(v8, 7, (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f)));
            BtlUnitsSetSpeed(v8, 1, 1.0f);
        } else if (!(M(s32, v4, 0x18))) {
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
            BtlCamMotionStart(*(s32 *)v4, M(s32, v4, 0x4), 96);
            M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, v8, 0x80);
            M(f32, *(s32 *)btlCamMotionPtr, 0x14) = 4e+01f;
            M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, v8, 0x88);
            M(s32, *(s32 *)btlCamMotionPtr, 0x28) = (((M(s32, v8, 0xa8)) + 0x8000) & 0xffff);
            if (*(s32 *)v8 >= 4) {
                vC = *(s32 *)(M(s32, v8, 0x120));
            } else {
                vC = 0;
            }
            switch (vC) {
            case 184:
                v10 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, v8, 0x4)]);
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = (M(f32, v10, 0x80) + (njSin(M(s32, v10, 0xa8)) * 2e+02f));
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = 1e+02f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = (M(f32, v10, 0x88) + (njCos(M(s32, v10, 0xa8)) * 2e+02f));
                break;
            }
        }
        break;
    case 2:
        M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
        if (M(s32, a0, 0xc) == 32) {
            UnitEffectSetState(*(s32 *)v8, 5);
            BtlMovieInit();
        } else if (M(s32, a0, 0xc) == 80) {
            BtlMoviePlay(D_01681608, 2);
            movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), BtlMod168MovieCallback, a0);
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
        if ((((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr)) == 2)) {
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
        }
        break;
    case 4:
        M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
        if (M(s32, a0, 0xc) == 16) {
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
            SePlayHeld(0x668, 0);
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 5:
    case 6:
        if (M(s32, v4, 0x2c) < 26) {
            M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
        }
        if (((M(s32, a0, 0xc) >= 197) && (M(s32, a0, 0xc) < 0x101))) {
            v14 = (((f32)((M(s32, a0, 0xc)) - 196)) / 6e+01f);
            M(f32, *(s32 *)btlCamMotionPtr, 0x14) = ((v14 * 1.5e+03f) + 4e+01f);
            *(f32 *)(*(s32 *)btlFlareStrengthPtr) = (1.0f - v14);
        }
        if (M(s32, a0, 0xc) == 0x224) {
            IpPanelSetMode(4, 16, 1);
            IpGaugeSetShown(1);
        }
        if (M(s32, a0, 0xc) == 0x298) {
            BtlCamShakeStart(136, 0.0f, 0.0f, 16.0f, 1.2f, 1);
            BtlCamShakeSetMoviePos(-21.333344f, -16.0f);
            v10 = *(s32 *)(*(s32 *)btlUnitMaskPtr);
            vC = *(s32 *)btlUnitsPtr;
            while (v10) {
                if (v10 & 1) {
                    UnitHitReaction(vC, M(s32, vC, 0xa8), 0.0f, 1);
                }
                vC = (vC + 0x254);
                v10 = ((u32)v10 >> 1);
            }
        }
        if (M(s32, a0, 0xc) == 0x320) {
            BtlCamShakeStart(96, 0.0f, 0.0f, 1.2f, 0.0f, 1);
            BtlCamShakeSetMoviePos(-21.333344f, -16.0f);
        }
        if (!(*(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
            BtlMovieExit();
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            BtlUnitHitAreaTargets(v8, 0);
            CameraStart(1, 96, 0, 0);
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 7:
        if (((M(s32, a0, 0xc) >= 65) && (M(s32, a0, 0xc) < 97))) {
            BtlUnitsSetSpeed(v8, 7, (((f32)((M(s32, a0, 0xc)) - 64)) / 32.0f));
            BtlUnitsSetSpeed(v8, 2, 1.0f);
        }
        if (M(s32, a0, 0xc) >= 97) {
            M(s32, a0, 0x24) = 0;
            *(s32 *)a0 = 0;
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            func_01680598(v4);
            BattleFree(M(s32, a0, 0x14));
            break;
        }
        break;
    }
}
