#include "common.h"

typedef struct  {
    s32 unk0;
    f32 distance;
    f32 width;
} S239E28;
typedef struct  {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0x18];
    s32 angle;
    u8 pad24[0x2C];
    f32 unk50;
} S212358;
extern S239E28 D_00239E28;

void func_00212358(S212358 *cam, f32 degrees) {
    s32 angle;
    f32 width;
//P
    f32 distance;
    f32 value;
//E
    f32 result;
    if (degrees < 5.0) {
        degrees = 5.0f;
    } else
        if (degrees > 140.0) {
        degrees = 140.0f;
    }
    angle = (degrees * 65536.0) / 360.0;
//P
    width = D_00239E28.width * 0.5f;
    distance = D_00239E28.distance;
    value = cam->unk50;
//E
    width *= ((f32 (*)(s32)) (*((s32 *) 0x100A60)))(0x4000 - (angle >> 1));
    cam->angle = angle;
    D_00239E28.distance = width;
//{
    cam->unk50 = (value / distance) * width;
//|
    cam->unk50 = width * (value / distance);
//|
    value /= distance;
    value *= width;
    cam->unk50 = value;
//}
    ((void (*)(s32)) (*((s32 *) 0x1009EC)))(angle);
    ((void (*)(s32 *, s32)) (*((s32 *) 0x100960)))(&cam->unk4, angle);
}
