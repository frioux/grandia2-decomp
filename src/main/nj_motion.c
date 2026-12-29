/* Ninja motions: linking and drawing them. */
#include "common.h"
#include "ninja.h"

typedef struct {
    f32 m[16];
} Matrix;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 roll;
    u8 unk1C[0xC];
    f32 m[6];
} Camera;

extern void *memcpy(void *, const void *, u32);
extern s32 njMipmapAdjustValue;
extern char D_003FC8E0[];
extern void scePrintf(char *);
extern char D_003FC8F0[];
extern char D_003FC908[];
extern char D_003FC920[];
extern char D_003FC930[];
extern char D_003FC948[];
extern char D_003FC960[];
extern char D_003FC978[];
extern char D_003FC990[];
extern f32 sqrtf(f32);
extern char D_003FC9A0[];
extern char D_003FC9B8[];

void njMemCopy(void *d, void *s, u32 n) {
    memcpy(d, s, n);
}

void njMemCopy16(void *d, void *s, s32 n) {
    memcpy(d, s, n << 4);
}

void njMemCopy2(void *d, void *s, s32 n) {
    memcpy(d, s, n << 1);
}

void njMemCopy32(void *d, void *s, s32 n) {
    memcpy(d, s, n << 5);
}

void njMemCopy4(void *d, void *s, s32 n) {
    memcpy(d, s, n << 2);
}

void njMemCopy8(void *d, void *s, s32 n) {
    memcpy(d, s, n << 3);
}

void njMemCopySQ(void *d, void *s, s32 n) {
    memcpy(d, s, n << 5);
}

void njMipmapAdjust(s32 value) {
    njMipmapAdjustValue = value;
}

void njMirror(void) {
    scePrintf(D_003FC8E0);
}

void njMotionRotateXYZ(void) {
    scePrintf(D_003FC8F0);
}

void njMotionRotateZXY(void) {
    scePrintf(D_003FC908);
}

void njMotionScale(void) {
    scePrintf(D_003FC920);
}

void njMotionTransform(void) {
    scePrintf(D_003FC930);
}

void njMotionTransformZXY(void) {
    scePrintf(D_003FC948);
}

void njMotionTranslate(void) {
    scePrintf(D_003FC960);
}

void njMultiLightMatrix(void) {
    scePrintf(D_003FC978);
}

void njMultiMatrix(f32 *m, f32 *b) {
    Matrix a;
    f32 *d;

    if (m != 0) {
        a = *(Matrix *)m;
        d = m;
    } else {
        a = *(Matrix *)njCurrentMatrix;
        d = njCurrentMatrix;
    }
    d[0] = b[0] * a.m[0] + b[1] * a.m[4] + b[2] * a.m[8] + b[3] * a.m[12];
    d[1] = b[0] * a.m[1] + b[1] * a.m[5] + b[2] * a.m[9] + b[3] * a.m[13];
    d[2] = b[0] * a.m[2] + b[1] * a.m[6] + b[2] * a.m[10] + b[3] * a.m[14];
    d[3] = b[0] * a.m[3] + b[1] * a.m[7] + b[2] * a.m[11] + b[3] * a.m[15];
    d[4] = b[4] * a.m[0] + b[5] * a.m[4] + b[6] * a.m[8] + b[7] * a.m[12];
    d[5] = b[4] * a.m[1] + b[5] * a.m[5] + b[6] * a.m[9] + b[7] * a.m[13];
    d[6] = b[4] * a.m[2] + b[5] * a.m[6] + b[6] * a.m[10] + b[7] * a.m[14];
    d[7] = b[4] * a.m[3] + b[5] * a.m[7] + b[6] * a.m[11] + b[7] * a.m[15];
    d[8] = b[8] * a.m[0] + b[9] * a.m[4] + b[10] * a.m[8] + b[11] * a.m[12];
    d[9] = b[8] * a.m[1] + b[9] * a.m[5] + b[10] * a.m[9] + b[11] * a.m[13];
    d[10] = b[8] * a.m[2] + b[9] * a.m[6] + b[10] * a.m[10] + b[11] * a.m[14];
    d[11] = b[8] * a.m[3] + b[9] * a.m[7] + b[10] * a.m[11] + b[11] * a.m[15];
    d[12] = b[12] * a.m[0] + b[13] * a.m[4] + b[14] * a.m[8] + b[15] * a.m[12];
    d[13] = b[12] * a.m[1] + b[13] * a.m[5] + b[14] * a.m[9] + b[15] * a.m[13];
    d[14] = b[12] * a.m[2] + b[13] * a.m[6] + b[14] * a.m[10] + b[15] * a.m[14];
    d[15] = b[12] * a.m[3] + b[13] * a.m[7] + b[14] * a.m[11] + b[15] * a.m[15];
}

void njOpenBinary(void) {
    scePrintf(D_003FC990);
}

f32 njOuterProduct(f32 *a, f32 *b, f32 *out) {
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
    return sqrtf(out[0] * out[0] + out[1] * out[1] + out[2] * out[2]);
}

void njOverhauserSpline(void) {
    scePrintf(D_003FC9A0);
}

void njPitchCameraInterest(void) {
    scePrintf(D_003FC9B8);
}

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
