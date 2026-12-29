#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlMoviePlayerPtr[];
extern u8 btlCamMotionPtr[];
extern u8 D_014D1508[];
extern s32 func_014D00D0(s32, s32);
extern s32 func_014D0370(s32);
extern s32 func_014D0EE0(s32);
extern s32 FxMod14DMovieFrame();
extern s32 func_014D1258(s32, s32, s32, s32);

void FxMod14DUpdate(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    f32 v14;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    switch (M(s32, a0, 0x8)) {
    case 0:
        M(s32, v4, 0x10) = 1;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_014D00D0(a0, v4);
        if (M(s32, a0, 0xc) < 33) {
            BtlUnitsSetSpeed(v8, 7, (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f)));
            BtlUnitsSetSpeed(v8, 1, 1.0f);
        } else if (!(M(s32, v4, 0x10))) {
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
            BtlCamMotionStart(*(s32 *)v4, M(s32, v4, 0x4), 120);
            M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, v8, 0x80);
            M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, v8, 0x88);
            M(s32, *(s32 *)btlCamMotionPtr, 0x28) = (((M(s32, v8, 0xa8)) + 0x8000) & 0xffff);
            if (*(s32 *)(M(s32, a0, 0x18)) >= 4) {
                vC = *(s32 *)(M(s32, M(s32, a0, 0x18), 0x120));
            } else {
                vC = 0;
            }
            switch (vC) {
            case 114:
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = (M(f32, *(s32 *)btlCamMotionPtr, 0x10) + (njSin(M(s32, v8, 0xa8)) * 2.5e+02f));
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = 2.6e+02f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = (M(f32, *(s32 *)btlCamMotionPtr, 0x18) + (njCos(M(s32, v8, 0xa8)) * 2.5e+02f));
                break;
            case 163:
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = 1.6e+02f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = 3e+02f;
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = (((M(s32, *(s32 *)btlCamMotionPtr, 0x28)) - 0x4000) & 0xffff);
                break;
            case 183:
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = 2.8e+02f;
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = (((M(s32, *(s32 *)btlCamMotionPtr, 0x28)) - 0x2000) & 0xffff);
                M(s32, *(s32 *)btlCamMotionPtr, 0x24) = 0xf000;
                M(s32, *(s32 *)btlCamMotionPtr, 0x30) = 1;
                break;
            }
            M(s32, v4, 0x14)++;
        }
        break;
    case 2:
        if (M(s32, a0, 0xc) == 24) {
            UnitEffectSetState(*(s32 *)v8, 5);
            BtlMovieInit();
        } else if (M(s32, a0, 0xc) == 56) {
            BtlMoviePlay(D_014D1508, 2);
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
            movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), FxMod14DMovieFrame, a0);
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        if ((((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr)) == 2)) {
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 4:
        break;
    case 5:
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
        M(s32, v4, 0x20) = -1;
        M(s32, v4, 0x24) = -1;
        SePlayEx(0x5af, 8, 0, 0);
        M(s32, v4, 0x20) = SePlayEx(0x5b0, 8, 64, 0);
        M(s32, v4, 0x24) = SePlayEx(0x5b1, 8, 192, 0);
        M(s32, v4, 0x1c) = 1;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
        break;
    case 6:
        func_014D0EE0(v4);
        M(s32, a0, 0xc) = 0;
        break;
    case 7:
        func_014D0EE0(v4);
        if (M(s32, a0, 0xc) == 2) {
            func_014D1258(a0, ((u8 *)&v10), 0, ((u8 *)&v14));
            BtlCamMotionStart(M(s32, v4, 0x8), M(s32, v4, 0xc), 0);
            M(f32, *(s32 *)btlCamMotionPtr, 0x10) = v10;
            M(f32, *(s32 *)btlCamMotionPtr, 0x18) = v14;
            M(s32, *(s32 *)btlCamMotionPtr, 0x24) = 1;
            M(s32, *(s32 *)btlCamMotionPtr, 0x30) = 1;
        }
        if (M(s32, a0, 0xc) == 3) {
            BtlUnitsSetSpeed(v8, 7, 0.0f);
            BtlUnitsSetSpeed(v8, 2, 1.0f);
        }
        if (!(*(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
            BtlMovieExit();
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            BtlUnitHitAreaTargets(v8, 0);
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 8:
        if (((M(s32, a0, 0xc) >= 33) && (M(s32, a0, 0xc) < 65))) {
            BtlUnitsSetSpeed(v8, 7, (((f32)((M(s32, a0, 0xc)) - 32)) / 32.0f));
            BtlUnitsSetSpeed(v8, 2, 1.0f);
        }
        if (M(s32, a0, 0xc) >= 65) {
            *(s32 *)a0 = 0;
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            CameraStart(1, 64, 0, 0);
            BtlUnitsSetSpeed(v8, 7, 1.0f);
            func_014D0370(v4);
            BattleFree(M(s32, a0, 0x14));
            break;
        }
        break;
    }
}
