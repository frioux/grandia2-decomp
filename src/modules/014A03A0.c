#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlMoviePlayerPtr[];
extern u8 btlCamMotionPtr[];
extern u8 D_014A3CC0[];
extern s32 func_014A0070(s32, s32);
extern s32 func_014A0310(s32);
extern s32 FxMod14AMovieFrame();
extern s32 FxMod14AReaction();
extern s32 FxMod14AReaction2();

void FxMod14AUpdate(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    v4 = M(s32, a0, 0x14);
    v8 = M(s32, a0, 0x18);
    switch (M(s32, a0, 0x8)) {
    case 0:
        IpPanelSetMode(4, 18, 1);
        IpGaugeSetShown(0);
        M(s32, v4, 0x40) = 1;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x8)++;
    case 1:
        func_014A0070(a0, v4);
        if (M(s32, a0, 0xc) < 33) {
            BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0xc))) / 32.0f)));
            BtlUnitsSetSpeed(v8, 1, 1.0f);
        } else if (!(M(s32, v4, 0x40))) {
            M(s32, a0, 0x8)++;
            M(s32, a0, 0xc) = 0;
            BtlCamMotionStart(*(s32 *)v4, M(s32, v4, 0x4), 64);
            M(f32, *(s32 *)btlCamMotionPtr, 0x8) = 0.25f;
            M(s32, *(s32 *)btlCamMotionPtr, 0x30) = 1;
            M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, v8, 0x80);
            M(f32, *(s32 *)btlCamMotionPtr, 0x14) = 3e+01f;
            M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, v8, 0x88);
            M(s32, *(s32 *)btlCamMotionPtr, 0x28) = (((M(s32, v8, 0xa8)) + 0x8000) & 0xffff);
        }
        break;
    case 2:
        M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
        if (M(s32, a0, 0xc) == 32) {
            UnitEffectSetState(*(s32 *)v8, 5);
        } else if (M(s32, a0, 0xc) == 64) {
            BtlMovieInit();
        } else if (M(s32, a0, 0xc) == 72) {
            BtlMoviePlay(D_014A3CC0, 2);
            movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), FxMod14AMovieFrame, *(s32 *)(*(s32 *)btlMoviePlayerPtr));
            M(s32, a0, 0x8)++;
        }
        break;
    case 3:
        M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
        vC = ((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr));
        if (vC == 2) {
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 4:
        if (M(s32, a0, 0xc) == 16) {
            SePlayHeld(0x59b, 0);
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
            movSetBrightness(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 255);
            movSetDarkness(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
            movSetPosition(*(s32 *)(*(s32 *)btlMoviePlayerPtr), -13.333313f, -1e+01f);
            movSetSize(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 666.6666f, 5e+02f);
            movSetDepth(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, 1.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, 1.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, 1.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, 1.0f, 1.0f, 1.0f, 1.0f);
            movSetVisible(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
            M(s32, v4, 0x44) = 0;
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
        }
        break;
    case 5:
        break;
    case 6:
        switch (M(s32, v4, 0x44)) {
        case 0:
            break;
        case 1:
            M(s32, a0, 0xc) = 0;
            M(s32, v4, 0x44)++;
        case 2:
            if (M(s32, a0, 0xc) == 1) {
                BtlCamMotionStart(M(s32, v4, 0x8), M(s32, v4, 0xc), 0);
                M(f32, *(s32 *)btlCamMotionPtr, 0x8) = 0.25f;
                M(s32, *(s32 *)btlCamMotionPtr, 0x30) = 1;
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = -7e+02f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = 1e+02f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = 3.5e+02f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = 3e+02f;
                BtlCamShakeStart(0, 5.0f, 5.0f, 5.0f, 5.0f, 1);
                BtlCamShakeSetMoviePos(-13.333313f, -1e+01f);
            } else if (M(s32, a0, 0xc) >= 2) {
                BtlUnitsSetSpeed(0, 7, 1.0f);
                BtlUnitsSetSpeed(v8, 1, 0.0f);
                vC = 0;
                while (vC < 12) {
                    if (!((((M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), 0x48) < 64) || (vC == *(s32 *)v8)) || M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), 0x4)) || !(!(M(s32, v8, 0x4)) || (vC != M(s32, v8, 0x4))))) {
                        UnitHitReaction((s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), 0xa8), 0.0f, 0);
                        if (!((M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), 0x64)) & 2)) {
                            BtlUnitSetReactionHandler((s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), FxMod14AReaction);
                        }
                    }
                    vC = (vC + 1);
                }
                M(s32, v4, 0x44)++;
            }
            break;
        case 3:
            break;
        case 4:
            M(s32, a0, 0xc) = 0;
            M(s32, v4, 0x44)++;
        case 5:
            if (M(s32, a0, 0xc) > 0) {
                BtlCamShakeStart(0, 0.0f, 0.0f, 0.0f, 0.0f, 0);
                BtlUnitsSetSpeed(0, 7, 0.0f);
                movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
                M(s32, a0, 0x8)++;
            }
            break;
        }
        break;
    case 7:
        if (!(*(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
            IpPanelSetMode(4, 16, 1);
            IpGaugeSetShown(1);
            BtlMovieExit();
            M(s32, v8, 0x50)++;
            M(s32, v8, 0x54) = 0;
            CameraStart(6, 0, 0, 0);
            BtlUnitsSetSpeed(0, 7, 1.0f);
            v10 = *(s32 *)btlUnitsPtr;
            vC = 0;
            while (vC < 12) {
                ((struct { u8 pad[16]; struct { s32 a; } e[1]; } *)v4)->e[vC].a = 0;
                if (!((((M(s32, v10, 0x48) < 64) || (vC == *(s32 *)v8)) || M(s32, v10, 0x4)) || !(!(M(s32, v8, 0x4)) || (vC != M(s32, v8, 0x4))))) {
                    if (((M(s32, v10, 0x64)) & 2)) {
                        if (*(s32 *)v8 < 4) {
                            if (vC < 4) {
                                UnitHitReaction(v10, M(s32, v10, 0xa8), 0.0f, 0);
                            } else {
                                BtlHitResolve(v8, v10, M(s32, v10, 0xa8));
                                v14 = 4;
                                while (v14 < 12) {
                                    if (M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v14]), 0x4) == vC) {
                                        BtlHitResolve(v8, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v14]), M(s32, v10, 0xa8));
                                    }
                                    v14 = (v14 + 1);
                                }
                            }
                        } else if (vC < 4) {
                            BtlHitResolve(v8, v10, M(s32, v10, 0xa8));
                        } else {
                            UnitHitReaction(v10, M(s32, v10, 0xa8), 0.0f, 0);
                        }
                    } else {
                        ((struct { u8 pad[16]; struct { s32 a; } e[1]; } *)v4)->e[vC].a = 1;
                        UnitHitReaction(v10, M(s32, v10, 0xa8), 0.0f, 0);
                        BtlUnitSetReactionHandler(v10, FxMod14AReaction2);
                        M(f32, v10, 0x80) = (((((f32)(syRand())) / 32768.0f) - 0.5f) * 1e+03f);
                        M(f32, v10, 0x88) = (((((f32)(syRand())) / 32768.0f) - 0.5f) * 1e+03f);
                    }
                }
                vC = (vC + 1);
                v10 = (v10 + 0x254);
            }
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x8)++;
        }
        break;
    case 8:
        v10 = *(s32 *)btlUnitsPtr;
        v14 = 0;
        while (v14 < 12) {
            if (!(!(((struct { u8 pad[16]; struct { s32 a; } e[1]; } *)v4)->e[v14].a) || !(M(f32, v10, 0x84) == 0.0f))) {
                ((struct { u8 pad[16]; struct { s32 a; } e[1]; } *)v4)->e[v14].a = 0;
                BtlCamShakeStart(30, 1e+02f, 0.0f, 5e+01f, 0.0f, 0);
                PtclBtlDustSpawn(128, M(f32, v10, 0x80), M(f32, v10, 0x88), 0);
                if (*(s32 *)v8 < 4) {
                    if (v14 < 4) {
                        UnitHitReaction(v10, M(s32, v10, 0xa8), 0.0f, 0);
                    } else {
                        BtlHitResolve(v8, v10, M(s32, v10, 0xa8));
                        vC = 4;
                        while (vC < 12) {
                            if (M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), 0x4) == v14) {
                                BtlHitResolve(v8, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), M(s32, v10, 0xa8));
                            }
                            vC = (vC + 1);
                        }
                    }
                } else if (v14 < 4) {
                    BtlHitResolve(v8, v10, M(s32, v10, 0xa8));
                } else {
                    UnitHitReaction(v10, M(s32, v10, 0xa8), 0.0f, 0);
                }
            }
            v14 = (v14 + 1);
            v10 = (v10 + 0x254);
        }
        v14 = 0;
        while (v14 < 12) {
            if (((struct { u8 pad[16]; struct { s32 a; } e[1]; } *)v4)->e[v14].a) break;
            v14 = (v14 + 1);
        }
        if (v14 >= 12) {
            CameraStart(1, 64, 0, 0);
            M(s32, a0, 0x8)++;
        }
        break;
    case 9:
        *(s32 *)a0 = 0;
        M(s32, v8, 0x50)++;
        M(s32, v8, 0x54) = 0;
        func_014A0310(v4);
        BattleFree(M(s32, a0, 0x14));
        break;
        break;
    }
}
