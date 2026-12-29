#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlMoviePlayerPtr[];
extern u8 btlUnitMaskPtr[];
extern u8 btlCamMotionPtr[];
extern u8 D_015C2588[];
extern s32 func_015C02A0(s32, s32);
extern s32 func_015C0540(s32);
extern s32 FxMod15CDraw();
extern s32 FxMod15CMovieFrame();

void FxMod15CUpdate(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    f32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
    f32 v20;
    s32 v24;
    s32 v28;
    v4 = M(s32, a0, 0x18);
    v8 = M(s32, a0, 0x14);
    switch (M(s32, a0, 0x8)) {
    case 0:
        M(s32, v8, 0x10) = 1;
        M(s32, v8, 0x14) = 0;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_015C02A0(a0, v8);
        if (M(s32, a0, 0xc) < 33) {
            BtlUnitsSetSpeed(v4, 7, (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f)));
            BtlUnitsSetSpeed(v4, 1, 1.0f);
        } else if (!(M(s32, v8, 0x10))) {
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x24) = FxMod15CDraw;
            BtlCamMotionStart(*(s32 *)v8, M(s32, v8, 0x4), 96);
            M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, v4, 0x80);
            M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, v4, 0x88);
            M(s32, *(s32 *)btlCamMotionPtr, 0x28) = (((M(s32, v4, 0xa8)) + 0x8000) & 0xffff);
            if (*(s32 *)v4 >= 4) {
                vC = *(s32 *)(M(s32, v4, 0x120));
            } else {
                vC = 0;
            }
            switch (vC) {
            case 183:
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = 2.7e+02f;
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = (((M(s32, *(s32 *)btlCamMotionPtr, 0x28)) - 0x2000) & 0xffff);
                break;
            }
            M(s32, v8, 0x14) = 1;
        }
        break;
    case 2:
        M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
        if (M(s32, a0, 0xc) == 32) {
            UnitEffectSetState(*(s32 *)v4, 5);
            BtlMovieInit();
        } else if (M(s32, a0, 0xc) == 80) {
            BtlMoviePlay(D_015C2588, 2);
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
            movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), FxMod15CMovieFrame, a0);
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
            movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2);
            movSetBrightness(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 255);
            movSetDarkness(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
            movSetPosition(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0.0f, 0.0f);
            movSetSize(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 6.4e+02f, 4.8e+02f);
            movSetDepth(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 4.5e+02f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, 0.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, 0.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, 0.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, 0.0f, 1.0f, 1.0f, 1.0f);
            movSetVisible(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
            M(s32, v8, 0x24) = EnvLightAlloc(0x10000);
            M(s32, v8, 0x28) = EnvLightAlloc(0x10000);
            EnvLightSetPosition(M(s32, v8, 0x24), (M(f32, v4, 0x80) + (njSin(((M(s32, v4, 0xa8)) + 0x4800)) * 4.5e+03f)), (M(f32, v4, 0x84) + 1e+02f), (M(f32, v4, 0x88) + (njCos(((M(s32, v4, 0xa8)) + 0x4800)) * 4.5e+03f)));
            EnvLightSetPosition(M(s32, v8, 0x28), (M(f32, v4, 0x80) + (njSin(((M(s32, v4, 0xa8)) - 0x4800)) * 4.5e+03f)), (M(f32, v4, 0x84) + 1e+02f), (M(f32, v4, 0x88) + (njCos(((M(s32, v4, 0xa8)) - 0x4800)) * 4.5e+03f)));
            EnvLightSetColor(M(s32, v8, 0x24), 1.0f, 1.0f, 0.5f, 1.0f);
            EnvLightSetColor(M(s32, v8, 0x28), 1.0f, 1.0f, 0.5f, 1.0f);
            EnvLightSetRange(M(s32, v8, 0x24), 4e+03f, 5e+03f);
            EnvLightSetRange(M(s32, v8, 0x28), 4e+03f, 5e+03f);
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
            SePlayHeld(0x618, 0);
            SePlayHeld(0x619, 0);
        }
        break;
    case 5:
    case 6:
        if (M(s32, a0, 0xc) < 19) {
            v10 = (((f32)(M(s32, a0, 0xc))) / 18.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, v10, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, v10, 1.0f, 1.0f, 1.0f);
        }
        if (!((M(s32, a0, 0xc) < 83) || !(M(s32, a0, 0xc) < 0x12d))) {
            v10 = (((f32)((M(s32, a0, 0xc)) - 82)) / 218.0f);
            vC = (0x4000 - ((s32)((1.0f - ((njCos(((((M(s32, a0, 0xc)) - 82) * 0x8000) / 218)) * 0.5f) + 0.5f)) * 12288.0f)));
            if (1.0f < v10) {
                v10 = 1.0f;
            }
            EnvLightBlendColor(1.0f, 1.0f, 1.0f, 0.8f, v10);
            EnvLightBlendDirection((njCos(vC) * njSin(M(s32, v4, 0xa8))), (-(njSin(vC))), (njCos(vC) * njCos(M(s32, v4, 0xa8))), v10);
            EnvLightBlendIntensity(0.2f, v10);
            EnvLightSetIntensity(M(s32, v8, 0x24), (v10 * 0.3f));
            EnvLightSetIntensity(M(s32, v8, 0x28), (v10 * 0.3f));
            movSetDepth(*(s32 *)(*(s32 *)btlMoviePlayerPtr), ((v10 * 4.5e+02f) + 4.5e+02f));
        }
        if (M(s32, a0, 0xc) == (0x12c - ((s32)(M(f32, a0, 0x10))))) {
            M(s32, v4, 0x50)++;
            M(s32, v4, 0x54) = 0;
        }
        break;
    case 7:
        if (M(s32, a0, 0xc) == 1) {
            BtlCamMotionStart(M(s32, v8, 0x8), M(s32, v8, 0xc), 0);
            M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, v8, 0x18);
            M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, v8, 0x1c);
            M(s32, *(s32 *)btlCamMotionPtr, 0x28) = M(s32, v8, 0x20);
            M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = 3e+02f;
            M(s32, *(s32 *)btlCamMotionPtr, 0x24) = -0x7c0;
            M(s32, *(s32 *)btlCamMotionPtr, 0x30) = 1;
        }
        if (M(s32, a0, 0xc) == 2) {
            BtlUnitsSetSpeed(v4, 7, 0.0f);
            BtlUnitsSetSpeed(v4, 2, 1.0f);
            EnvLightBlendColor(1.0f, 1.0f, 1.0f, 1.0f, 0.0f);
            EnvLightBlendDirection(1.0f, 0.0f, 0.0f, 0.0f);
            EnvLightBlendIntensity(0.0f, 0.0f);
            EnvLightSetColor(M(s32, v8, 0x24), 1.0f, 1.0f, 0.0f, 1.0f);
            EnvLightSetColor(M(s32, v8, 0x28), 1.0f, 1.0f, 0.0f, 1.0f);
            EnvLightSetRange(M(s32, v8, 0x24), 6e+02f, 6e+02f);
            EnvLightSetRange(M(s32, v8, 0x28), 6e+02f, 6e+02f);
            movSetPosition(*(s32 *)(*(s32 *)btlMoviePlayerPtr), -21.333313f, -16.0f);
            movSetSize(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 682.6666f, 512.0f);
        }
        v10 = (((f32)(M(s32, a0, 0xc))) / 452.0f);
        if (1.0f < v10) {
            v10 = 1.0f;
        }
        v18 = 0;
        while (((u32)v18 < 2)) {
            v20 = (((((f32)(syRand())) / 32768.0f) * 6e+02f) + 0.5f);
            v24 = ((s32)((((f32)(syRand())) / 32768.0f) * 16384.0f));
            v28 = ((s32)((((f32)(syRand())) / 32768.0f) * 65536.0f));
            EnvLightSetPosition(((struct { u8 pad[36]; struct { s32 a; } e[1]; } *)v8)->e[v18].a, (M(f32, v8, 0x18) + ((njCos(v24) * njSin(v28)) * v20)), ((-(njSin(v24))) * v20), (M(f32, v8, 0x1c) + ((njCos(v24) * njCos(v28)) * v20)));
            EnvLightSetIntensity(((struct { u8 pad[36]; struct { s32 a; } e[1]; } *)v8)->e[v18].a, ((((f32)(syRand())) / 32768.0f) * v10));
            v18 = (v18 + 1);
        }
        v14 = ((*(s32 *)btlUnitsPtr) + 0x1bf0);
        vC = *(s32 *)btlUnitsPtr;
        v1C = 1;
        while (((u32)vC < v14)) {
            if (((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & v1C)) {
                M(f32, vC, 0x10) = ((v10 * 0.5f) + 0.1f);
                M(f32, vC, 0x14) = 1.0f;
                M(f32, vC, 0x18) = 0.5f;
                M(f32, vC, 0x1c) = 1.0f;
            }
            vC = (vC + 0x254);
            v1C = (v1C << 1);
        }
        break;
    case 8:
        if (!((M(s32, a0, 0xc) < 7) || !(M(s32, a0, 0xc) < 51))) {
            v20 = (1.0f - (((f32)((M(s32, a0, 0xc)) - 6)) / 44.0f));
            v24 = ((*(s32 *)btlUnitsPtr) + 0x1bf0);
            v28 = *(s32 *)btlUnitsPtr;
            v1C = 1;
            while (((u32)v28 < v24)) {
                if (((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & v1C)) {
                    M(f32, v28, 0x10) = (v20 * 0.7f);
                    M(f32, v28, 0x14) = 1.0f;
                    M(f32, v28, 0x18) = (v20 * 0.7f);
                    M(f32, v28, 0x1c) = 1.0f;
                    if (0.7f <= (((f32)(syRand())) / 32768.0f)) {
                        M(f32, v28, 0x10) = (M(f32, v28, 0x10) + (v20 * 0.5f));
                        if (1.0f < M(f32, v28, 0x10)) {
                            M(f32, v28, 0x10) = 1.0f;
                        }
                        M(f32, v28, 0x18) = (M(f32, v28, 0x18) + (v20 * 0.5f));
                        if (1.0f < M(f32, v28, 0x18)) {
                            M(f32, v28, 0x18) = 1.0f;
                        }
                    }
                }
                v28 = (v28 + 0x254);
                v1C = (v1C << 1);
            }
        }
        if (!(*(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
            v24 = ((*(s32 *)btlUnitsPtr) + 0x1bf0);
            v28 = *(s32 *)btlUnitsPtr;
            v1C = 1;
            while (((u32)v28 < v24)) {
                if (((*(s32 *)(*(s32 *)btlUnitMaskPtr)) & v1C)) {
                    M(f32, v28, 0x10) = M(f32, v28, 0x14) = M(f32, v28, 0x18) = M(f32, v28, 0x1c) = 0.0f;
                }
                v28 = (v28 + 0x254);
                v1C = (v1C << 1);
            }
            EnvLightFree(M(s32, v8, 0x24));
            EnvLightFree(M(s32, v8, 0x28));
            if (M(s32, v8, 0x14) < 4) {
                BtlUnitHitAreaTargets(M(s32, a0, 0x18), 0);
            }
            BtlMovieExit();
            M(s32, v4, 0x50)++;
            M(s32, v4, 0x54) = 0;
            CameraStart(1, 128, 0, 0);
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
            M(s32, v4, 0x50)++;
            M(s32, v4, 0x54) = 0;
            func_015C0540(v8);
            return;
        }
        break;
    }
    if (!(((M(s32, a0, 0x8) < 5) || !(M(s32, a0, 0x8) < 8)) || *(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
        M(s32, a0, 0x8) = 8;
    }
}
