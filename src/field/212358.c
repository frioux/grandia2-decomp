#include "common.h"
#include "field_camera.h"

typedef struct  {
    s32 unk0;
    f32 distance;
    f32 width;
} S239E28;
extern S239E28 gFieldDisplay;

void CamSetFov(FieldCamera *cam, f32 degrees) {
    f32 value;
    s32 angle;
    f32 width;
    f32 distance;
    if (degrees < 5.0) {
        degrees = 5.0f;
    } else
        if (degrees > 140.0) {
        degrees = 140.0f;
    }
    angle = (degrees * 65536.0) / 360.0;
    width = gFieldDisplay.width * 0.5f;
    distance = gFieldDisplay.distance;
    value = cam->dist;
    width *= ((f32 (*)(s32)) (*((s32 *) 0x100A60)))(0x4000 - (angle >> 1));
    cam->fov = angle;
    value = (value / distance) * width;
    gFieldDisplay.distance = width;
    cam->dist = value;
    ((void (*)(s32)) (*((s32 *) 0x1009EC)))(angle);
    ((void (*)(s32 *, s32)) (*((s32 *) 0x100960)))((s32 *) cam->eye, angle);
}
