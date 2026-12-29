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
extern s16 gLaneGameRunnerDelay;
extern MiniActor *gLaneGameRunner;
extern f32 D_00249880;
extern s16 D_002498AC;
extern s16 gLaneGameRunnerAction;
extern s16 D_002498AE;

extern void ChrObjSetMotionNumberMiniGameDraw(MiniBody *, s32);
extern s32 LaneGameTryCatch(void);

void LaneGamePlayerUpdate(void) {
    if (gLaneGameRunnerDelay > 0) {
        if (D_0023BA78 >= 0) {
            D_0023BA78 = -1;
            gLaneGameRunner->body->z += 2.0f;
        } else {
            D_0023BA78 = 1;
            gLaneGameRunner->body->z -= 2.0f;
        }
        gLaneGameRunner->yaw = -0x4000;
        ChrObjSetMotionNumberMiniGameDraw(gLaneGameRunner->body, 1);
        return;
    }
    if (D_0023BA78 == 0) {
        D_00249880 = gLaneGameRunner->body->z;
    } else {
        D_0023BA78 = 0;
        gLaneGameRunner->body->z = D_00249880;
    }
    if (D_002498AC > 0) {
        D_002498AC--;
    } else if (gFieldPad->pressed & 4) {
        D_002498AC = 5;
    }
    switch (gLaneGameRunnerAction) {
    case 0:
        if (D_002498AC > 0) {
            gLaneGameRunnerAction = 7;
        } else if (gFieldPad->held & 0x80) {
            gLaneGameRunnerAction = 3;
        }
        break;
    case 1:
        if (D_002498AC > 0) {
            gLaneGameRunnerAction = 8;
        } else if (gFieldPad->held & 0x80) {
            gLaneGameRunnerAction = 4;
        } else if (gFieldPad->held & 0x40) {
            gLaneGameRunnerAction = 6;
        }
        break;
    case 2:
        if (D_002498AC > 0) {
            gLaneGameRunnerAction = 9;
        } else if (gFieldPad->held & 0x40) {
            gLaneGameRunnerAction = 5;
        }
        break;
    case 3:
        if (gLaneGameRunner->body->z <= 650.0f) {
            if (gFieldPad->held & 0x80) {
                gLaneGameRunnerAction = 4;
            } else {
                gLaneGameRunnerAction = 1;
            }
        } else if (gFieldPad->held & 0x40) {
            gLaneGameRunnerAction = 6;
        }
        break;
    case 4:
        if (gLaneGameRunner->body->z <= 300.0f) {
            gLaneGameRunnerAction = 2;
        } else if (gFieldPad->held & 0x40) {
            gLaneGameRunnerAction = 5;
        }
        break;
    case 5:
        if (gLaneGameRunner->body->z >= 650.0f) {
            if (gFieldPad->held & 0x40) {
                gLaneGameRunnerAction = 6;
            } else {
                gLaneGameRunnerAction = 1;
            }
        } else if (gFieldPad->held & 0x80) {
            gLaneGameRunnerAction = 4;
        }
        break;
    case 6:
        if (gLaneGameRunner->body->z >= 1000.0f) {
            gLaneGameRunnerAction = 0;
        } else if (gFieldPad->held & 0x80) {
            gLaneGameRunnerAction = 3;
        }
        break;
    case 7:
        if (gLaneGameRunner->body->x >= 4360.0f) {
            if (LaneGameTryCatch()) {
                gLaneGameRunnerAction = 13;
            } else {
                D_002498AE = 10;
                gLaneGameRunnerAction = 10;
            }
        }
        break;
    case 8:
        if (gLaneGameRunner->body->x >= 4360.0f) {
            if (LaneGameTryCatch()) {
                gLaneGameRunnerAction = 14;
            } else {
                D_002498AE = 10;
                gLaneGameRunnerAction = 11;
            }
        }
        break;
    case 9:
        if (gLaneGameRunner->body->x >= 4360.0f) {
            if (LaneGameTryCatch()) {
                gLaneGameRunnerAction = 15;
            } else {
                D_002498AE = 10;
                gLaneGameRunnerAction = 12;
            }
        }
        break;
    case 10:
        if (D_002498AE > 0) {
            D_002498AE--;
        } else {
            gLaneGameRunnerAction = 13;
        }
        break;
    case 11:
        if (D_002498AE > 0) {
            D_002498AE--;
        } else {
            gLaneGameRunnerAction = 14;
        }
        break;
    case 12:
        if (D_002498AE > 0) {
            D_002498AE--;
        } else {
            gLaneGameRunnerAction = 15;
        }
        break;
    case 13:
        if (gLaneGameRunner->body->x <= 4200.0f) {
            if (gFieldPad->held & 0x80) {
                gLaneGameRunnerAction = 3;
            } else {
                gLaneGameRunnerAction = 0;
            }
        }
        break;
    case 14:
        if (gLaneGameRunner->body->x <= 4200.0f) {
            if (gFieldPad->held & 0x80) {
                gLaneGameRunnerAction = 4;
            } else if (gFieldPad->held & 0x40) {
                gLaneGameRunnerAction = 6;
            } else {
                gLaneGameRunnerAction = 1;
            }
        }
        break;
    case 15:
        if (gLaneGameRunner->body->x <= 4200.0f) {
            if (gFieldPad->held & 0x80) {
                gLaneGameRunnerAction = 5;
            } else {
                gLaneGameRunnerAction = 2;
            }
        }
        break;
    }
}
