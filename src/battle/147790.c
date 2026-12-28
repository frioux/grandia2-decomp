#include "common.h"

typedef struct {
    u8 pad[0x34];
    f32 x;
    f32 y;
    f32 z;
    u8 pad40[0xC];
    s32 pitch;
    s32 yaw;
    s32 roll;
    f32 distance;
} CameraView;

typedef struct {
    s32 unk0;
    s32 timer;
    s32 state;
} CameraShot;

extern void CameraStart();

void func_00147790(CameraView *view, CameraShot *shot) {
    f32 t;

    switch (shot->state) {
    case 0:
        view->pitch = 0x3D80;
        view->yaw = 0x1900;
        view->roll = 0;
        view->distance = 1000.0f;
        view->x = 333.0f;
        view->y = 170.0f;
        view->z = -113.0f;
        shot->state++;
        shot->timer = 0;
    case 1:
        t = (f32)shot->timer;
        shot->timer++;
        view->x = t * -5.1041665f + 333.0f;
        view->z = t * 4.3125f - 113.0f;
        if (shot->timer >= 0x60) {
            shot->timer = 0;
            shot->state++;
        }
        break;
    case 2:
        if (shot->timer >= 0x18) {
            view->x -= -3.925f;
            view->z -= 7.525f;
        }
        t = (*(f32 (**)(s32))0x100598)(shot->timer << 9);
        //P
        view->distance += 6.25f;
        view->yaw = -(t * 17280.0f) + 23680.0f;
        view->pitch -= 22.0f;
        //E
        if (++shot->timer >= 0x40) {
            CameraStart(1, 0x40, 0, 0);
        }
        break;
    }
}
