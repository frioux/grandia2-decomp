#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlMoviePlayerPtr[];
extern u8 btlCamMotionPtr[];
extern u8 D_01521130[];
extern s32 func_01520070(s32, s32);
extern s32 func_01520310(s32);
extern s32 FxMod152MovieFrame();

void FxMod152Update(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    switch (M(s32, a0, 0x8)) {
    case 0:
        M(s32, v4, 0x10) = 1;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_01520070(a0, v4);
        if (M(s32, a0, 0xc) < 33) {
            BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f)));
            BtlUnitsSetSpeed(v8, 1, 1.0f);
        } else if (!(M(s32, v4, 0x10))) {
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
            BtlCamMotionStart(*(s32 *)v4, M(s32, v4, 0x4), 96);
            M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, v8, 0x80);
            M(f32, *(s32 *)btlCamMotionPtr, 0x14) = 2e+01f;
            M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, v8, 0x88);
            M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = 1e+02f;
            M(s32, *(s32 *)btlCamMotionPtr, 0x28) = ((M(s32, v8, 0xa8)) + 0x8000);
            UnitEffectSetState(*(s32 *)v8, 5);
        }
        break;
    case 2:
        M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
        if (M(s32, a0, 0xc) == 24) {
            BtlMovieInit();
        } else if (M(s32, a0, 0xc) == 32) {
            BtlMoviePlay(D_01521130, 2);
            movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), FxMod152MovieFrame, *(s32 *)(*(s32 *)btlMoviePlayerPtr));
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
        vC = ((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr));
        if (vC == 2) {
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 4:
        M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
        break;
    case 5:
        SePlayHeld(0x5cd, 0);
        SePlayHeld(0x5ce, 0);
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
        M(s32, v4, 0x18) = 0;
        M(s32, a0, 0x8)++;
    case 6:
        switch (M(s32, v4, 0x18)) {
        case 0:
            break;
        case 1:
            M(s32, a0, 0xc) = 0;
            M(s32, v4, 0x18)++;
            break;
        case 2:
            if (M(s32, a0, 0xc) == 1) {
                BtlCamMotionStart(M(s32, v4, 0x8), M(s32, v4, 0xc), 0);
                vC = UnitPartPosition(M(s32, v8, 0x58), 1);
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = *(f32 *)vC;
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = (M(f32, vC, 0x4) - 4e+01f);
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, vC, 0x8);
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = 0x8000;
            } else if (M(s32, a0, 0xc) == 2) {
                EnvSkySetColor(0.0f, 0.0f, 0.0f);
                EnvStageSetFlags(0);
                BtlUnitsSetSpeed(0, 7, 0.0f);
                BtlUnitsSetSpeed(M(s32, a0, 0x18), 2, 1.0f);
            } else {
                vC = UnitPartPosition(M(s32, v8, 0x58), 1);
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = *(f32 *)vC;
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = (M(f32, vC, 0x4) - 4e+01f);
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, vC, 0x8);
            }
            break;
        }
        break;
    case 7:
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 8:
        v10 = (((f32)(60 - (M(s32, a0, 0xc)))) / 6e+01f);
        if (v10 <= 0.0f) {
            BtlMovieExit();
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        } else {
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, v10, 1.0f, 1.0f, 1.0f);
            BtlUnitsSetSpeed(0, 7, (1.0f - v10));
            BtlUnitsSetSpeed(v8, 2, 1.0f);
        }
        break;
    case 9:
        if (M(s32, a0, 0xc) >= 33) {
            *(s32 *)a0 = 0;
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            CameraStart(1, 64, 0, 0);
            BtlUnitsSetSpeed(0, 7, 1.0f);
            func_01520310(v4);
            BattleFree(M(s32, a0, 0x14));
            break;
        }
        break;
    }
}
