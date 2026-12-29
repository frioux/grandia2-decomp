#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlMoviePlayerPtr[];
extern u8 btlCamMotionPtr[];
extern u8 D_015934C8[];
extern s32 func_015900A8(s32, s32);
extern s32 func_015902C0(s32);
extern s32 FxMod159MovieFrame();
extern s32 BtlMod159CameraShot2();
extern s32 BtlMod159CameraShot();
extern s32 func_01591400(s32, s32, s32);
extern s32 func_01591690(f32, f32);

void FxMod159Update(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    switch (M(s32, a0, 0x8)) {
    case 0:
        IpPanelSetMode(4, 18, 1);
        IpGaugeSetShown(0);
        M(s32, v4, 0x8) = 1;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
        CameraStart(2, 128, M(s32, a0, 0x18), 0);
    case 1:
        func_015900A8(a0, v4);
        if (!(M(s32, v4, 0x8) || (M(s32, a0, 0xc) < 97))) {
            CameraStart(0, 0, M(s32, a0, 0x18), BtlMod159CameraShot2);
            BtlUnitsSetSpeed(v8, 7, 0.0f);
            BtlUnitsSetSpeed(v8, 1, 1.0f);
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
            M(s32, v4, 0xc) = 1;
            BtlMovieInit();
        }
        break;
    case 2:
        if (M(s32, a0, 0xc) >= 9) {
            BtlMoviePlay(D_015934C8, 2);
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
            movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), FxMod159MovieFrame, a0);
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
        }
        break;
    case 3:
        if ((((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr)) == 2)) {
            M(s32, M(s32, a0, 0x18), 0x50)++;
            M(s32, M(s32, a0, 0x18), 0x54) = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 4:
        break;
    case 5:
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
        break;
    case 6:
        if (M(s32, a0, 0xc) >= 31) {
            M(s32, v4, 0xc) = 1;
            func_01591400((v4 + 20), 0, (v4 + 28));
            M(f32, v4, 0x18) = 1e+02f;
            BtlCamMotionStart(*(s32 *)v4, M(s32, v4, 0x4), 0);
            M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, v4, 0x14);
            M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, v4, 0x1c);
            M(s32, *(s32 *)btlCamMotionPtr, 0x28) = func_01591690(M(f32, v4, 0x14), M(f32, v4, 0x1c));
            BtlUnitsSetSpeed(v8, 7, 0.0f);
            BtlUnitsSetSpeed(v8, 2, 1.0f);
            UnitEffectSetState(*(s32 *)v8, 5);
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
            SePlayEx(0x5ff, 1, 0, 0);
            M(s32, v4, 0xc) = 2;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 7:
        break;
    case 8:
        if (M(s32, a0, 0xc) == 2) {
            BtlUnitsSetSpeed(v8, 7, 0.0f);
            CameraStart(1, 0, 0, 0);
            M(s32, a0, 0x8)++;
        }
        break;
    case 9:
        if (!(*(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
            IpPanelSetMode(4, 16, 1);
            IpGaugeSetShown(1);
            M(s32, v4, 0xc) = -1;
            BtlMovieExit();
            BtlUnitsSetSpeed(v8, 2, 1.0f);
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            BtlUnitHitAreaTargets(v8, 0);
            BtlFadeStart(1, 0xffffffff, 0xffffff, 96);
            CameraStart(0, 0, v8, BtlMod159CameraShot);
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 10:
        if (!((M(s32, a0, 0xc) < 97) || !(M(s32, a0, 0xc) < 129))) {
            BtlUnitsSetSpeed(v8, 7, (((f32)((M(s32, a0, 0xc)) - 96)) / 32.0f));
            BtlUnitsSetSpeed(v8, 2, 1.0f);
        }
        if (M(s32, a0, 0xc) >= 129) {
            *(s32 *)a0 = 0;
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            CameraStart(1, 0, 0, 0);
            func_015902C0(v4);
            BattleFree(M(s32, a0, 0x14));
            break;
        }
        break;
    }
}
