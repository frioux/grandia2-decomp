/* score 3185: the disc does not put the third division in the branch delay slot. */
#include "common.h"
#pragma nobuiltin

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 roll;
    u8 pad1C[0xC];
    f32 m[6];
} Camera;

extern f32 sqrtf(f32);
extern f32 func_0025D528(s32);
extern f32 func_00257DD0(s32);

/* Aim the camera at a point and set up its side and up axes. */
void func_0025A9E0(Camera *c, f32 tx, f32 ty, f32 tz) {
    f32 flat;
    f32 flatSquare;
    f32 inverse;
    f32 cosPitch;
    f32 sinPitch;
    f32 cosYaw;
    f32 sinYaw;
    f32 sinRoll;
    f32 cosRoll;

    c->dx = tx - c->x;
    c->dy = ty - c->y;
    c->dz = tz - c->z;
    inverse = 1.0f / sqrtf(c->dx * c->dx + c->dy * c->dy + c->dz * c->dz);
    c->dx *= inverse;
    c->dy *= inverse;
    c->dz *= inverse;
    flatSquare = c->dx * c->dx + c->dz * c->dz;
    flat = sqrtf(flatSquare);
//{
    {
        f32 other = 1.0f / sqrtf(c->dy * c->dy + flatSquare);

        cosPitch = flat * other;
        sinPitch = -c->dy * other;
    }
//|
    {
        f32 other = sqrtf(c->dy * c->dy + flatSquare);

        cosPitch = flat / other;
        { u32 tmp_ = -c->dy / other; sinPitch = tmp_; }
    }
//|
    {
        f32 dy = c->dy;
        f32 other = 1.0f / sqrtf(dy * dy + flatSquare);

        cosPitch = flat * other;
        sinPitch = -c->dy * other;
    }
//|
    {
        f32 other = 1.0f / sqrtf(c->dy * c->dy + flatSquare);
        f32 up = -c->dy;

        cosPitch = flat * other;
        sinPitch = up * other;
    }
//|
    {
        f32 other = 1.0f / sqrtf(c->dy * c->dy + flatSquare);
        f32 down = -c->dy * other;

        sinPitch = down;
        cosPitch = flat * other;
    }
//}
    if (!(flatSquare > 0.000001f)) {
        sinYaw = 0.0f;
        cosYaw = 1.0f;
    }
    sinRoll = func_0025D528(c->roll);
    cosRoll = func_00257DD0(c->roll);
    c->m[0] = sinYaw * sinPitch * sinRoll - cosYaw * cosRoll;
    c->m[1] = -cosPitch * sinRoll;
    c->m[2] = sinYaw * cosRoll - cosYaw * sinPitch * sinRoll;
    c->m[3] = -sinYaw * sinPitch * cosRoll - cosYaw * sinRoll;
    c->m[4] = cosPitch * cosRoll;
    c->m[5] = cosYaw * sinPitch * cosRoll + sinYaw * sinRoll;
}
