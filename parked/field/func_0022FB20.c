/* score 17197 - compiling draft, switch structure not yet matched */
#include "common.h"

s32 ScriptVarRead();
s32 ScriptVarWrite();
s32 SndAlloc();
s32 SndPlay();
s32 FldMoveCmdGlobalAdd11();
s32 FldMoveCmdGlobalAdd12();
s32 CamLockSet();
s32 ChrObjSetMotionNumberMiniGameDraw();
s32 ChrObjSetFlagsMiniGameDraw();
s32 LaneGamePlayerUpdate();
s32 LaneGameRunnerAct();
s32 LaneGameTargetsUpdate();
s32 func_00230DE8();
s32 func_00231188();
s32 LaneGameDrawScore();
s32 func_00231228();
s32 LaneGameTryCatch();
s32 LaneGameQuadDraw();
extern s8 gCamTiltEnabled;
extern s32 camField;
extern s32 gLaneGameState;
extern s16 gLaneGameLevel;
extern s32 gLaneGameGoalByLevel;
extern s32 D_0023BA00;
extern s32 D_0023BA28;
extern s32 D_249888;
extern s32 D_2498B8;
extern s32 D_2498F8;
extern void *gFieldPad;

s16 LaneGameUpdate(void) {
    s32 *var_v0;
    f32 temp_f0;
    f32 temp_f0_2;
    s16 temp_a3_2;
    s16 temp_v0;
    s16 var_v0_2;
    s16 var_v0_3;
    s16 var_v1;
    s32 temp_a0;
    u32 var_v0_4;
    u8 *temp_a0_2;
    u8 *temp_a0_3;
    u8 *temp_a3;
    u8 *temp_v1;
    u8 *temp_v1_2;

    if ((u32) (*(s32 *)((u8 *)(&(gLaneGameState)) + 0x0)) < 0x38U) {
        switch ((*(s32 *)((u8 *)(&(gLaneGameState)) + 0x0))) {
        case 0x1:
            (*(s32 *)((u8 *)(&(gLaneGameState)) + 0x0)) = 2;
            goto block_43;
        case 0x2:
            FldMoveCmdGlobalAdd11(0, 0);
            *(s16 *)0x24989E = 0;
            (*(s32 *)((u8 *)&gLaneGameState - 0x4728)) = 3;
            goto block_44;
        case 0x3:
            if (*(s32 *)0x24989E == 0) {
                (*(s32 *)((u8 *)&gLaneGameState - 0x4728)) = 4;
            }
            goto block_43;
        case 0x4:
            func_00231228(temp_a0);
            CamLockSet(0, 1);
            CamLockSet(1, 1);
            (*(s32 *)((u8 *)(&(camField)) + 0x5C)) = 0.88f;
            gCamTiltEnabled = 0;
            (*(s32 *)((u8 *)(&(camField)) + 0x44)) = 4500.0f;
            (*(s32 *)((u8 *)(&(camField)) + 0x48)) = 80.0f;
            (*(s32 *)((u8 *)(&(camField)) + 0x4C)) = 640.0f;
            (*(s32 *)((u8 *)(&(camField)) + 0x54)) = 0xB60;
            (*(s32 *)((u8 *)(&(camField)) + 0x58)) = 0x4000;
            if (gLaneGameLevel == 0) {
                (*(s32 *)((u8 *)&gLaneGameState - 0x4728)) = 0x32;
            } else {
                (*(s32 *)((u8 *)&gLaneGameState - 0x4728)) = 5;
            }
            goto block_43;
        case 0x5:
            FldMoveCmdGlobalAdd12(0x1E, NULL);
            var_v1 = 0x2D;
            var_v0_2 = 6;
block_42:
            (*(s32 *)((u8 *)&gLaneGameState - 0x4728)) = var_v0_2;
            *(s32 *)0x24989E = var_v1;
            goto block_43;
        case 0x7:
            LaneGameQuadDraw(&D_0023BA00);
            var_v0_3 = *(s32 *)0x24989E;
            if (var_v0_3 == 0) {
                (*(s32 *)((u8 *)&gLaneGameState - 0x4728)) = 0xA;
                goto block_44;
            }
            goto block_45;
        case 0xA:
            LaneGameTargetsUpdate(temp_a0);
            func_00230DE8();
            LaneGamePlayerUpdate();
            LaneGameRunnerAct();
            func_00231188();
            if ((*(s16 *)0x24989A > 0) && (temp_v0 = (u16) *(s16 *)0x24989A - 1, *(s16 *)0x24989A = temp_v0, ((temp_v0 << 0x10) == 0))) {
                *(s16 *)0x24989A = 0x1E;
                *(u16 *)0x249898 -= 1;
            }
            if ((s16) *(u16 *)0x249898 == 0) {
                SndPlay(SndAlloc(0xDBA), 0xDBA);
                *(s32 *)0x24989E = 0x96;
                (*(s32 *)((u8 *)&gLaneGameState - 0x4728)) = 0x14;
            }
            if (((s16) *(u16 *)0x249898 < 4) && (*(s16 *)0x24989A == 0x1E)) {
                SndPlay(SndAlloc(0xDB9), 0xDB9);
            }
            goto block_43;
        case 0x14:
            LaneGameQuadDraw(&D_0023BA28);
            ChrObjSetFlagsMiniGameDraw((*(s32 *)((u8 *)((*(void **)0x2498A4)) + 0x24)), 0x1000, 0);
            if ((*(s32 *)0x24989E == 0) || ((*(s32 *)((u8 *)(gFieldPad) + 0x10)) & 2)) {
                FldMoveCmdGlobalAdd12(0x1E, (void *)0x3F800000);
                var_v1 = 0x1E;
                var_v0_2 = 0x15;
                goto block_42;
            }
            goto block_43;
        case 0x15:
            var_v0_3 = *(s32 *)0x24989E;
            if (var_v0_3 == 0) {
                (*(s32 *)((u8 *)&gLaneGameState - 0x4728)) = 0x16;
                goto block_44;
            }
            goto block_45;
        case 0x16:
            temp_v1 = *(s32 *)0x2498A4;
            (*(s32 *)((u8 *)(temp_v1) + 0x8)) = (u16) ((*(s32 *)((u8 *)(temp_v1) + 0x8)) & 0xFFBF);
            ChrObjSetFlagsMiniGameDraw((*(s32 *)((u8 *)(temp_v1) + 0x24)), 0x1000, 1);
            ChrObjSetMotionNumberMiniGameDraw((*(s32 *)((u8 *)((*(s32 *)0x2498A4)) + 0x24)), 0);
            temp_a3 = *(s32 *)0x2498A4;
            temp_a0_2 = (*(s32 *)((u8 *)(temp_a3) + 0x24));
            (*(s32 *)((u8 *)(temp_a0_2) + 0x8)) = (f32) (*(s32 *)((u8 *)&D_249888 - 0x6778));
            (*(s32 *)((u8 *)(temp_a3) + 0x20)) = (s32) *(s32 *)0x249894;
            (*(s32 *)((u8 *)&gLaneGameState - 0x4728)) = 0x17;
            (*(s32 *)((u8 *)(temp_a0_2) + 0xC)) = (f32) (*(s32 *)((u8 *)(&(D_249888)) + 0x4));
            (*(s32 *)((u8 *)(temp_a0_2) + 0x10)) = (f32) (*(s32 *)((u8 *)(&(D_249888)) + 0x8));
            goto block_43;
        case 0x17:
            (*(s32 *)((u8 *)&gLaneGameState - 0x4728)) = 0x18;
            goto block_43;
        case 0x18:
            (*(s32 *)((u8 *)&gLaneGameState - 0x4728)) = 0;
            CamLockSet(0, 0);
            CamLockSet(1, 0);
            temp_a3_2 = *((gLaneGameLevel * 2) + &gLaneGameGoalByLevel);
            (*(s32 *)((u8 *)(&(camField)) + 0x5C)) = 1.0f;
            gCamTiltEnabled = 1;
            (*(s32 *)((u8 *)(&(camField)) + 0x54)) = 0x16C1;
            if (*(s16 *)0x24989C >= temp_a3_2) {
                ScriptVarWrite(0, 0x12, 2, temp_a3_2);
                *(s16 *)0x249884 = 1;
            } else {
                ScriptVarWrite(0, 0x12, 1, temp_a3_2);
                *(s32 *)0x249884 = 0;
            }
            goto block_43;
        case 0x32:
            (*(s32 *)((u8 *)(&(D_2498B8)) + 0x18)) = -50.0f;
            (*(s32 *)((u8 *)(&(D_2498B8)) + 0x2C)) = -250.0f;
            (*(s32 *)((u8 *)(&(D_2498B8)) + 0x4)) = -150.0f;
            D_2498F8 = -1200;
            (*(s32 *)((u8 *)((*(s32 *)((u8 *)(&(D_2498F8)) + 0x4))) + 0x10)) = (f32) ((*(s32 *)((u8 *)(&(D_2498B8)) + 0x18)) + -1050.0f);
            (*(s32 *)((u8 *)((*(s32 *)((u8 *)(&(D_2498F8)) + 0x8))) + 0x10)) = (f32) ((*(s32 *)((u8 *)(&(D_2498B8)) + 0x2C)) + -1050.0f);
            FldMoveCmdGlobalAdd12(0x1E, (*(s32 *)((u8 *)(&(D_2498F8)) + 0x8)), &D_2498F8, 0);
            var_v1 = 0x4B;
            var_v0_2 = 0x33;
            goto block_42;
        case 0x33:
            var_v0_3 = *(s32 *)0x24989E;
            if (var_v0_3 == 0) {
                ScriptVarWrite(0, 0x13C, 1);
                (*(s32 *)((u8 *)&gLaneGameState - 0x4728)) = 0x34;
                goto block_43;
            }
            goto block_45;
        case 0x34:
            if (ScriptVarRead(0, 0x13C) == 2) {
                ChrObjSetMotionNumberMiniGameDraw((*(s32 *)((u8 *)((*(s32 *)0x2498A4)) + 0x24)), 3);
                (*(s32 *)((u8 *)((*(s32 *)0x2498A4)) + 0x20)) = -0x4000;
                (*(s32 *)((u8 *)&gLaneGameState - 0x4728)) = 0x35;
            }
            goto block_43;
        case 0x35:
            temp_v1_2 = (*(s32 *)((u8 *)((*(s32 *)0x2498A4)) + 0x24));
            temp_f0 = (*(s32 *)((u8 *)(temp_v1_2) + 0x8)) + 53.4f;
            (*(s32 *)((u8 *)(temp_v1_2) + 0x8)) = temp_f0;
            if (temp_f0 >= 4360.0f) {
                LaneGameTryCatch(temp_a0);
                (*(s32 *)((u8 *)((*(s32 *)0x2498A4)) + 0x20)) = 0x4000;
                (*(s32 *)((u8 *)&gLaneGameState - 0x4728)) = 0x36;
            }
            goto block_43;
        case 0x36:
            temp_a0_3 = (*(s32 *)((u8 *)((*(s32 *)0x2498A4)) + 0x24));
            temp_f0_2 = (*(s32 *)((u8 *)(temp_a0_3) + 0x8)) - 53.4f;
            (*(s32 *)((u8 *)(temp_a0_3) + 0x8)) = temp_f0_2;
            if (temp_f0_2 <= 4200.0f) {
                (*(s32 *)((u8 *)(temp_a0_3) + 0x8)) = 4200.0f;
                ChrObjSetMotionNumberMiniGameDraw(temp_a0_3, 1);
                (*(s32 *)((u8 *)((*(s32 *)0x2498A4)) + 0x20)) = -0x4000;
                (*(s32 *)((u8 *)&gLaneGameState - 0x4728)) = 0x37;
                *(s32 *)0x24989E = 0x1E;
            }
            goto block_43;
        case 0x6:
        case 0x37:
            var_v0_3 = *(s32 *)0x24989E;
            if (var_v0_3 == 0) {
                SndPlay(SndAlloc(0xDB8), 0xDB8);
                var_v1 = 0x1E;
                var_v0_2 = 7;
                goto block_42;
            }
            goto block_45;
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
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    ;
    ;
block_43:
block_44:
        var_v0_3 = *(s16 *)0x24989E;
block_45:
        if (var_v0_3 > 0) {
            *(s32 *)0x24989E = (s16) ((u16) *(s32 *)0x24989E - 1);
        }
        var_v0_4 = (u16) (*(s32 *)((u8 *)(&(gLaneGameState)) + 0x0)) - 0x32;
        if ((u32) ((u16) (*(s32 *)((u8 *)(&(gLaneGameState)) + 0x0)) - 5) < 0x11U) {
            LaneGameDrawScore();
            var_v0_4 = (u16) (*(s32 *)((u8 *)(&(gLaneGameState)) + 0x0)) - 0x32;
        }
        if (var_v0_4 < 6U) {
            LaneGameDrawScore();
        }
        var_v0 = (s32 *) *(s32 *)0x249884;
    }
    return (s16) var_v0;
}
