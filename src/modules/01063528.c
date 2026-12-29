#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];
extern u8 btlMoviePlayerPtr[];
extern u8 btlCamMotionPtr[];
extern u8 D_0106AF90[];
extern u8 D_0106B0A0[];
extern s32 func_01062FC8(s32);
extern s32 func_010633E8(s32);
extern s32 BtlMod106Move86MovieFrame();
extern s32 BtlMod106CameraShot5();
extern s32 BtlMod106Move86Reaction();
extern s32 BtlMod106Move86Reaction2();

void BtlMod106Move86Proc(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(ActionPartyMoveBegin(a0))) return;
            IpPanelSetMode(4, 18, 1);
            IpGaugeSetShown(0);
            *(s32 *)D_0106B0A0 = a0;
            M(s32, a0, 0x118) = BattleAlloc(92);
            v4 = M(s32, a0, 0x118);
            M(s32, v4, 0x58) = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            BtlUnitTurnToTarget(a0);
            func_01062FC8(a0);
            if (!(!(M(f32, a0, 0x38) == M(f32, a0, 0x40)) || (M(s32, a0, 0x28) != M(s32, v8, 0x40)))) {
                M(s32, a0, 0x28) = M(s32, v8, 0x44);
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x7c);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            }
            if (M(s32, a0, 0x4c) < 33) {
                BtlUnitsSetSpeed(0, 7, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 32.0f)));
                BtlUnitsSetSpeed(a0, 1, 1.0f);
            } else if (!(M(s32, v4, 0x58) || (M(s32, a0, 0x28) != M(s32, v8, 0x44)))) {
                BtlCamMotionStart(M(s32, v4, 0x8), M(s32, v4, 0xc), 64);
                M(f32, *(s32 *)btlCamMotionPtr, 0x8) = 0.25f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, a0, 0x80);
                M(f32, *(s32 *)btlCamMotionPtr, 0x14) = 5e+01f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, a0, 0x88);
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff);
                BtlMovieInit();
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, a0, 0x4c) == 64) {
                BtlMoviePlay(D_0106AF90, 2);
                movSetSizeCallback(*(s32 *)(*(s32 *)btlMoviePlayerPtr), BtlMod106Move86MovieFrame, *(s32 *)(*(s32 *)btlMoviePlayerPtr));
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
            vC = ((s32 (*)(s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x20)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr));
            if (vC == 2) {
                M(s32, a0, 0x28) = *(s32 *)v4;
                M(s32, a0, 0x2c) = 0;
                M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x4);
                M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) >= 17) {
                SePlayHeld(0x37b, 0);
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
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 2:
        if (BtlMotionEventFind(a0, 3, 0)) {
            M(s32, a0, 0x3c) = 0;
        }
        switch (M(s32, a0, 0x54)) {
        case 0:
            break;
        case 1:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 2:
            if (M(s32, a0, 0x4c) < 65) {
                BtlUnitsSetSpeed(a0, 1, (1.0f - (((f32)(M(s32, a0, 0x4c))) / 64.0f)));
            }
            break;
        case 3:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 4:
            if (M(s32, a0, 0x4c) == 1) {
                BtlCamMotionStart(M(s32, v4, 0x10), M(s32, v4, 0x14), 0);
                M(f32, *(s32 *)btlCamMotionPtr, 0x8) = 0.25f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = 3e+02f;
                BtlCamShakeStart(0, 2.0f, 2.0f, 2.0f, 2.0f, 1);
                BtlCamShakeSetMoviePos(-13.333313f, -1e+01f);
            } else if (M(s32, a0, 0x4c) == 2) {
                BtlUnitsSetSpeed(0, 7, 1.0f);
                BtlUnitsSetSpeed(a0, 1, 0.0f);
                vC = 0;
                while (vC < 12) {
                    if (!(((M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), 0x48) < 64) || (vC == *(s32 *)a0)) || M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), 0x4))) {
                        UnitHitReaction((s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), 0xa8), 0.0f, 0);
                        if (!((M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), 0x64)) & 2)) {
                            BtlUnitSetReactionHandler((s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), BtlMod106Move86Reaction);
                        }
                    }
                    vC = (vC + 1);
                }
            }
            break;
        case 5:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 6:
            if (M(s32, a0, 0x4c) == 1) {
                BtlCamMotionStart(M(s32, v4, 0x18), M(s32, v4, 0x1c), 0);
                M(f32, *(s32 *)btlCamMotionPtr, 0x8) = 0.25f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x1c) = 5e+02f;
                BtlCamShakeStart(0, 5.0f, 5.0f, 5.0f, 5.0f, 1);
                BtlCamShakeSetMoviePos(-13.333313f, -1e+01f);
            }
            break;
        case 7:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 8:
            if (M(s32, a0, 0x4c) == 1) {
                BtlCamShakeStart(0, 0.0f, 0.0f, 0.0f, 0.0f, 0);
                BtlUnitsSetSpeed(0, 7, 0.0f);
                movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
                M(s32, a0, 0xa8) = ((s32)((((double)(atan2f((-(M(f32, a0, 0x80))), (-(M(f32, a0, 0x88)))))) * 65536.0) / 6.283184));
                BtlCamMotionStart(M(s32, v4, 0x20), M(s32, v4, 0x24), 0);
                M(f32, *(s32 *)btlCamMotionPtr, 0x8) = 0.25f;
                M(f32, *(s32 *)btlCamMotionPtr, 0x10) = M(f32, a0, 0x80);
                M(f32, *(s32 *)btlCamMotionPtr, 0x18) = M(f32, a0, 0x88);
                M(s32, *(s32 *)btlCamMotionPtr, 0x28) = (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff);
                M(s32, a0, 0x54)++;
            }
            break;
        case 9:
            M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
            break;
        case 10:
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 11:
            M(s32, *(s32 *)btlCamMotionPtr, 0xc) = 0;
            if (M(s32, a0, 0x4c) == 1) {
                movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2);
                BtlUnitsSetSpeed(a0, 1, 1.0f);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 3:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (!(*(s32 *)(*(s32 *)btlMoviePlayerPtr))) {
                IpPanelSetMode(4, 16, 1);
                IpGaugeSetShown(1);
                BtlMovieExit();
                BtlUnitsSetSpeed(0, 7, 1.0f);
                v10 = *(s32 *)btlUnitsPtr;
                vC = 0;
                while (vC < 12) {
                    ((struct { u8 pad[40]; struct { s32 a; } e[1]; } *)v4)->e[vC].a = 0;
                    if (!(((M(s32, v10, 0x48) < 64) || (vC == *(s32 *)a0)) || M(s32, v10, 0x4))) {
                        if (((M(s32, v10, 0x64)) & 2)) {
                            if (*(s32 *)a0 < 4) {
                                if (vC < 4) {
                                    UnitHitReaction(v10, M(s32, v10, 0xa8), 0.0f, 0);
                                } else {
                                    BtlHitResolve(a0, v10, M(s32, v10, 0xa8));
                                    v14 = 4;
                                    while (v14 < 12) {
                                        if (M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v14]), 0x4) == vC) {
                                            BtlHitResolve(a0, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v14]), M(s32, v10, 0xa8));
                                        }
                                        v14 = (v14 + 1);
                                    }
                                }
                            } else if (vC < 4) {
                                BtlHitResolve(a0, v10, M(s32, v10, 0xa8));
                            } else {
                                UnitHitReaction(v10, M(s32, v10, 0xa8), 0.0f, 0);
                            }
                        } else {
                            ((struct { u8 pad[40]; struct { s32 a; } e[1]; } *)v4)->e[vC].a = 1;
                            UnitHitReaction(v10, M(s32, v10, 0xa8), 0.0f, 0);
                            BtlUnitSetReactionHandler(v10, BtlMod106Move86Reaction2);
                            M(f32, v10, 0x80) = (((((f32)(syRand())) / 32768.0f) - 0.5f) * 1e+03f);
                            M(f32, v10, 0x88) = (((((f32)(syRand())) / 32768.0f) - 0.5f) * 1e+03f);
                        }
                    }
                    vC = (vC + 1);
                    v10 = (v10 + 0x254);
                }
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
            if (M(s32, a0, 0x4c) == 5) {
                CameraStart(0, 48, a0, BtlMod106CameraShot5);
                M(f32, a0, 0x3c) = 0.5f;
            }
            v10 = *(s32 *)btlUnitsPtr;
            v14 = 0;
            while (v14 < 12) {
                if (!(!(((struct { u8 pad[40]; struct { s32 a; } e[1]; } *)v4)->e[v14].a) || !(M(f32, v10, 0x84) == 0.0f))) {
                    ((struct { u8 pad[40]; struct { s32 a; } e[1]; } *)v4)->e[v14].a = 0;
                    BtlCamShakeStart(30, 1e+02f, 0.0f, 5e+01f, 0.0f, 0);
                    PtclBtlDustSpawn(128, M(f32, v10, 0x80), M(f32, v10, 0x88), 0);
                    if (*(s32 *)a0 < 4) {
                        if (v14 < 4) {
                            UnitHitReaction(v10, M(s32, v10, 0xa8), 0.0f, 0);
                        } else {
                            BtlHitResolve(a0, v10, M(s32, v10, 0xa8));
                            vC = 4;
                            while (vC < 12) {
                                if (M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), 0x4) == v14) {
                                    BtlHitResolve(a0, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[vC]), M(s32, v10, 0xa8));
                                }
                                vC = (vC + 1);
                            }
                        }
                    } else if (v14 < 4) {
                        BtlHitResolve(a0, v10, M(s32, v10, 0xa8));
                    } else {
                        UnitHitReaction(v10, M(s32, v10, 0xa8), 0.0f, 0);
                    }
                }
                v14 = (v14 + 1);
                v10 = (v10 + 0x254);
            }
            v14 = 0;
            while (v14 < 12) {
                if (((struct { u8 pad[40]; struct { s32 a; } e[1]; } *)v4)->e[v14].a) break;
                v14 = (v14 + 1);
            }
            if (!((v14 < 12) || (M(s32, a0, 0x4c) < 9))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 4:
        if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
            CameraStart(1, 64, 0, 0);
            M(s32, a0, 0x28) = M(s32, v8, 0x38);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v8, 0x70);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(Block12, a0, 140) = M(Block12, a0, 128);
            BtlChrStartRecovery(a0);
            func_010633E8(a0);
        }
        break;
    }
}
