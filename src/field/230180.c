#include "common.h"
#include "field_pad.h"

typedef struct {
    u8 pad0[8];
    f32 x;
    f32 y;
    f32 z;
} MiniBody;

typedef struct {
    u8 pad0[0x20];
    s32 yaw;
    MiniBody *body;
} MiniActor;

extern s16 D_0023BA78;
extern s16 D_002498B0;
extern MiniActor *D_002498A4;
extern f32 D_00249880;
extern s16 D_002498AC;
extern s16 D_002498A8;
extern s16 D_002498AE;

extern void ChrObjSetMotionNumberMiniGameDraw(MiniBody *, s32);
extern s32 func_00231588(void);

void func_00230180(void) {
    if (D_002498B0 > 0) {
        if (D_0023BA78 >= 0) {
            D_0023BA78 = -1;
            D_002498A4->body->z += 2.0f;
        } else {
            D_0023BA78 = 1;
            D_002498A4->body->z -= 2.0f;
        }
        D_002498A4->yaw = -0x4000;
        ChrObjSetMotionNumberMiniGameDraw(D_002498A4->body, 1);
        return;
    }
    if (D_0023BA78 == 0) {
        D_00249880 = D_002498A4->body->z;
    } else {
        D_0023BA78 = 0;
        D_002498A4->body->z = D_00249880;
    }
    if (D_002498AC > 0) {
        D_002498AC--;
    } else if (gFieldPad->pressed & 4) {
        D_002498AC = 5;
    }
    switch (D_002498A8) {
    case 0:
        if (D_002498AC > 0) {
            D_002498A8 = 7;
        } else if (gFieldPad->held & 0x80) {
            D_002498A8 = 3;
        }
        break;
    case 1:
        if (D_002498AC > 0) {
            D_002498A8 = 8;
        } else if (gFieldPad->held & 0x80) {
            D_002498A8 = 4;
        } else if (gFieldPad->held & 0x40) {
            D_002498A8 = 6;
        }
        break;
    case 2:
        if (D_002498AC > 0) {
            D_002498A8 = 9;
        } else if (gFieldPad->held & 0x40) {
            D_002498A8 = 5;
        }
        break;
    case 3:
        if (D_002498A4->body->z <= 650.0f) {
            if (gFieldPad->held & 0x80) {
                D_002498A8 = 4;
            } else {
                D_002498A8 = 1;
            }
        } else if (gFieldPad->held & 0x40) {
            D_002498A8 = 6;
        }
        break;
    case 4:
        if (D_002498A4->body->z <= 300.0f) {
            D_002498A8 = 2;
        } else if (gFieldPad->held & 0x40) {
            D_002498A8 = 5;
        }
        break;
    case 5:
        if (D_002498A4->body->z >= 650.0f) {
            if (gFieldPad->held & 0x40) {
                D_002498A8 = 6;
            } else {
                D_002498A8 = 1;
            }
        } else if (gFieldPad->held & 0x80) {
            D_002498A8 = 4;
        }
        break;
    case 6:
        if (D_002498A4->body->z >= 1000.0f) {
            D_002498A8 = 0;
        } else if (gFieldPad->held & 0x80) {
            D_002498A8 = 3;
        }
        break;
    case 7:
        if (D_002498A4->body->x >= 4360.0f) {
            if (func_00231588()) {
                D_002498A8 = 13;
            } else {
                D_002498AE = 10;
                D_002498A8 = 10;
            }
        }
        break;
    case 8:
        if (D_002498A4->body->x >= 4360.0f) {
            if (func_00231588()) {
                D_002498A8 = 14;
            } else {
                D_002498AE = 10;
                D_002498A8 = 11;
            }
        }
        break;
    case 9:
        if (D_002498A4->body->x >= 4360.0f) {
            if (func_00231588()) {
                D_002498A8 = 15;
            } else {
                D_002498AE = 10;
                D_002498A8 = 12;
            }
        }
        break;
    case 10:
        if (D_002498AE > 0) {
            D_002498AE--;
        } else {
            D_002498A8 = 13;
        }
        break;
    case 11:
        if (D_002498AE > 0) {
            D_002498AE--;
        } else {
            D_002498A8 = 14;
        }
        break;
    case 12:
        if (D_002498AE > 0) {
            D_002498AE--;
        } else {
            D_002498A8 = 15;
        }
        break;
    case 13:
        if (D_002498A4->body->x <= 4200.0f) {
            if (gFieldPad->held & 0x80) {
                D_002498A8 = 3;
            } else {
                D_002498A8 = 0;
            }
        }
        break;
    case 14:
        if (D_002498A4->body->x <= 4200.0f) {
            if (gFieldPad->held & 0x80) {
                D_002498A8 = 4;
            } else if (gFieldPad->held & 0x40) {
                D_002498A8 = 6;
            } else {
                D_002498A8 = 1;
            }
        }
        break;
    case 15:
        if (D_002498A4->body->x <= 4200.0f) {
            if (gFieldPad->held & 0x80) {
                D_002498A8 = 5;
            } else {
                D_002498A8 = 2;
            }
        }
        break;
    }
}
