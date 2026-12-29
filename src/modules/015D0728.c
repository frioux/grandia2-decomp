#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlMoviePlayerPtr[];
extern u8 btlUnitMaskPtr[];
extern u8 btlFlareStrengthPtr[];
extern u8 btlCamMotionPtr[];
extern u8 D_015D2688[];
extern s32 func_015D0330(s32, s32);
extern s32 func_015D0658(s32);
extern s32 FxMod15DDraw();
extern s32 FxMod15DMovieFrame();

void FxMod15DUpdate(s32 a0) {
    s32 v4;
    s32 v8;
    f32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    f32 v1C;
    v4 = M(s32, a0, 0x18);
    v8 = M(s32, a0, 0x14);
    switch (M(s32, a0, 0x8)) {
    case 0:
        IpPanelSetMode(4, 18, 1);
        IpGaugeSetShown(0);
        M(s32, v8, 0x18) = 1;
        M(s32, v8, 0x1c) = 0;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_015D0330(a0, v8);
        if (M(s32, a0, 0xc) < 33) {
            vC = (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f));
            BtlUnitsSetSpeed(v4, 7, vC);
            BtlUnitsSetSpeed(v4, 1, 1.0f);
        } else if (!(M(s32, v8, 0x18))) {
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x24) = FxMod15DDraw;
            BtlCamMotionStart(*(s32 *)v8, M(s32, v8, 0x4), 96);
            M(f32, *(s32 *)btlCamMotionPtr, 0x10) = (M(f32, v4, 0x80) + (njSin(M(s32, v4, 0xa8)) * 5e+01f));
            M(f32, *(s32 *)btlCamMotionPtr, 0x18) = (M(f32, v4, 0x88) + (njCos(M(s32, v4, 0xa8)) * 5e+01f));
            M(s32, *(s32 *)btlCamMotionPtr, 0x28) = (((M(s32, v4, 0xa8)) + 0x8000) & 0xffff);
            switch (M(s32, v8, 0x38)) {
            case 183:
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = (M(f32, v4, 0x80) + ((njSin(((M(s32, v4, 0xa8)) - 0x2000)) * 5e+01f) * 2.0f));
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = 2.6e+02f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = (M(f32, v4, 0x88) + ((njCos(((M(s32, v4, 0xa8)) - 0x2000)) * 5e+01f) * 2.0f));
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = (((M(s32, v4, 0xa8)) + 0x6000) & 0xffff);
                break;
            }
            M(s32, v8, 0x1c) = 1;
        }
        break;
    case 2:
        M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
        if (M(s32, a0, 0xc) == 32) {
            UnitEffectSetState(*(s32 *)v4, 5);
            BtlMovieInit();
        } else if (M(s32, a0, 0xc) == 80) {
            BtlMoviePlay(D_015D2688, 2);
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
            movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), FxMod15DMovieFrame, a0);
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
    case 5:
        if (M(s32, v8, 0x1c) == 1) {
            M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
            if (M(s32, a0, 0xc) == 60) {
                M(s32, v4, 0x50)++;
                M(s32, v4, 0x54) = 0;
            }
            if (M(s32, a0, 0xc) == 90) {
                M(s32, v8, 0x1c)++;
                M(s32, a0, 0xc) = 0;
            }
        } else if (!((M(s32, a0, 0x8) != 5) || (M(s32, a0, 0xc) < 40))) {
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
            SePlayHeld(0x622, 0);
        }
        break;
    case 6:
        if (M(s32, a0, 0xc) < 21) {
            vC = (((f32)(M(s32, a0, 0xc))) / 2e+01f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, vC, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, vC, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, vC, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, vC, 1.0f, 1.0f, 1.0f);
            *(f32 *)(*(s32 *)btlFlareStrengthPtr) = (1.0f - vC);
            if (M(s32, a0, 0xc) == 20) {
                BtlUnitsSetSpeed(v4, 7, 0.0f);
            }
        }
        break;
    case 7:
        if (!(M(s32, a0, 0xc))) {
            IpPanelSetMode(4, 16, 1);
            IpGaugeSetShown(1);
            BtlCamMotionStart(M(s32, v8, 0x10), M(s32, v8, 0x14), 0);
            M(f32, *(s32 *)btlCamMotionPtr, 0x10) = (M(f32, v8, 0x20) - (njSin(M(s32, v8, 0x28)) * 5e+01f));
            M(f32, *(s32 *)btlCamMotionPtr, 0x18) = (M(f32, v8, 0x24) - (njCos(M(s32, v8, 0x28)) * 5e+01f));
            M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = 7.2e+02f;
            M(s32, *(s32 *)btlCamMotionPtr, 0x24) = 0x200;
            M(s32, *(s32 *)btlCamMotionPtr, 0x28) = M(s32, v8, 0x28);
            M(s32, *(s32 *)btlCamMotionPtr, 0x30) = 1;
            movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2);
            movSetPosition(*(s32 *)(*(s32 *)btlMoviePlayerPtr), -21.333344f, -16.0f);
            movSetSize(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 682.6667f, 512.0f);
        } else if (M(s32, a0, 0xc) == 2) {
            BtlUnitsSetSpeed(v4, 7, 0.0f);
            BtlUnitsSetSpeed(v4, 2, 1.0f);
            *(f32 *)(*(s32 *)btlFlareStrengthPtr) = 1.0f;
        }
        break;
    case 8:
        v1C = (((f32)(M(s32, a0, 0xc))) / 248.0f);
        if (1.0f < v1C) {
            v1C = 1.0f;
        }
        v14 = 0;
        while (((u32)v14 < 2)) {
            EnvLightSetPosition(((struct { u8 pad[44]; struct { s32 a; } e[1]; } *)v8)->e[v14].a, ((M(f32, v8, 0x20) + ((((f32)(syRand())) / 32768.0f) * 1e+04f)) - 5e+03f), (((((f32)(syRand())) / 32768.0f) * 1e+04f) * 0.5f), ((M(f32, v8, 0x24) + ((((f32)(syRand())) / 32768.0f) * 1e+04f)) - 5e+03f));
            EnvLightSetIntensity(((struct { u8 pad[44]; struct { s32 a; } e[1]; } *)v8)->e[v14].a, ((((f32)(syRand())) / 32768.0f) * v1C));
            v14 = (v14 + 1);
        }
        v18 = *(s32 *)(*(s32 *)btlUnitMaskPtr);
        v10 = *(s32 *)btlUnitsPtr;
        while (v18) {
            if (v18 & 1) {
                if (!((M(s32, v10, 0x64)) & 2)) {
                    vC = (((((f32)(syRand())) / 32768.0f) == 0.0f) ? ((-v1C) * 3.0f) : (v1C * 3.0f));
                    M(f32, v10, 0x98) = (njCos(M(s32, v10, 0xa8)) * vC);
                    M(f32, v10, 0xa0) = (njSin(M(s32, v10, 0xa8)) * vC);
                }
                M(f32, v10, 0x10) = ((v1C * 0.5f) + 0.0f);
                M(f32, v10, 0x14) = ((v1C * 0.5f) + 0.25f);
                M(f32, v10, 0x18) = 1.0f;
                M(f32, v10, 0x1c) = 1.0f;
                if (!(M(s32, v10, 0x4))) {
                    if (((((f32)(syRand())) / 32768.0f) <= 0.06666667f)) {
                        if (*(s32 *)v10 < 4) {
                            UnitHitReaction(v10, M(s32, v10, 0xa8), 0.0f, 0);
                        } else {
                            UnitHitReaction(v10, ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f)), 0.0f, 0);
                        }
                    }
                }
            }
            v18 = ((u32)v18 >> 1);
            v10 = (v10 + 0x254);
        }
        break;
    case 9:
        vC = (1.0f - (((f32)(M(s32, a0, 0xc))) / 116.0f));
        if (vC < 0.0f) {
            vC = 0.0f;
        }
        v14 = *(s32 *)(*(s32 *)btlUnitMaskPtr);
        v18 = *(s32 *)btlUnitsPtr;
        while (v14) {
            if (v14 & 1) {
                if (!((M(s32, v18, 0x64)) & 2)) {
                    v1C = (((((f32)(syRand())) / 32768.0f) < 0.5f) ? (vC * 3.0f) : ((-vC) * 3.0f));
                    M(f32, v18, 0x98) = (njCos(M(s32, v18, 0xa8)) * v1C);
                    M(f32, v18, 0xa0) = (njSin(M(s32, v18, 0xa8)) * v1C);
                }
                M(f32, v18, 0x10) = (vC * 0.75f);
                M(f32, v18, 0x14) = (vC * 0.75f);
                M(f32, v18, 0x18) = 1.0f;
                M(f32, v18, 0x1c) = 1.0f;
                if (0.7f <= (((f32)(syRand())) / 32768.0f)) {
                    M(f32, v18, 0x10) = (M(f32, v18, 0x10) + (vC * 0.4f));
                    if (1.0f < M(f32, v18, 0x10)) {
                        M(f32, v18, 0x10) = 1.0f;
                    }
                    M(f32, v18, 0x14) = (M(f32, v18, 0x14) + (vC * 0.4f));
                    if (1.0f < M(f32, v18, 0x14)) {
                        M(f32, v18, 0x14) = 1.0f;
                    }
                }
            }
            v14 = ((u32)v14 >> 1);
            v18 = (v18 + 0x254);
        }
        if (!(*(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
            BtlMovieExit();
            M(s32, v4, 0x50)++;
            M(s32, v4, 0x54) = 0;
            v14 = *(s32 *)(*(s32 *)btlUnitMaskPtr);
            v18 = *(s32 *)btlUnitsPtr;
            while (v14) {
                if (v14 & 1) {
                    M(f32, v18, 0x98) = M(f32, v18, 0xa0) = 0.0f;
                    M(f32, v18, 0x10) = M(f32, v18, 0x14) = M(f32, v18, 0x18) = M(f32, v18, 0x1c) = 0.0f;
                }
                v14 = ((u32)v14 >> 1);
                v18 = (v18 + 0x254);
            }
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 10:
        if (M(s32, a0, 0xc) == 32) {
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
            func_015D0658(v8);
            break;
        }
        break;
    }
}
