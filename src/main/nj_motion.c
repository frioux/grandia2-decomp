/* Ninja motions: linking and drawing them. */
#include "common.h"
#include "ninja.h"

/* a whole matrix, for copying one */
typedef struct {
    NJS_MATRIX m;
} MatrixCopy;

extern void *memcpy(void *, const void *, u32);
extern s32 njMipmapAdjustValue;
extern void scePrintf(const char *format, ...);
extern f32 sqrtf(f32);

/* njMemCopyN copies n blocks of N bytes (SQ: 32) */
void njMemCopy(void *dst, const void *src, s32 n) {
    memcpy(dst, src, n);
}

void njMemCopy16(void *dst, const void *src, s32 n) {
    memcpy(dst, src, n << 4);
}

void njMemCopy2(void *dst, const void *src, s32 n) {
    memcpy(dst, src, n << 1);
}

void njMemCopy32(void *dst, const void *src, s32 n) {
    memcpy(dst, src, n << 5);
}

void njMemCopy4(void *dst, const void *src, s32 n) {
    memcpy(dst, src, n << 2);
}

void njMemCopy8(void *dst, const void *src, s32 n) {
    memcpy(dst, src, n << 3);
}

void njMemCopySQ(void *dst, const void *src, s32 n) {
    memcpy(dst, src, n << 5);
}

void njMipmapAdjust(s32 adjust) {
    njMipmapAdjustValue = adjust;
}

void njMirror(void) {
    scePrintf(STR_003FC8E0);
}

void njMotionRotateXYZ(void) {
    scePrintf(STR_003FC8F0);
}

void njMotionRotateZXY(void) {
    scePrintf(STR_003FC908);
}

void njMotionScale(void) {
    scePrintf(STR_003FC920);
}

void njMotionTransform(void) {
    scePrintf(STR_003FC930);
}

void njMotionTransformZXY(void) {
    scePrintf(STR_003FC948);
}

void njMotionTranslate(void) {
    scePrintf(STR_003FC960);
}

void njMultiLightMatrix(void) {
    scePrintf(STR_003FC978);
}

/* md = ms * md; md 0 is the current matrix */
void njMultiMatrix(NJS_MATRIX *md, NJS_MATRIX *ms) {
    MatrixCopy a;
    f32 *d;
    f32 *b = (f32 *)ms;

    if (md != 0) {
        a = *(MatrixCopy *)md;
        d = (f32 *)md;
    } else {
        a = *(MatrixCopy *)njCurrentMatrix;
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
    scePrintf(STR_003FC990);
}

/* the cross product, and its length */
f32 njOuterProduct(NJS_VECTOR *v1, NJS_VECTOR *v2, NJS_VECTOR *ov) {
    ov->x = v1->y * v2->z - v1->z * v2->y;
    ov->y = v1->z * v2->x - v1->x * v2->z;
    ov->z = v1->x * v2->y - v1->y * v2->x;
    return sqrtf(ov->x * ov->x + ov->y * ov->y + ov->z * ov->z);
}

void njOverhauserSpline(void) {
    scePrintf(STR_003FC9A0);
}

void njPitchCameraInterest(void) {
    scePrintf(STR_003FC9B8);
}

/* aims the camera from its position at a point, and finds its axes */
void njPointCameraInterest(NJS_CAMERA *camera, f32 px, f32 py, f32 pz) {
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
    x = px - camera->pos.x;
    y = py - camera->pos.y;
    z = pz - camera->pos.z;
    camera->vec.x = x;
    camera->vec.y = y;
    camera->vec.z = z;
    inverse = 1.0f / sqrtf(x * x + y * y + z * z);
    camera->vec.x *= inverse;
    camera->vec.y *= inverse;
    camera->vec.z *= inverse;
    flatSquare = camera->vec.x * camera->vec.x + camera->vec.z * camera->vec.z;
    flat = sqrtf(flatSquare);
    other = 1.0f / sqrtf(camera->vec.y * camera->vec.y + flatSquare);
    cosPitch = flat * other;
    sinPitch = -camera->vec.y * other;
    if (!(flatSquare > 0.000001f)) {
        sinYaw = 0.0f;
        cosYaw = 1.0f;
    }
    sinRoll = njSin(camera->roll);
    cosRoll = njCos(camera->roll);
    camera->side.x = ((sinYaw * sinPitch) * sinRoll) - (cosYaw * cosRoll);
    camera->side.y = (-cosPitch) * sinRoll;
    camera->side.z = (sinYaw * cosRoll) - ((cosYaw * sinPitch) * sinRoll);
    camera->up.x = (((-sinYaw) * sinPitch) * cosRoll) - (cosYaw * sinRoll);
    camera->up.y = cosPitch * cosRoll;
    camera->up.z = ((cosYaw * sinPitch) * cosRoll) + (sinYaw * sinRoll);
}
