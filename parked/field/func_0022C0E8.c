/* score 23559 - compiling draft, switch structure not yet matched */
#include "common.h"

s32 ScriptVarRead();
s32 ScriptVarWrite();
s32 SndAlloc();
s32 SndFree();
s32 SndPlay();
s32 SndSetVolume();
s32 dpadd();
s32 dpmul();
s32 dptofp();
s32 fptodp();
s32 *PartyMemberGet();
s32 *PartyGetMemberById();
s32 CamLockSet();
s32 GphWipeStart();
s32 ChrObjSetMotionNumberMiniGame();
s32 ChrObjSetFlagsMiniGame();
s32 MiniGamePlayerUpdate();
s32 MiniGameRivalUpdate();
s32 MiniGamePullUpdate();
s32 MiniGameDrawMarks();
s32 func_0022D658();
s32 FieldBarSlideDraw();
s32 func_0022D960();
s32 func_0022DA78();
s32 MiniGameQuadDraw();
s32 MiniGameSetScales();
s32 MiniGameSoundUpdate();
s32 litodp();
extern s32 camField;
extern s32 gMiniGameState;
extern s16 gMiniGameLevel;
extern s16 gMiniGameSoundCount;
extern s32 D_0023B390;
extern s32 gMiniGameQuads;
extern s32 D_0023B4B0;
extern s32 D_2497E8;
extern s32 D_249800;
extern s32 gMiniGameWins;
extern void *gFieldPad;

s16 MiniGameUpdate(s32 arg1) {
    s32 *var_a2;
    s32 *var_v0;
    s32 var_a0;
    f32 *var_v0_4;
    f32 *var_v1_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    s16 temp_v1;
    s16 var_a0_2;
    s16 var_v0_2;
    s16 var_v1;
    s32 var_a1;
    s32 var_s1;
    s32 var_s1_2;
    u16 temp_a2;
    u16 temp_v0_2;
    u16 var_v0_3;
    u8 *temp_v0;
    u8 *temp_v1_2;
    u8 *temp_v1_3;
    u8 *temp_v1_4;

    var_a1 = arg1;
    if ((u32) (*(s32 *)((u8 *)(&(gMiniGameState)) + 0x0)) < 0x33U) {
        switch ((*(s32 *)((u8 *)(&(gMiniGameState)) + 0x0))) {
        case 1:
            (*(s32 *)((u8 *)(&(gMiniGameState)) + 0x0)) = 2;
            goto block_76;
        case 2:
            (*(s32 *)((u8 *)&gMiniGameState - 0x4C80)) = 3;
            *(s16 *)0x249824 = 0;
            goto block_76;
        case 3:
            if (*(s32 *)0x249824 == 0) {
                (*(s32 *)((u8 *)&gMiniGameState - 0x4C80)) = 5;
            }
            goto block_77;
        case 5:
            func_0022DA78(var_a0);
            CamLockSet(0, 1);
            CamLockSet(1, 1);
            var_a0 = 0x4000;
            var_a1 = 0xA;
            (*(s32 *)((u8 *)(&(camField)) + 0x5C)) = 1.55f;
            (*(s32 *)((u8 *)(&(camField)) + 0x48)) = 100.0f;
            (*(s32 *)((u8 *)(&(camField)) + 0x54)) = 0x71C;
            (*(s32 *)((u8 *)(&(camField)) + 0x58)) = 0x4000;
            (*(s32 *)((u8 *)&gMiniGameState - 0x4C80)) = 0xA;
            (*(s32 *)((u8 *)(&(camField)) + 0x44)) = 0;
            (*(s32 *)((u8 *)(&(camField)) + 0x4C)) = 0;
            /* fallthrough */
        case 10:
            func_0022D960(var_a0, var_a1);
            (*(s32 *)((u8 *)&gMiniGameState - 0x4C80)) = 0xB;
            /* fallthrough */
        case 11:
            GphWipeStart(2, 0, 1);
            var_v1 = 0xC;
block_56:
            (*(s32 *)((u8 *)&gMiniGameState - 0x4C80)) = var_v1;
            *(s32 *)0x249824 = 0x1E;
            goto block_76;
        case 12:
            var_v0_2 = *(s32 *)0x249824;
            if (var_v0_2 == 0) {
                if (gMiniGameLevel == 0) {
                    ScriptVarWrite(0, 0x13C, 1, 0x250000);
                    (*(s32 *)((u8 *)&gMiniGameState - 0x4C80)) = 0x32;
                } else {
                    (*(s32 *)((u8 *)&gMiniGameState - 0x4C80)) = 0xD;
                }
                goto block_76;
            }
            goto block_78;
        case 13:
            (*(s32 *)((u8 *)&gMiniGameState - 0x4C80)) = 0xE;
            *(s32 *)0x249824 = 0x3C;
            /* fallthrough */
        case 14:
            temp_f0 = dptofp(dpmul(litodp(*(s16 *)0x249808), 0xFF00 << 0x2E));
            (*(s32 *)((u8 *)(&(gMiniGameQuads)) + 0x104)) = dptofp(dpadd(fptodp(temp_f0), 0xFF80 << 0x2E));
            (*(s32 *)((u8 *)(&(gMiniGameQuads)) + 0x10C)) = dptofp(dpadd(fptodp(temp_f0), 0xFF90 << 0x2E));
            MiniGameQuadDraw(&gMiniGameQuads + 0xC8);
            MiniGameQuadDraw(&gMiniGameQuads + 0xF0);
            var_v0_2 = *(s32 *)0x249824;
            if (var_v0_2 == 0) {
                (*(s32 *)((u8 *)&gMiniGameState - 0x4C80)) = 0xF;
                goto block_77;
            }
            goto block_78;
        case 15:
            (*(s32 *)((u8 *)&gMiniGameState - 0x4C80)) = 0x10;
            *(u16 *)0x249826 = 0x1E;
            /* fallthrough */
        case 16:
            (*(s32 *)((u8 *)(&(gMiniGameQuads)) + 0x15C)) = 0.5f;
            (*(s32 *)((u8 *)(&(gMiniGameQuads)) + 0x154)) = 0;
            MiniGameQuadDraw(&gMiniGameQuads + 0x140);
            FieldBarSlideDraw();
            temp_a2 = *(s32 *)0x249826;
            if (temp_a2 == 0) {
                (*(s32 *)((u8 *)&gMiniGameState - 0x4C80)) = 0x11;
                *(s32 *)0x249824 = 0xF;
            }
            if (((*(s32 *)((u8 *)(gFieldPad) + 0x8)) & 0x10000) && ((s16) temp_a2 < 0xF)) {
                var_a0_2 = 0x12;
                *(s16 *)0x249822 = -(s16) temp_a2;
block_75:
                (*(s32 *)((u8 *)&gMiniGameState - 0x4C80)) = var_a0_2;
            }
            goto block_76;
        case 17:
            *(s32 *)0x249822 = (s16) (0xF - (u16) *(s32 *)0x249824);
            MiniGameSetScales(0x250000, 0x250000);
            if ((*(s32 *)0x249824 == 0) || ((*(s32 *)((u8 *)(gFieldPad) + 0x8)) & 0x10000)) {
                (*(s32 *)((u8 *)&gMiniGameState - 0x4C80)) = 0x12;
            }
            MiniGameRivalUpdate(&gFieldPad);
            MiniGamePullUpdate();
            goto block_76;
        case 18:
            MiniGameSetScales(var_a0);
            if (*(s32 *)0x249822 == 0) {
                SndPlay(SndAlloc(0xDC0), 0xDC0);
            }
            (*(s32 *)((u8 *)&gMiniGameState - 0x4C80)) = 0x13;
            /* fallthrough */
        case 19:
            MiniGamePlayerUpdate();
            MiniGameRivalUpdate();
            MiniGamePullUpdate();
            temp_v1 = *(u16 *)0x249820 + 1;
            *(u16 *)0x249820 = (u16) temp_v1;
            if (temp_v1 == 0x1E) {
                *(u16 *)0x249820 = 0;
                *(u16 *)0x24981E += 1;
            }
            if ((s16) *(u16 *)0x24981E == 0x3C) {
                *(u16 *)0x24981E = 0;
                *(u16 *)0x24981C += 1;
            }
            temp_f1 = *(f32 *)0x249814;
            if (temp_f1 >= 300.0f) {
                if (gMiniGameLevel == 0) {
                    var_v0_3 = 2;
                } else {
                    var_v0_3 = *(u16 *)0x249810 + 1;
                }
                *(u16 *)0x249810 = var_v0_3;
                (*(s32 *)((u8 *)&gMiniGameState - 0x4C80)) = 0x14;
            } else if (temp_f1 <= -300.0f) {
                (*(s32 *)((u8 *)&gMiniGameState - 0x4C80)) = 0x14;
                (*(s32 *)((u8 *)(&(gMiniGameWins)) + 0x2)) = (u16) ((*(s32 *)((u8 *)(&(gMiniGameWins)) + 0x2)) + 1);
            }
            goto block_76;
        case 20:
            gMiniGameSoundCount = 5;
            SndFree(D_0023B390, &gMiniGameSoundCount);
            (*(s32 *)((u8 *)&gMiniGameState - 0x4C80)) = 0x15;
            *(s32 *)0x249824 = 0x5A;
            /* fallthrough */
        case 21:
            if (*(s32 *)0x249814 >= 300.0f) {
                (*(s32 *)((u8 *)(&(gMiniGameQuads)) + 0x134)) = 0.5f;
                (*(s32 *)((u8 *)(&(gMiniGameQuads)) + 0x12C)) = 0;
            } else {
                (*(s32 *)((u8 *)(&(gMiniGameQuads)) + 0x12C)) = 0x3F000000;
                (*(s32 *)((u8 *)(&(gMiniGameQuads)) + 0x134)) = 1.0f;
            }
            MiniGameQuadDraw(&D_0023B4B0);
            if (((*(s32 *)((u8 *)&gMiniGameWins - 0x67F0)) < 2) && ((s16) (*(s32 *)((u8 *)(&(gMiniGameWins)) + 0x2)) < 2)) {
                if ((*(s32 *)0x249824 == 0) || (var_v0_2 = *(s32 *)0x249824, (((*(s32 *)((u8 *)(gFieldPad) + 0x10)) & 2) != 0))) {
                    *(s32 *)0x249808 = (s16) ((u16) *(s32 *)0x249808 + 1);
                    GphWipeStart(2, 0, 0, 0x250000);
                    (*(s32 *)((u8 *)&gMiniGameState - 0x4C80)) = 0x16;
                    *(s32 *)0x249824 = 0x1E;
                    goto block_76;
                }
            } else if ((*(s32 *)0x249824 == 0) || (var_v0_2 = *(s32 *)0x249824, (((*(s32 *)((u8 *)(gFieldPad) + 0x10)) & 2) != 0))) {
                (*(s32 *)((u8 *)&gMiniGameState - 0x4C80)) = 0x1E;
                goto block_76;
            }
            goto block_78;
        case 22:
            if (*(s32 *)0x249824 == 0) {
                (*(s32 *)((u8 *)&gMiniGameState - 0x4C80)) = 0xA;
            }
            goto block_77;
        case 30:
            GphWipeStart(2, 0, 0);
            var_v1 = 0x1F;
            goto block_56;
        case 31:
            var_v0_2 = *(s32 *)0x249824;
            if (var_v0_2 == 0) {
                (*(s32 *)((u8 *)&gMiniGameState - 0x4C80)) = 0x20;
                goto block_77;
            }
            goto block_78;
        case 32:
            temp_v1_2 = *(void **)0x249868;
            var_s1 = 2;
            (*(s32 *)((u8 *)(temp_v1_2) + 0x8)) = (u16) ((*(s32 *)((u8 *)(temp_v1_2) + 0x8)) & ~0x40);
            ChrObjSetMotionNumberMiniGame((*(s32 *)((u8 *)(temp_v1_2) + 0x24)), 1);
            ChrObjSetFlagsMiniGame((*(s32 *)((u8 *)((*(void **)0x249868)) + 0x24)), 0x1000, 1);
            temp_v1_3 = *(void **)0x24986C;
            (*(s32 *)((u8 *)(temp_v1_3) + 0x8)) = (u16) ((*(s32 *)((u8 *)(temp_v1_3) + 0x8)) & ~0x40);
            ChrObjSetMotionNumberMiniGame((*(s32 *)((u8 *)(temp_v1_3) + 0xC)), 1);
            ChrObjSetFlagsMiniGame((*(s32 *)((u8 *)((*(void **)0x24986C)) + 0xC)), 0x1000, 1);
            var_a2 = &D_2497E8;
            var_v1_2 = (*(s32 *)((u8 *)((*(void **)0x249868)) + 0x24)) + 8;
            var_v0_4 = (*(s32 *)((u8 *)((*(void **)0x24986C)) + 0xC)) + 8;
            do {
                var_s1 -= 1;
                *var_v1_2 = (*(s32 *)((u8 *)(var_a2) + 0x0));
                var_v1_2 += 4;
                temp_f0_2 = (*(s32 *)((u8 *)(var_a2) + 0xC));
                var_a2 += 4;
                *var_v0_4 = temp_f0_2;
                var_v0_4 += 4;
            } while (var_s1 >= 0);
            (*(s32 *)((u8 *)((*(void **)0x249868)) + 0x20)) = (s32) (*(s32 *)((u8 *)&D_249800 - 0x6800));
            (*(s32 *)((u8 *)((*(void **)0x24986C)) + 0x24)) = (s32) (*(s32 *)((u8 *)(&(D_249800)) + 0x4));
            if (gMiniGameLevel != 0) {
                var_s1_2 = 1;
                do {
                    temp_v1_4 = PartyMemberGet(var_s1_2);
                    var_s1_2 += 1;
                    if (temp_v1_4 != NULL) {
                        (*(s32 *)((u8 *)(temp_v1_4) + 0x8)) = (u16) ((*(s32 *)((u8 *)(temp_v1_4) + 0x8)) | 1);
                    }
                } while (var_s1_2 < 4);
            }
            temp_v0 = PartyGetMemberById(9);
            if (temp_v0 != NULL) {
                (*(s32 *)((u8 *)(temp_v0) + 0x8)) = (u16) ((*(s32 *)((u8 *)(temp_v0) + 0x8)) | 1);
            }
            SndFree(D_0023B390);
            (*(s32 *)((u8 *)&gMiniGameState - 0x4C80)) = 0x21;
            goto block_76;
        case 33:
            (*(s32 *)((u8 *)&gMiniGameState - 0x4C80)) = 0x22;
            goto block_76;
        case 34:
            (*(s32 *)((u8 *)&gMiniGameState - 0x4C80)) = 0;
            CamLockSet(0, 0);
            CamLockSet(1, 0);
            (*(s32 *)((u8 *)(&(camField)) + 0x54)) = 0xCCC;
            (*(s32 *)((u8 *)(&(camField)) + 0x5C)) = 1.0f;
            if ((s16) (*(s32 *)((u8 *)(&(gMiniGameWins)) + 0x2)) < (*(s32 *)((u8 *)&gMiniGameWins - 0x67F0))) {
                ScriptVarWrite(0, 0x12, 2);
                *(s16 *)0x2497E0 = 1;
            } else {
                ScriptVarWrite(0, 0x12, 1);
                *(s32 *)0x2497E0 = 0;
            }
            goto block_76;
        case 50:
            if (ScriptVarRead(0, 0x13C) == 2) {
                var_a0_2 = 0xF;
                *(s16 *)0x24982A = 0x258;
                goto block_75;
            }
            goto block_77;
        }
    } else {
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    ;
block_76:
block_77:
        var_v0_2 = *(s32 *)0x249824;
block_78:
        if (var_v0_2 > 0) {
            *(s32 *)0x249824 = (s16) ((u16) *(s32 *)0x249824 - 1);
        }
        if (*(s16 *)0x249828 > 0) {
            *(s32 *)0x249828 = (s16) ((u16) *(s16 *)0x249828 - 1);
            (*(s32 *)((u8 *)(&(gMiniGameQuads)) + 0x154)) = 0x3F000000;
            (*(s32 *)((u8 *)(&(gMiniGameQuads)) + 0x15C)) = 1.0f;
            MiniGameQuadDraw(&gMiniGameQuads + 0x140);
        }
        if ((s16) *(s32 *)0x249826 > 0) {
            temp_v0_2 = *(s32 *)0x249826 - 1;
            *(s32 *)0x249826 = temp_v0_2;
            if ((temp_v0_2 << 0x10) == 0) {
                *(s32 *)0x249828 = 0x1E;
                gMiniGameSoundCount = 1;
                SndPlay(D_0023B390, 0x6C2, &gMiniGameSoundCount, 0x250000);
                SndSetVolume(D_0023B390, 0xF5, 0x64);
            }
        }
        if (((u32) ((s16) (u16) (*(s32 *)((u8 *)(&(gMiniGameState)) + 0x0)) - 0xA) < 0x14U) || ((s16) (u16) (*(s32 *)((u8 *)(&(gMiniGameState)) + 0x0)) == 0x32)) {
            MiniGameDrawMarks();
            func_0022D658();
            MiniGameSoundUpdate();
        }
        var_v0 = (s32 *) *(s32 *)0x2497E0;
    }
    return (s16) var_v0;
}
