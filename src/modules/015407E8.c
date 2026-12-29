#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlCameraShotPtr[];
extern u8 btlMoviePlayerPtr[];
extern u8 btlCamMotionPtr[];
extern u8 D_01541D08[];
extern s32 func_01540058(s32, s32);
extern s32 func_01540270(s32);
extern s32 func_015402E0(s32);
extern s32 FxMod154Draw();
extern s32 FxMod154MovieFrame();
extern s32 BtlMod154CameraShot();

void FxMod154Update(s32 a0) {
    s32 v4;
    s32 v8;
    f32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    v4 = M(s32, a0, 0x18);
    v8 = M(s32, a0, 0x14);
    switch (M(s32, a0, 0x8)) {
    case 0:
        func_015402E0(a0);
        M(s32, v8, 0x8) = 1;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_01540058(a0, v8);
        if (M(s32, a0, 0xc) < 33) {
            BtlUnitsSetSpeed(v4, 7, (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f)));
            BtlUnitsSetSpeed(v4, 1, 1.0f);
        } else if (!(M(s32, v8, 0x8))) {
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x24) = FxMod154Draw;
            if (M(s32, v8, 0x8c) == 184) {
                M(s32, *(s32 *)btlCameraShotPtr, 0x10) = a0;
                CameraStart(0, 96, v4, BtlMod154CameraShot);
            } else {
                CameraStart(2, 96, v4, 0);
            }
            M(s32, v8, 0xc) = 1;
        }
        break;
    case 2:
        if (M(s32, a0, 0xc) == 24) {
            UnitEffectSetState(*(s32 *)v4, 5);
            BtlMovieInit();
        } else if (M(s32, a0, 0xc) == 48) {
            BtlMoviePlay(D_01541D08, 2);
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
            movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), FxMod154MovieFrame, a0);
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        if (((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr)) == 2) {
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
            M(s32, v4, 0x50)++;
            M(s32, v4, 0x54) = 0;
            M(s32, *(s32 *)btlCameraShotPtr, 0x10) = a0;
            CameraStart(0, 0, v4, BtlMod154CameraShot);
        }
        break;
    case 4:
        break;
    case 5:
        SePlayHeld(0x5dc, 0);
        SePlayHeld(0x5dd, 0);
        M(s32, a0, 0x8)++;
        M(s32, a0, 0xc) = 0;
    case 6:
        if (M(s32, a0, 0xc) == 60) {
            M(s32, *(s32 *)btlCameraShotPtr, 0x8)++;
            M(s32, v8, 0x90) = SePlayHeld(0x5de, 0);
        }
        if (M(s32, a0, 0xc) == 180) {
            movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2);
            movSetBrightness(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 255);
            movSetDarkness(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
            movSetPosition(*(s32 *)(*(s32 *)btlMoviePlayerPtr), -16.0f, -12.0f);
            movSetSize(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 672.0f, 504.0f);
            movSetDepth(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, 1.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, 1.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, 1.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, 1.0f, 1.0f, 1.0f, 1.0f);
            movSetVisible(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
            M(s32, v8, 0xc)++;
            BtlCamMotionStart(*(s32 *)v8, M(s32, v8, 0x4), 0);
            M(s32, *(s32 *)btlCamMotionPtr, 0x30) = 1;
            M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, v8, 0x14);
            M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, v8, 0x18);
            M(s32, *(s32 *)btlCamMotionPtr, 0x28) = M(s32, v8, 0x1c);
            BtlCamShakeStart(104, 2.0f, 6.0f, 0.0f, 0.0f, 1);
            BtlCamShakeSetMoviePos(-16.0f, -12.0f);
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 7:
        M(s32, a0, 0x8)++;
        BtlUnitsSetSpeed(v4, 7, 0.0f);
        BtlUnitsSetSpeed(v4, 2, 1.0f);
        break;
    case 8:
        if (*(s32 *)(*(s32 *)btlMoviePlayerPtr)) {
            switch (M(s32, a0, 0xc)) {
            case 104:
                BtlCamShakeStart(32, 64.0f, 3.0f, 64.0f, 3.0f, 1);
                BtlCamShakeSetMoviePos(-16.0f, -12.0f);
                break;
            case 240:
                BtlCamShakeStart(160, 3.0f, 0.0f, 3.0f, 6.0f, 1);
                BtlCamShakeSetMoviePos(-16.0f, -12.0f);
                break;
            case 0x2a8:
                BtlCamShakeStart(32, 0.0f, 0.0f, 6.0f, 0.0f, 1);
                BtlCamShakeSetMoviePos(-16.0f, -12.0f);
                break;
            }
            if (!((M(s32, a0, 0xc) < 241) || !(M(s32, a0, 0xc) < 0x26d))) {
                M(s32, v8, 0x88)--;
                if (!(!((((f32)syRand()) / 32768.0f) < 0.011111111f) || (M(s32, v8, 0x88) >= 0))) {
                    BtlCamShakeStart(48, 6.0f, 0.0f, 6.0f, 6.0f, 1);
                    BtlCamShakeSetMoviePos(-16.0f, -12.0f);
                    M(s32, v8, 0x88) = 48;
                }
            } else if (!((M(s32, a0, 0xc) < 0x2a9) || !(M(s32, a0, 0xc) < 0x2cd))) {
                vC = (1.0f - (((f32)((M(s32, a0, 0xc)) - 0x2a8)) / 36.0f));
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, vC, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, vC, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, vC, 1.0f, 1.0f, 1.0f);
                movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, vC, 1.0f, 1.0f, 1.0f);
                switch (M(s32, a0, 0xc)) {
                case 0x2ac:
                    if (M(s32, v8, 0xe8) != -1) {
                        sdStop(M(s32, v8, 0xe8));
                    }
                    break;
                case 0x2b0:
                    if (M(s32, v8, 0xd4) != -1) {
                        sdStop(M(s32, v8, 0xd4));
                    }
                    break;
                case 0x2b4:
                    if (M(s32, v8, 0xc0) != -1) {
                        sdStop(M(s32, v8, 0xc0));
                    }
                    break;
                case 0x2b8:
                    if (M(s32, v8, 0xac) != -1) {
                        sdStop(M(s32, v8, 0xac));
                    }
                    break;
                case 0x2bc:
                    if (M(s32, v8, 0x90) != -1) {
                        sdStop(M(s32, v8, 0x90));
                    }
                    break;
                }
            }
            v10 = *(s32 *)btlUnitsPtr;
            v14 = (v8 + 40);
            v18 = 1;
            while (!((u32)v18 > M(s32, v8, 0x20))) {
                if (!(!((M(s32, v8, 0x20)) & v18) || (*(s32 *)v14 != M(s32, a0, 0xc)))) {
                    BtlHitResolve(M(s32, a0, 0x18), v10, ((s32)((((f32)syRand()) / 32768.0f) * 65536.0f)));
                    M(s32, v8, 0x20) = ((M(s32, v8, 0x20)) ^ v18);
                }
                v18 = (v18 << 1);
                v10 = (v10 + 0x254);
                v14 = (v14 + 8);
            }
        } else {
            BtlMovieExit();
            M(s32, v4, 0x50)++;
            M(s32, v4, 0x54) = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 9:
        if (!((M(s32, a0, 0xc) < 33) || !(M(s32, a0, 0xc) < 65))) {
            BtlUnitsSetSpeed(v4, 7, (((f32)((M(s32, a0, 0xc)) - 32)) / 32.0f));
            BtlUnitsSetSpeed(v4, 2, 1.0f);
        }
        if (M(s32, a0, 0xc) >= 64) {
            *(s32 *)a0 = 0;
            M(s32, a0, 0x24) = 0;
            CameraStart(1, 0, 0, 0);
            M(s32, v4, 0x50)++;
            M(s32, v4, 0x54) = 0;
            func_01540270(v8);
            break;
        }
        break;
    }
}
