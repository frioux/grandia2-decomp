#include "common.h"
#include "field_pad.h"
#include "field_camera.h"

typedef struct {
    u8 pad0[8];
    f32 pos[3];
} MiniModel;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x16];
    s32 angle;
    MiniModel *model;
} MiniActor;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[2];
    MiniModel *model;
    u8 pad10[0x14];
    s32 angle;
} MiniObject;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    f32 h;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
    s32 color;
} QuadDesc;

extern s16 gMiniGameState;
extern s16 gMiniGameLevel;
extern s16 gMiniGameSoundCount;
extern s32 D_0023B390;
extern QuadDesc gMiniGameQuads[];
extern s16 D_002497E0;
extern f32 D_002497E8[2][3];
extern s32 D_00249800[2];
extern s16 D_00249808;
extern s16 gMiniGameWins[2];
extern f32 gMiniGameArm;
extern s16 D_0024981C;
extern s16 D_0024981E;
extern s16 D_00249820;
extern s16 D_00249822;
extern s16 gMiniGameTimer;
extern s16 gFieldBarSlideFrame;
extern s16 D_00249828;
extern s16 D_0024982A;
extern MiniActor *D_00249868;
extern MiniObject *D_0024986C;

extern s32 GphWipeStart(s32, s32, s32);
extern void ScriptVarWrite(s32, s32, s32);
extern s32 ScriptVarRead(s32, s32);
extern s32 SndAlloc(s32);
extern void SndFree(s32);
extern void SndPlay(s32, s32);
extern void SndSetVolume(s32, s32, s32);
extern MiniActor *PartyMemberGet(s32);
extern MiniActor *PartyGetMemberById(s32);
extern void MiniGameQuadDraw(QuadDesc *);
extern void FieldBarSlideDraw(void);
extern void ChrObjSetMotionNumberMiniGame(MiniModel *, s32);
extern void ChrObjSetFlagsMiniGame(MiniModel *, s32, s32);
extern void MiniGamePlayerUpdate(void);
extern void MiniGameRivalUpdate(void);
extern void MiniGamePullUpdate(void);
extern void MiniGameDrawMarks(void);
extern void func_0022D658(void);
extern void func_0022D960(void);
extern void func_0022DA78(void);
extern void MiniGameSetScales(void);
extern void MiniGameSoundUpdate(void);

/* runs the arm wrestling, and says who won */
s32 MiniGameUpdate(void) {
    MiniActor *member;
    f32 u;
    s32 i;
    s32 mask;

    switch (gMiniGameState) {
    case 0:
        return;
    case 1:
        gMiniGameState = 2;
        break;
    case 2:
        gMiniGameTimer = 0;
        gMiniGameState = 3;
        break;
    case 3:
        if (gMiniGameTimer == 0) {
            gMiniGameState = 5;
        }
        break;
    case 5:
        func_0022DA78();
        CamLockSet(0, 1);
        CamLockSet(1, 1);
        camField.lookAt[0] = 0.0f;
        camField.lookAt[1] = 100.0f;
        camField.lookAt[2] = 0.0f;
        camField.pitch = 0x71C;
        camField.yaw = 0x4000;
        camField.zoom = 1.55f;
        gMiniGameState = 10;
    case 10:
        func_0022D960();
        gMiniGameState = 11;
    case 11:
        GphWipeStart(2, 0, 1);
        gMiniGameTimer = 30;
        gMiniGameState = 12;
        break;
    case 12:
        if (gMiniGameTimer == 0) {
            if (gMiniGameLevel == 0) {
                ScriptVarWrite(0, 0x13C, 1);
                gMiniGameState = 50;
            } else {
                gMiniGameState = 13;
            }
        }
        break;
    case 13:
        gMiniGameTimer = 60;
        gMiniGameState = 14;
    case 14:
        u = D_00249808 * 0.125;
        gMiniGameQuads[6].u0 = u + 0.5;
        gMiniGameQuads[6].u1 = u + 0.625;
        MiniGameQuadDraw(&gMiniGameQuads[5]);
        MiniGameQuadDraw(&gMiniGameQuads[6]);
        if (gMiniGameTimer == 0) {
            gMiniGameState = 15;
        }
        break;
    case 15:
        gFieldBarSlideFrame = 30;
        gMiniGameState = 16;
    case 16:
        gMiniGameQuads[8].u0 = 0.0f;
        gMiniGameQuads[8].u1 = 0.5f;
        MiniGameQuadDraw(&gMiniGameQuads[8]);
        FieldBarSlideDraw();
        if (gFieldBarSlideFrame == 0) {
            gMiniGameTimer = 15;
            gMiniGameState = 17;
        }
        if (gFieldPad->held & 0x10000 && gFieldBarSlideFrame < 15) {
            D_00249822 = -gFieldBarSlideFrame;
            gMiniGameState = 18;
        }
        break;
    case 17:
        D_00249822 = 15 - gMiniGameTimer;
        MiniGameSetScales();
        if (gMiniGameTimer == 0 || gFieldPad->held & 0x10000) {
            gMiniGameState = 18;
        }
        MiniGameRivalUpdate();
        MiniGamePullUpdate();
        break;
    case 18:
        MiniGameSetScales();
        if (D_00249822 == 0) {
            SndPlay(SndAlloc(0xDC0), 0xDC0);
        }
        gMiniGameState = 19;
    case 19:
        MiniGamePlayerUpdate();
        MiniGameRivalUpdate();
        MiniGamePullUpdate();
        D_00249820++;
        if (D_00249820 == 30) {
            D_00249820 = 0;
            D_0024981E++;
        }
        if (D_0024981E == 60) {
            D_0024981E = 0;
            D_0024981C++;
        }
        if (gMiniGameArm >= 300.0f) {
            if (gMiniGameLevel == 0) {
                gMiniGameWins[0] = 2;
            } else {
                gMiniGameWins[0]++;
            }
            gMiniGameState = 20;
        } else if (gMiniGameArm <= -300.0f) {
            gMiniGameWins[1]++;
            gMiniGameState = 20;
        }
        break;
    case 20:
        gMiniGameSoundCount = 5;
        SndFree(D_0023B390);
        gMiniGameTimer = 90;
        gMiniGameState = 21;
    case 21:
        if (gMiniGameArm >= 300.0f) {
            gMiniGameQuads[7].u0 = 0.0f;
            gMiniGameQuads[7].u1 = 0.5f;
        } else {
            gMiniGameQuads[7].u0 = 0.5f;
            gMiniGameQuads[7].u1 = 1.0f;
        }
        MiniGameQuadDraw(&gMiniGameQuads[7]);
        if (gMiniGameWins[0] < 2 && gMiniGameWins[1] < 2) {
            if (gMiniGameTimer == 0 || gFieldPad->pressed & 2) {
                D_00249808++;
                GphWipeStart(2, 0, 0);
                gMiniGameTimer = 30;
                gMiniGameState = 22;
            }
        } else if (gMiniGameTimer == 0 || gFieldPad->pressed & 2) {
            gMiniGameState = 30;
        }
        break;
    case 22:
        if (gMiniGameTimer == 0) {
            gMiniGameState = 10;
        }
        break;
    case 30:
        GphWipeStart(2, 0, 0);
        gMiniGameTimer = 30;
        gMiniGameState = 31;
        break;
    case 31:
        if (gMiniGameTimer == 0) {
            gMiniGameState = 32;
        }
        break;
    case 32:
        mask = ~0x40;
        D_00249868->flags &= mask;
        ChrObjSetMotionNumberMiniGame(D_00249868->model, 1);
        ChrObjSetFlagsMiniGame(D_00249868->model, 0x1000, 1);
        D_0024986C->flags &= mask;
        ChrObjSetMotionNumberMiniGame(D_0024986C->model, 1);
        ChrObjSetFlagsMiniGame(D_0024986C->model, 0x1000, 1);
        for (i = 0; i < 3; i++) {
            D_00249868->model->pos[i] = D_002497E8[0][i];
            D_0024986C->model->pos[i] = D_002497E8[1][i];
        }
        D_00249868->angle = D_00249800[0];
        D_0024986C->angle = D_00249800[1];
        if (gMiniGameLevel != 0) {
            for (i = 1; i < 4; i++) {
                member = PartyMemberGet(i);
                if (member != NULL) {
                    member->flags |= 1;
                }
            }
        }
        member = PartyGetMemberById(9);
        if (member != NULL) {
            member->flags |= 1;
        }
        SndFree(D_0023B390);
        gMiniGameState = 33;
        break;
    case 33:
        gMiniGameState = 34;
        break;
    case 34:
        gMiniGameState = 0;
        CamLockSet(0, 0);
        CamLockSet(1, 0);
        camField.pitch = 0xCCC;
        camField.zoom = 1.0f;
        if (gMiniGameWins[0] > gMiniGameWins[1]) {
            ScriptVarWrite(0, 0x12, 2);
            D_002497E0 = 1;
        } else {
            ScriptVarWrite(0, 0x12, 1);
            D_002497E0 = 0;
        }
        break;
    case 50:
        if (ScriptVarRead(0, 0x13C) == 2) {
            D_0024982A = 600;
            gMiniGameState = 15;
        }
        break;
    }
    if (gMiniGameTimer > 0) {
        gMiniGameTimer--;
    }
    if (D_00249828 > 0) {
        D_00249828--;
        gMiniGameQuads[8].u0 = 0.5f;
        gMiniGameQuads[8].u1 = 1.0f;
        MiniGameQuadDraw(&gMiniGameQuads[8]);
    }
    if (gFieldBarSlideFrame > 0) {
        gFieldBarSlideFrame--;
        if (gFieldBarSlideFrame == 0) {
            D_00249828 = 30;
            gMiniGameSoundCount = 1;
            SndPlay(D_0023B390, 0x6C2);
            SndSetVolume(D_0023B390, 0xF5, 0x64);
        }
    }
    if ((gMiniGameState >= 10 && gMiniGameState < 30) || gMiniGameState == 50) {
        MiniGameDrawMarks();
        func_0022D658();
        MiniGameSoundUpdate();
    }
    return D_002497E0;
}
