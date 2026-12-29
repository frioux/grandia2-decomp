#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlCameraShotPtr[];
extern u8 btlMoviePlayerPtr[];
extern u8 D_01471928[];
extern s32 func_014702F0(s32, s32);
extern s32 func_01470508(s32);
extern s32 FxMod147Draw();
extern s32 func_01471090(s32);
extern s32 FxMod147MovieFrame();
extern s32 BtlMod147CameraShot();

void FxMod147Update(s32 a0) {
    s32 v4;
    s32 v8;
    f32 vC;
    v4 = M(s32, a0, 0x18);
    v8 = M(s32, a0, 0x14);
    switch (M(s32, a0, 0x8)) {
    case 0:
        IpPanelSetMode(4, 18, 1);
        IpGaugeSetShown(0);
        M(s32, v8, 0x8) = 1;
        M(s32, v8, 0xc) = 0;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_014702F0(a0, v8);
        if (M(s32, a0, 0xc) < 33) {
            vC = (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f));
            BtlUnitsSetSpeed(v4, 7, vC);
            BtlUnitsSetSpeed(v4, 1, 1.0f);
        } else if (!(M(s32, v8, 0x8))) {
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x24) = FxMod147Draw;
            CameraStart(0, 96, v4, BtlMod147CameraShot);
            M(s32, v8, 0xc) = 1;
        }
        break;
    case 2:
        if (M(s32, a0, 0xc) == 32) {
            UnitEffectSetState(*(s32 *)v4, 5);
            BtlMovieInit();
        } else if (M(s32, a0, 0xc) == 80) {
            BtlMoviePlay(D_01471928, 2);
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
            movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), FxMod147MovieFrame, a0);
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        if ((((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr)) == 2)) {
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
        }
        break;
    case 4:
        if (M(s32, a0, 0xc) == 60) {
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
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
            M(s32, v4, 0x50)++;
            M(s32, v4, 0x54) = 0;
            M(s32, *(s32 *)btlCameraShotPtr, 0x8)++;
            SePlayHeld(0x587, 0);
            SePlayHeld(0x588, 0);
        }
        break;
    case 5:
    case 6:
        func_01471090((v8 + 32));
        if (M(s32, a0, 0xc) < 64) {
            vC = (((f32)(M(s32, a0, 0xc))) / 64.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, (vC * vC), 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, (vC * vC), 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, (vC * vC), 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, (vC * vC), 1.0f, 1.0f, 1.0f);
            BtlUnitsSetSpeed(v4, 1, (1.0f - vC));
        } else if (M(s32, a0, 0xc) == 64) {
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, 1.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, 1.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, 1.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, 1.0f, 1.0f, 1.0f, 1.0f);
            BtlUnitsSetSpeed(v4, 1, 0.0f);
            EnvSkySetColor(0.0f, 0.0f, 0.0f);
            EnvStageSetFlags(0);
        } else if (!(*(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
            BtlMovieExit();
            M(s32, v4, 0x50)++;
            M(s32, v4, 0x54) = 0;
            EnvSkySetColor(1.0f, 1.0f, 1.0f);
            BtlCamShakeStart(0, 0.0f, 0.0f, 0.0f, 0.0f, 0);
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 7:
        if (M(s32, a0, 0xc) == 48) {
            CameraStart(1, 96, 0, 0);
        }
        if (!((M(s32, a0, 0xc) < 65) || !(M(s32, a0, 0xc) < 97))) {
            BtlUnitsSetSpeed(v4, 7, (((f32)((M(s32, a0, 0xc)) - 64)) / 32.0f));
            BtlUnitsSetSpeed(v4, 2, 1.0f);
        }
        if (M(s32, a0, 0xc) == 96) {
            *(s32 *)a0 = 0;
            M(s32, a0, 0x24) = 0;
            M(s32, v4, 0x50)++;
            M(s32, v4, 0x54) = 0;
            func_01470508(v8);
            break;
        }
        break;
    }
}
