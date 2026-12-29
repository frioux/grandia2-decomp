#include "common.h"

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

#include "ninja.h"

typedef struct {
    f32 m[16];
} Matrix;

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
