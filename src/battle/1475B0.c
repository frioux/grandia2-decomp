#include "common.h"
#pragma oldas

typedef struct {
    u8 pad[0x34];
    f32 x;
    f32 y;
    f32 z;
    f32 unk40;
    f32 length;
    f32 width;
    s32 pitch;
    s32 yaw;
    s32 roll;
} CameraView;

typedef struct {
    s32 flags;
    s32 timer;
    s32 state;
} CameraShot;

extern void CameraStart();

void BtlStartCamSurprised(CameraView *view, CameraShot *shot) {
    switch (shot->state) {
    case 0:
        shot->timer = 0;
        shot->flags |= 0x2000;
        view->roll = 0x8000;
        view->y = 40.0f;
        view->length = 640.0f;
        view->width = 1.0f;
        shot->state++;
        view->x = 0;
        view->z = 0;
        view->unk40 = 0;
    case 1:
        {
            f32 t = (f32)shot->timer;
            shot->timer++;
            view->length = t * 6.25f + 640.0f;
        }
        if (shot->timer >= 0x20) {
            shot->timer = 0;
            shot->state++;
        }
        break;
    case 2:
        view->length = (*(f32 (**)(s32))0x100A44)(shot->timer * 0xE3) * 1200.0f + 840.0f;
        view->width = shot->timer * 9.722222f + 1.0f;
        if (shot->timer < 0x49) {
            view->roll = (*(f32 (**)(s32))0x100598)(shot->timer * 0x1C7) * 16384.0f + 16384.0f;
        }
        if (++shot->timer >= 0xA0) {
            CameraStart(1, 0x40, 0, 0);
        }
        break;
    }
}
