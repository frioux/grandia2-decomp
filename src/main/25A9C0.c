#include "common.h"

extern char D_003FC9A0[];
extern void scePrintf(char *);
extern char D_003FC9B8[];

void njOverhauserSpline(void) {
    scePrintf(D_003FC9A0);
}

void njPitchCameraInterest(void) {
    scePrintf(D_003FC9B8);
}

#pragma cc 991111-01

typedef struct  {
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
extern f32 njSin(s32);
extern f32 njCos(s32);

void njPointCameraInterest(Camera *c, f32 tx, f32 ty, f32 tz) {
    f32 flat;
    f32 flatSquare;
    f32 inverse;
    f32 cosPitch;
    f32 sinPitch;
    f32 cosYaw;
    f32 sinYaw;
    f32 sinRoll;
    f32 cosRoll;
    f32 other;
    f32 x, y, z;
    x = tx - c->x;
    y = ty - c->y;
    z = tz - c->z;
    c->dx = x;
    c->dy = y;
    c->dz = z;
    inverse = 1.0f / sqrtf(x * x + y * y + z * z);
    c->dx *= inverse;
    c->dy *= inverse;
    c->dz *= inverse;
    flatSquare = c->dx * c->dx + c->dz * c->dz;
    flat = sqrtf(flatSquare);
    other = 1.0f / sqrtf(c->dy * c->dy + flatSquare);
    cosPitch = flat * other;
    sinPitch = -c->dy * other;
    if (!(flatSquare > 0.000001f)) {
        sinYaw = 0.0f;
        cosYaw = 1.0f;
    }
    sinRoll = njSin(c->roll);
    cosRoll = njCos(c->roll);
    c->m[0] = ((sinYaw * sinPitch) * sinRoll) - (cosYaw * cosRoll);
    c->m[1] = (-cosPitch) * sinRoll;
    c->m[2] = (sinYaw * cosRoll) - ((cosYaw * sinPitch) * sinRoll);
    c->m[3] = (((-sinYaw) * sinPitch) * cosRoll) - (cosYaw * sinRoll);
    c->m[4] = cosPitch * cosRoll;
    c->m[5] = ((cosYaw * sinPitch) * cosRoll) + (sinYaw * sinRoll);
}
