#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlMoviePlayerPtr[];
extern u8 btlCamMotionPtr[];
extern u8 D_01631798[];
extern s32 func_016302F8(s32, s32);
extern s32 func_01630598(s32);
extern s32 func_01631370(s32, s32);
extern s32 FxMod163Draw();
extern s32 FxMod163MovieFrame();

void FxMod163Update(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    f32 v14;
    v4 = M(s32, a0, 0x18);
    v8 = M(s32, a0, 0x14);
    switch (M(s32, a0, 0x8)) {
    case 0:
        M(s32, v8, 0x10) = 1;
        M(s32, v8, 0x14) = 0;
        M(s32, v8, 0x34) = -1;
        M(s32, v8, 0x38) = -1;
        M(s32, v8, 0x3c) = -1;
        M(s32, v8, 0x40) = -1;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_016302F8(a0, v8);
        if (M(s32, a0, 0xc) < 33) {
            BtlUnitsSetSpeed(v4, 7, (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f)));
            BtlUnitsSetSpeed(v4, 1, 1.0f);
        } else if (!(M(s32, v8, 0x10))) {
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x24) = FxMod163Draw;
            BtlCamMotionStart(*(s32 *)v8, M(s32, v8, 0x4), 96);
            M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, v4, 0x80);
            M(f32, *(s32 *)btlCamMotionPtr, 0x14) = 5e+01f;
            M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, v4, 0x88);
            M(s32, *(s32 *)btlCamMotionPtr, 0x28) = (((M(s32, v4, 0xa8)) + 0x8000) & 0xffff);
            if (*(s32 *)v4 >= 4) {
                vC = *(s32 *)(M(s32, v4, 0x120));
            } else {
                vC = 0;
            }
            switch (vC) {
            case 183:
                v10 = ((*(s32 *)btlUnitsPtr) + ((M(s32, v4, 0x4)) * 0x254));
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = (M(f32, v10, 0x80) + (njSin(M(s32, v10, 0xa8)) * 4e+02f));
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = 1e+02f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = (M(f32, v10, 0x88) + (njCos(M(s32, v10, 0xa8)) * 4e+02f));
                break;
            }
            M(s32, v8, 0x14) = 1;
        }
        break;
    case 2:
        if (M(s32, a0, 0xc) == 32) {
            UnitEffectSetState(*(s32 *)v4, 5);
            BtlMovieInit();
        } else if (M(s32, a0, 0xc) == 80) {
            BtlMoviePlay(D_01631798, 2);
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
            movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), FxMod163MovieFrame, a0);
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
            movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2);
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
            M(s32, v8, 0x34) = SePlayEx(0x64a, 1, 44, 0);
            M(s32, v8, 0x38) = SePlayEx(0x64b, 1, 212, 0);
            M(s32, v8, 0x3c) = SePlayEx(0x64c, 1, 51, 0);
            M(s32, v8, 0x40) = SePlayEx(0x64d, 1, 205, 0);
        }
        break;
    case 5:
    case 6:
        if (M(s32, a0, 0xc) < 21) {
            v14 = ((njCos((((M(s32, a0, 0xc)) * 0x8000) / 20)) * -0.5f) + 0.5f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, v14, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, v14, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, v14, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, v14, 1.0f, 1.0f, 1.0f);
        }
        if (M(s32, a0, 0xc) == 0x118) {
            M(s32, v4, 0x50)++;
            M(s32, v4, 0x54) = 0;
        }
        if (M(s32, a0, 0xc) == 0x188) {
            movSetPosition(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0.0f, 0.0f);
            BtlCamMotionStart(M(s32, v8, 0x8), M(s32, v8, 0xc), 0);
            M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, v8, 0x1c);
            M(f32, *(s32 *)btlCamMotionPtr, 0x14) = 65.0f;
            M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, v8, 0x20);
            M(s32, *(s32 *)btlCamMotionPtr, 0x28) = M(s32, v8, 0x24);
            BtlUnitsSetSpeed(v4, 2, 1.0f);
            BtlUnitsSetSpeed(v4, 1, 0.0f);
            M(s32, v8, 0x14)++;
        }
        if (((M(s32, a0, 0xc) >= 0x191) && (M(s32, a0, 0xc) < 0x1e1))) {
            M(f32, v8, 0x28) = (((f32)((M(s32, a0, 0xc)) - 0x190)) / 8e+01f);
        } else if (((M(s32, a0, 0xc) >= 0x281) && (M(s32, a0, 0xc) < 0x2d1))) {
            M(f32, v8, 0x28) = (1.0f - (((f32)((M(s32, a0, 0xc)) - 0x280)) / 8e+01f));
        }
        if (((M(s32, a0, 0xc) >= 0x1e1) && (M(s32, a0, 0xc) < 0x21d))) {
            M(f32, v8, 0x30) = (((f32)((M(s32, a0, 0xc)) - 0x1e0)) / 6e+01f);
        } else if (((M(s32, a0, 0xc) >= 0x289) && (M(s32, a0, 0xc) < 0x2e5))) {
            M(f32, v8, 0x30) = (1.0f - (((f32)((M(s32, a0, 0xc)) - 0x288)) / 92.0f));
        }
        func_01631370(a0, v8);
        if (!(*(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
            BtlMovieExit();
            M(s32, v4, 0x50)++;
            M(s32, v4, 0x54) = 0;
            CameraStart(1, 128, 0, 0);
            BtlUnitHitAreaTargets(v4, 0);
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 7:
        if (((M(s32, a0, 0xc) >= 33) && (M(s32, a0, 0xc) < 65))) {
            BtlUnitsSetSpeed(v4, 7, (((f32)((M(s32, a0, 0xc)) - 32)) / 32.0f));
            BtlUnitsSetSpeed(v4, 2, 1.0f);
        }
        if (M(s32, a0, 0xc) >= 64) {
            *(s32 *)a0 = 0;
            M(s32, a0, 0x24) = 0;
            M(s32, v4, 0x50)++;
            M(s32, v4, 0x54) = 0;
            func_01630598(v8);
            break;
        }
        break;
    }
}
