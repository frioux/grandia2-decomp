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

extern s16 D_0023B380;
extern s16 D_0023B382;
extern s16 D_0023B384;
extern s32 D_0023B390;
extern QuadDesc D_0023B398[];
extern s16 D_002497E0;
extern f32 D_002497E8[2][3];
extern s32 D_00249800[2];
extern s16 D_00249808;
extern s16 D_00249810[2];
extern f32 D_00249814;
extern s16 D_0024981C;
extern s16 D_0024981E;
extern s16 D_00249820;
extern s16 D_00249822;
extern s16 D_00249824;
extern s16 D_00249826;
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
extern void func_0022C058(MiniModel *, s32, s32);
extern void func_0022C9F0(void);
extern void func_0022CAC8(void);
extern void func_0022CC78(void);
extern void func_0022D520(void);
extern void func_0022D658(void);
extern void func_0022D960(void);
extern void func_0022DA78(void);
extern void func_0022DEC8(void);
extern void func_0022E060(void);

/* runs the arm wrestling, and says who won */
s32 func_0022C0E8(void) {
    MiniActor *member;
    f32 u;
    s32 i;
    s32 mask;

    switch (D_0023B380) {
    case 0:
        return;
    case 1:
        D_0023B380 = 2;
        break;
    case 2:
        D_00249824 = 0;
        D_0023B380 = 3;
        break;
    case 3:
        if (D_00249824 == 0) {
            D_0023B380 = 5;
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
        D_0023B380 = 10;
    case 10:
        func_0022D960();
        D_0023B380 = 11;
    case 11:
        GphWipeStart(2, 0, 1);
        D_00249824 = 30;
        D_0023B380 = 12;
        break;
    case 12:
        if (D_00249824 == 0) {
            if (D_0023B382 == 0) {
                ScriptVarWrite(0, 0x13C, 1);
                D_0023B380 = 50;
            } else {
                D_0023B380 = 13;
            }
        }
        break;
    case 13:
        D_00249824 = 60;
        D_0023B380 = 14;
    case 14:
        u = D_00249808 * 0.125;
        D_0023B398[6].u0 = u + 0.5;
        D_0023B398[6].u1 = u + 0.625;
        MiniGameQuadDraw(&D_0023B398[5]);
        MiniGameQuadDraw(&D_0023B398[6]);
        if (D_00249824 == 0) {
            D_0023B380 = 15;
        }
        break;
    case 15:
        D_00249826 = 30;
        D_0023B380 = 16;
    case 16:
        D_0023B398[8].u0 = 0.0f;
        D_0023B398[8].u1 = 0.5f;
        MiniGameQuadDraw(&D_0023B398[8]);
        FieldBarSlideDraw();
        if (D_00249826 == 0) {
            D_00249824 = 15;
            D_0023B380 = 17;
        }
        if (gFieldPad->held & 0x10000 && D_00249826 < 15) {
            D_00249822 = -D_00249826;
            D_0023B380 = 18;
        }
        break;
    case 17:
        D_00249822 = 15 - D_00249824;
        func_0022DEC8();
        if (D_00249824 == 0 || gFieldPad->held & 0x10000) {
            D_0023B380 = 18;
        }
        func_0022CAC8();
        func_0022CC78();
        break;
    case 18:
        func_0022DEC8();
        if (D_00249822 == 0) {
            SndPlay(SndAlloc(0xDC0), 0xDC0);
        }
        D_0023B380 = 19;
    case 19:
        func_0022C9F0();
        func_0022CAC8();
        func_0022CC78();
        D_00249820++;
        if (D_00249820 == 30) {
            D_00249820 = 0;
            D_0024981E++;
        }
        if (D_0024981E == 60) {
            D_0024981E = 0;
            D_0024981C++;
        }
        if (D_00249814 >= 300.0f) {
            if (D_0023B382 == 0) {
                D_00249810[0] = 2;
            } else {
                D_00249810[0]++;
            }
            D_0023B380 = 20;
        } else if (D_00249814 <= -300.0f) {
            D_00249810[1]++;
            D_0023B380 = 20;
        }
        break;
    case 20:
        D_0023B384 = 5;
        SndFree(D_0023B390);
        D_00249824 = 90;
        D_0023B380 = 21;
    case 21:
        if (D_00249814 >= 300.0f) {
            D_0023B398[7].u0 = 0.0f;
            D_0023B398[7].u1 = 0.5f;
        } else {
            D_0023B398[7].u0 = 0.5f;
            D_0023B398[7].u1 = 1.0f;
        }
        MiniGameQuadDraw(&D_0023B398[7]);
        if (D_00249810[0] < 2 && D_00249810[1] < 2) {
            if (D_00249824 == 0 || gFieldPad->pressed & 2) {
                D_00249808++;
                GphWipeStart(2, 0, 0);
                D_00249824 = 30;
                D_0023B380 = 22;
            }
        } else if (D_00249824 == 0 || gFieldPad->pressed & 2) {
            D_0023B380 = 30;
        }
        break;
    case 22:
        if (D_00249824 == 0) {
            D_0023B380 = 10;
        }
        break;
    case 30:
        GphWipeStart(2, 0, 0);
        D_00249824 = 30;
        D_0023B380 = 31;
        break;
    case 31:
        if (D_00249824 == 0) {
            D_0023B380 = 32;
        }
        break;
    case 32:
        mask = ~0x40;
        D_00249868->flags &= mask;
        ChrObjSetMotionNumberMiniGame(D_00249868->model, 1);
        func_0022C058(D_00249868->model, 0x1000, 1);
        D_0024986C->flags &= mask;
        ChrObjSetMotionNumberMiniGame(D_0024986C->model, 1);
        func_0022C058(D_0024986C->model, 0x1000, 1);
        for (i = 0; i < 3; i++) {
            D_00249868->model->pos[i] = D_002497E8[0][i];
            D_0024986C->model->pos[i] = D_002497E8[1][i];
        }
        D_00249868->angle = D_00249800[0];
        D_0024986C->angle = D_00249800[1];
        if (D_0023B382 != 0) {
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
        D_0023B380 = 33;
        break;
    case 33:
        D_0023B380 = 34;
        break;
    case 34:
        D_0023B380 = 0;
        CamLockSet(0, 0);
        CamLockSet(1, 0);
        camField.pitch = 0xCCC;
        camField.zoom = 1.0f;
        if (D_00249810[0] > D_00249810[1]) {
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
            D_0023B380 = 15;
        }
        break;
    }
    if (D_00249824 > 0) {
        D_00249824--;
    }
    if (D_00249828 > 0) {
        D_00249828--;
        D_0023B398[8].u0 = 0.5f;
        D_0023B398[8].u1 = 1.0f;
        MiniGameQuadDraw(&D_0023B398[8]);
    }
    if (D_00249826 > 0) {
        D_00249826--;
        if (D_00249826 == 0) {
            D_00249828 = 30;
            D_0023B384 = 1;
            SndPlay(D_0023B390, 0x6C2);
            SndSetVolume(D_0023B390, 0xF5, 0x64);
        }
    }
    if ((D_0023B380 >= 10 && D_0023B380 < 30) || D_0023B380 == 50) {
        func_0022D520();
        func_0022D658();
        func_0022E060();
    }
    return D_002497E0;
}
