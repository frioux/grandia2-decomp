/* Rotation of the current matrix. */
#include "common.h"
#include "ninja.h"

extern void scePrintf(char *);

void njRotateX(NJS_MATRIX *m, Angle ang);
void njRotateXYZ(NJS_MATRIX *m, Angle angx, Angle angy, Angle angz);
void njRotateY(NJS_MATRIX *m, Angle ang);
void njRotateZ(NJS_MATRIX *m, Angle ang);

void njRotateCameraPositionX(NJS_CAMERA *camera, Angle ang) {
    f32 y;
    f32 z;
    f32 s = njSin(ang);
    f32 c = njCos(ang);

    y = camera->pos.y;
    z = camera->pos.z;
    camera->pos.y = y * c - z * s;
    camera->pos.z = y * s + z * c;
}

void njRotateCameraPositionXYZ(void) {
    scePrintf(STR_003FCDB8);
}

void njRotateCameraPositionY(NJS_CAMERA *camera, Angle ang) {
    f32 x;
    f32 z;
    f32 s = njSin(ang);
    f32 c = njCos(ang);

    x = camera->pos.x;
    z = camera->pos.z;
    camera->pos.x = x * c + z * s;
    camera->pos.z = -(x * s) + z * c;
}

void njRotateCameraPositionZ(void) {
    scePrintf(STR_003FCDD8);
}

/* by three angles; lv 1 turns about Y, then X, then Z */
void njRotateEx(Angle *ang, s32 lv) {
    if (lv == 1) {
        njRotateY(0, ang[1]);
        njRotateX(0, ang[0]);
        njRotateZ(0, ang[2]);
        return;
    }
    njRotateXYZ(0, ang[0], ang[1], ang[2]);
}

void njRotateLightX(void) {
    scePrintf(STR_003FCDF8);
}

void njRotateLightXYZ(void) {
    scePrintf(STR_003FCE08);
}

void njRotateLightY(void) {
    scePrintf(STR_003FCE20);
}

void njRotateLightZ(void) {
    scePrintf(STR_003FCE30);
}

void njRotateX(NJS_MATRIX *matrix, Angle ang) {
    f32 *m = (f32 *)matrix;
    f32 s = njSin(ang);
    f32 c = njCos(ang);

    if (m == 0) {
        m = njCurrentMatrix;
    }
    njTurnRowsWhole(m, 4, 8, s, c);
}

void njRotateXYZ(NJS_MATRIX *matrix, Angle x, Angle y, Angle z) {
    f32 *m = (f32 *)matrix;
    f32 s;

    if (m == 0) {
        m = njCurrentMatrix;
    }
    if (z) {
        s = njSin(z);
        njTurnRows(m, 0, 4, s, njCos(z));
    }
    if (y) {
        s = njSin(y);
        njTurnRowsY(m, s, njCos(y));
    }
    if (x) {
        s = njSin(x);
        njTurnRows(m, 4, 8, s, njCos(x));
    }
}

void njRotateY(NJS_MATRIX *matrix, Angle ang) {
    f32 *m = (f32 *)matrix;
    f32 s = njSin(ang);
    f32 c = njCos(ang);

    if (m == 0) {
        m = njCurrentMatrix;
    }
    njTurnRowsWholeY(m, s, c);
}

void njRotateZ(NJS_MATRIX *matrix, Angle ang) {
    f32 *m = (f32 *)matrix;
    f32 s = njSin(ang);
    f32 c = njCos(ang);

    if (m == 0) {
        m = njCurrentMatrix;
    }
    njTurnRowsWhole(m, 0, 4, s, c);
}

void njRotateZXY(void) {
    scePrintf(STR_003FCE40);
}

f32 njRoundOff(f32 v) {
    return (s32)v;
}
