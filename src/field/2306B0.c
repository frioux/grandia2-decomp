#include "common.h"

typedef struct {
    u8 pad0[8];
    f32 x;
    u8 padC[4];
    f32 z;
} S2306B0Model;

typedef struct {
    u8 pad0[0x20];
    s32 angle;
    S2306B0Model *model;
} S2306B0Actor;

extern s16 gLaneGameStepCount;
extern S2306B0Actor *gLaneGameRunner;
extern s16 gLaneGameRunnerAction;
extern s16 gLaneGameLane;
extern s16 gLaneGameRunnerDelay;
extern void ChrObjSetMotionNumberMiniGameDraw(S2306B0Model *, s32);
extern s32 SndAlloc(s32);
extern void SndPlay(s32, s32);

void LaneGameRunnerAct(void) {
    S2306B0Model *model;
    s32 count;

    if (gLaneGameRunnerDelay > 0) {
        return;
    }
    switch (gLaneGameRunnerAction) {
    case 0:
        model = gLaneGameRunner->model;
        gLaneGameRunner->angle = -0x4000;
        model->x = 4200.0f;
        model->z = 1000.0f;
        ChrObjSetMotionNumberMiniGameDraw(model, 1);
        gLaneGameLane = 0;
        break;
    case 1:
        model = gLaneGameRunner->model;
        gLaneGameRunner->angle = -0x4000;
        model->x = 4200.0f;
        model->z = 650.0f;
        ChrObjSetMotionNumberMiniGameDraw(model, 1);
        gLaneGameLane = 1;
        break;
    case 2:
        model = gLaneGameRunner->model;
        gLaneGameRunner->angle = -0x4000;
        model->x = 4200.0f;
        model->z = 300.0f;
        ChrObjSetMotionNumberMiniGameDraw(model, 1);
        gLaneGameLane = 2;
        break;
    case 3:
        model = gLaneGameRunner->model;
        gLaneGameRunner->angle = 0;
        model->x = 4200.0f;
        model->z -= 50.0f;
        ChrObjSetMotionNumberMiniGameDraw(model, 3);
        gLaneGameLane = -1;
        gLaneGameStepCount++;
        break;
    case 4:
        model = gLaneGameRunner->model;
        gLaneGameRunner->angle = 0;
        model->x = 4200.0f;
        model->z -= 50.0f;
        ChrObjSetMotionNumberMiniGameDraw(model, 3);
        gLaneGameLane = -1;
        gLaneGameStepCount++;
        break;
    case 5:
        model = gLaneGameRunner->model;
        gLaneGameRunner->angle = 0x8000;
        model->x = 4200.0f;
        model->z += 50.0f;
        ChrObjSetMotionNumberMiniGameDraw(model, 3);
        gLaneGameLane = -1;
        gLaneGameStepCount++;
        break;
    case 6:
        model = gLaneGameRunner->model;
        gLaneGameRunner->angle = 0x8000;
        model->x = 4200.0f;
        model->z += 50.0f;
        ChrObjSetMotionNumberMiniGameDraw(model, 3);
        gLaneGameLane = -1;
        gLaneGameStepCount++;
        break;
    case 7:
    case 8:
    case 9:
        model = gLaneGameRunner->model;
        gLaneGameRunner->angle = -0x4000;
        model->x += 53.4f;
        ChrObjSetMotionNumberMiniGameDraw(model, 3);
        gLaneGameStepCount++;
        break;
    case 10:
    case 11:
    case 12:
        gLaneGameRunner->angle = -0x4000;
        gLaneGameRunner->model->x = 4360.0f;
        ChrObjSetMotionNumberMiniGameDraw(gLaneGameRunner->model, 1);
        break;
    case 13:
    case 14:
    case 15:
        model = gLaneGameRunner->model;
        gLaneGameRunner->angle = 0x4000;
        model->x -= 53.4f;
        ChrObjSetMotionNumberMiniGameDraw(model, 3);
        gLaneGameStepCount++;
        break;
    }
    if (gLaneGameStepCount >= 11) {
        gLaneGameStepCount = 0;
        SndPlay(SndAlloc(0xDB6), 0xDB6);
    }
}
