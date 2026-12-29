#include "common.h"
#include "field_pad.h"
#include "field_camera.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 pad0[8];
    Vec pos;
} MiniBody;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x16];
    s32 yaw;
    MiniBody *body;
} MiniActor;

typedef struct {
    s32 flags;
    f32 x;
    f32 target;
    f32 speed;
    s16 wait;
} S2498B8;

typedef struct {
    u8 pad0[0x10];
    f32 x;
} S2498F8;

extern s16 D_0023B8D8;
extern s16 D_0023B8DA;
extern s16 D_0023B8E0[];
extern s32 D_0023BA00[];
extern s32 D_0023BA28[];
extern s8 D_002397FE;
extern s16 D_00249884;
extern Vec D_00249888;
extern s32 D_00249894;
extern s16 D_00249898;
extern s16 D_0024989A;
extern s16 D_0024989C;
extern s16 D_0024989E;
extern MiniActor *D_002498A4;
extern S2498B8 D_002498B8[3];
extern S2498F8 *D_002498F8[3];

extern void FldMoveCmdGlobalAdd11(s32, s32);
extern s32 FldMoveCmdGlobalAdd12(s32, f32);
extern void ScriptVarWrite(s32, s32, s32);
extern s32 ScriptVarRead(s32, s32);
extern s32 SndAlloc(s32);
extern s32 SndPlay(s32, s32);
extern void ChrObjSetMotionNumberMiniGameDraw(MiniBody *, s32);
extern void func_0022F930(MiniBody *, s32, s32);
extern void func_00230180(void);
extern void func_002306B0(void);
extern void func_00230A30(void);
extern void func_00230DE8(void);
extern void func_00231188(void);
extern void func_00231190(void);
extern void func_00231228(void);
extern s32 func_00231588(void);
extern void func_00231650(s32 *);

/* runs the mini game, and says how it ended */
s32 func_0022FB20(void) {
    Vec unused;

    switch (D_0023B8D8) {
    case 0:
        return;
    case 1:
        D_0023B8D8 = 2;
        break;
    case 2:
        FldMoveCmdGlobalAdd11(0, 0);
        D_0024989E = 0;
        D_0023B8D8 = 3;
        break;
    case 3:
        if (D_0024989E == 0) {
            D_0023B8D8 = 4;
        }
        break;
    case 4:
        func_00231228();
        CamLockSet(0, 1);
        CamLockSet(1, 1);
        D_002397FE = 0;
        camField.lookAt[0] = 4500.0f;
        camField.lookAt[1] = 80.0f;
        camField.lookAt[2] = 640.0f;
        camField.pitch = 0xB60;
        camField.yaw = 0x4000;
        camField.zoom = 0.88f;
        if (D_0023B8DA == 0) {
            D_0023B8D8 = 50;
        } else {
            D_0023B8D8 = 5;
        }
        break;
    case 5:
        FldMoveCmdGlobalAdd12(30, 0.0f);
        D_0024989E = 45;
        D_0023B8D8 = 6;
        break;
    case 7:
        func_00231650(D_0023BA00);
        if (D_0024989E == 0) {
            D_0023B8D8 = 10;
        }
        break;
    case 10:
        func_00230A30();
        func_00230DE8();
        func_00230180();
        func_002306B0();
        func_00231188();
        if (D_0024989A > 0) {
            D_0024989A--;
            if (D_0024989A == 0) {
                D_0024989A = 30;
                D_00249898--;
            }
        }
        if (D_00249898 == 0) {
            SndPlay(SndAlloc(0xDBA), 0xDBA);
            D_0024989E = 150;
            D_0023B8D8 = 20;
        }
        if (D_00249898 < 4 && D_0024989A == 30) {
            SndPlay(SndAlloc(0xDB9), 0xDB9);
        }
        break;
    case 20:
        func_00231650(D_0023BA28);
        func_0022F930(D_002498A4->body, 0x1000, 0);
        if (D_0024989E == 0 || gFieldPad->pressed & 2) {
            FldMoveCmdGlobalAdd12(30, 1.0f);
            D_0024989E = 30;
            D_0023B8D8 = 21;
        }
        break;
    case 21:
        if (D_0024989E == 0) {
            D_0023B8D8 = 22;
        }
        break;
    case 22:
        D_002498A4->flags &= ~0x40;
        func_0022F930(D_002498A4->body, 0x1000, 1);
        ChrObjSetMotionNumberMiniGameDraw(D_002498A4->body, 0);
        D_002498A4->body->pos.x = D_00249888.x;
        D_002498A4->body->pos.y = D_00249888.y;
        D_002498A4->body->pos.z = D_00249888.z;
        D_002498A4->yaw = D_00249894;
        D_0023B8D8 = 23;
        break;
    case 23:
        D_0023B8D8 = 24;
        break;
    case 24:
        D_0023B8D8 = 0;
        CamLockSet(0, 0);
        CamLockSet(1, 0);
        camField.pitch = 0x16C1;
        D_002397FE = 1;
        camField.zoom = 1.0f;
        if (D_0024989C >= D_0023B8E0[D_0023B8DA]) {
            ScriptVarWrite(0, 0x12, 2);
            D_00249884 = 1;
        } else {
            ScriptVarWrite(0, 0x12, 1);
            D_00249884 = 0;
        }
        break;
    case 50:
        D_002498B8[0].x = -150.0f;
        D_002498B8[1].x = -50.0f;
        D_002498B8[2].x = -250.0f;
        D_002498F8[0]->x = D_002498B8[0].x + -1050.0f;
        D_002498F8[1]->x = D_002498B8[1].x + -1050.0f;
        D_002498F8[2]->x = D_002498B8[2].x + -1050.0f;
        FldMoveCmdGlobalAdd12(30, 0.0f);
        D_0024989E = 75;
        D_0023B8D8 = 51;
        break;
    case 51:
        if (D_0024989E == 0) {
            ScriptVarWrite(0, 0x13C, 1);
            D_0023B8D8 = 52;
        }
        break;
    case 52:
        if (ScriptVarRead(0, 0x13C) == 2) {
            ChrObjSetMotionNumberMiniGameDraw(D_002498A4->body, 3);
            D_002498A4->yaw = -0x4000;
            D_0023B8D8 = 53;
        }
        break;
    case 53:
        D_002498A4->body->pos.x += 53.4f;
        if (D_002498A4->body->pos.x >= 4360.0f) {
            func_00231588();
            D_002498A4->yaw = 0x4000;
            D_0023B8D8 = 54;
        }
        break;
    case 54:
        D_002498A4->body->pos.x -= 53.4f;
        if (D_002498A4->body->pos.x <= 4200.0f) {
            D_002498A4->body->pos.x = 4200.0f;
            ChrObjSetMotionNumberMiniGameDraw(D_002498A4->body, 1);
            D_002498A4->yaw = -0x4000;
            D_0024989E = 30;
            D_0023B8D8 = 55;
        }
        break;
    case 6:
    case 55:
        if (D_0024989E == 0) {
            SndPlay(SndAlloc(0xDB8), 0xDB8);
            D_0024989E = 30;
            D_0023B8D8 = 7;
        }
        break;
    }
    if (D_0024989E > 0) {
        D_0024989E--;
    }
    if (D_0023B8D8 >= 5 && D_0023B8D8 < 22) {
        func_00231190();
    }
    if (D_0023B8D8 >= 50 && D_0023B8D8 < 56) {
        func_00231190();
    }
    return D_00249884;
}
