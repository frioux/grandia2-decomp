#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlMoviePlayerPtr[];
extern u8 btlCamMotionPtr[];
extern u8 D_016A11B8[];
extern s32 func_016A00D0(s32, s32);
extern s32 func_016A0370(s32);
extern s32 BtlMod16AMovieCallback();
extern s32 BtlMod16ACameraShot();

void FxMod16AUpdate(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    switch (M(s32, a0, 0x8)) {
    case 0:
        M(s32, v4, 0x10) = 1;
        M(s32, v4, 0x14) = 0;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_016A00D0(a0, v4);
        if (M(s32, a0, 0xc) < 33) {
            BtlUnitsSetSpeed(v8, 7, (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f)));
            BtlUnitsSetSpeed(v8, 1, 1.0f);
        } else if (!(M(s32, v4, 0x10))) {
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
            CameraStart(0, 96, M(s32, a0, 0x18), BtlMod16ACameraShot);
        }
        break;
    case 2:
        if (M(s32, a0, 0xc) == 32) {
            UnitEffectSetState(*(s32 *)v8, 5);
            BtlMovieInit();
        } else if (M(s32, a0, 0xc) == 80) {
            BtlMoviePlay(D_016A11B8, 2);
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
            movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), BtlMod16AMovieCallback, a0);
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
            SePlayEx(0x677, 1, 64, 0);
            SePlayEx(0x678, 1, 192, 0);
            M(s32, v4, 0x14)++;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 5:
    case 6:
        if (M(s32, v4, 0x14) >= 3) {
            if (M(s32, a0, 0xc) == 1) {
                BtlCamMotionStart(M(s32, v4, 0x8), M(s32, v4, 0xc), 0);
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, v4, 0x18);
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = -5e+01f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, v4, 0x1c);
                M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = -1e+03f;
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = M(s32, v4, 0x20);
            } else if (M(s32, a0, 0xc) >= 2) {
                BtlUnitsSetSpeed(v8, 7, 0.0f);
                BtlUnitsSetSpeed(v8, 2, 1.0f);
                if (M(s32, a0, 0x8) == 6) {
                    M(s32, a0, 0x8)++;
                }
            }
        }
        break;
    case 7:
        if (!(*(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
            BtlMovieExit();
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 8:
        if (M(s32, a0, 0xc) == 32) {
            CameraStart(1, 96, 0, 0);
        }
        if (((M(s32, a0, 0xc) >= 65) && (M(s32, a0, 0xc) < 97))) {
            BtlUnitsSetSpeed(v8, 7, (((f32)((M(s32, a0, 0xc)) - 64)) / 32.0f));
            BtlUnitsSetSpeed(v8, 2, 1.0f);
        }
        if (M(s32, a0, 0xc) >= 97) {
            BtlUnitHitAreaTargets(v8, 0);
            *(s32 *)a0 = 0;
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            func_016A0370(v4);
            BattleFree(M(s32, a0, 0x14));
            break;
        }
        break;
    }
}
