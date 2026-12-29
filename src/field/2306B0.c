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

extern s16 D_002498A0;
extern S2306B0Actor *D_002498A4;
extern s16 D_002498A8;
extern s16 D_002498AA;
extern s16 D_002498B0;
extern void ChrObjSetMotionNumberMiniGameDraw(S2306B0Model *, s32);
extern s32 SndAlloc(s32);
extern void SndPlay(s32, s32);

void func_002306B0(void) {
    S2306B0Model *model;
    s32 count;

    if (D_002498B0 > 0) {
        return;
    }
    switch (D_002498A8) {
    case 0:
        model = D_002498A4->model;
        D_002498A4->angle = -0x4000;
        model->x = 4200.0f;
        model->z = 1000.0f;
        ChrObjSetMotionNumberMiniGameDraw(model, 1);
        D_002498AA = 0;
        break;
    case 1:
        model = D_002498A4->model;
        D_002498A4->angle = -0x4000;
        model->x = 4200.0f;
        model->z = 650.0f;
        ChrObjSetMotionNumberMiniGameDraw(model, 1);
        D_002498AA = 1;
        break;
    case 2:
        model = D_002498A4->model;
        D_002498A4->angle = -0x4000;
        model->x = 4200.0f;
        model->z = 300.0f;
        ChrObjSetMotionNumberMiniGameDraw(model, 1);
        D_002498AA = 2;
        break;
    case 3:
        model = D_002498A4->model;
        D_002498A4->angle = 0;
        model->x = 4200.0f;
        model->z -= 50.0f;
        ChrObjSetMotionNumberMiniGameDraw(model, 3);
        D_002498AA = -1;
        D_002498A0++;
        break;
    case 4:
        model = D_002498A4->model;
        D_002498A4->angle = 0;
        model->x = 4200.0f;
        model->z -= 50.0f;
        ChrObjSetMotionNumberMiniGameDraw(model, 3);
        D_002498AA = -1;
        D_002498A0++;
        break;
    case 5:
        model = D_002498A4->model;
        D_002498A4->angle = 0x8000;
        model->x = 4200.0f;
        model->z += 50.0f;
        ChrObjSetMotionNumberMiniGameDraw(model, 3);
        D_002498AA = -1;
        D_002498A0++;
        break;
    case 6:
        model = D_002498A4->model;
        D_002498A4->angle = 0x8000;
        model->x = 4200.0f;
        model->z += 50.0f;
        ChrObjSetMotionNumberMiniGameDraw(model, 3);
        D_002498AA = -1;
        D_002498A0++;
        break;
    case 7:
    case 8:
    case 9:
        model = D_002498A4->model;
        D_002498A4->angle = -0x4000;
        model->x += 53.4f;
        ChrObjSetMotionNumberMiniGameDraw(model, 3);
        D_002498A0++;
        break;
    case 10:
    case 11:
    case 12:
        D_002498A4->angle = -0x4000;
        D_002498A4->model->x = 4360.0f;
        ChrObjSetMotionNumberMiniGameDraw(D_002498A4->model, 1);
        break;
    case 13:
    case 14:
    case 15:
        model = D_002498A4->model;
        D_002498A4->angle = 0x4000;
        model->x -= 53.4f;
        ChrObjSetMotionNumberMiniGameDraw(model, 3);
        D_002498A0++;
        break;
    }
    if (D_002498A0 >= 11) {
        D_002498A0 = 0;
        SndPlay(SndAlloc(0xDB6), 0xDB6);
    }
}
