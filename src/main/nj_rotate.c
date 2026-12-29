/* Rotation of the current matrix. */
#include "common.h"
#include "ninja.h"

extern char D_003FCDB8[];
extern void scePrintf(char *);
extern char D_003FCDD8[];
extern char D_003FCDF8[];
extern char D_003FCE08[];
extern char D_003FCE20[];
extern char D_003FCE30[];
extern char D_003FCE40[];

void njRotateX(f32 *m, s32 angle);
void njRotateXYZ(f32 *m, s32 x, s32 y, s32 z);
void njRotateY(f32 *m, s32 angle);
void njRotateZ(f32 *m, s32 angle);

void njRotateCameraPositionX(void *arg0, s32 arg1) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f2;
    temp_f20 = njSin(arg1);
    temp_f0 = njCos(arg1);
    temp_f2 = *((f32 *) (((u8 *) arg0) + 4));
    temp_f1 = *((f32 *) (((u8 *) arg0) + 8));
    *((f32 *) (((u8 *) arg0) + 4)) = (f32) ((temp_f2 * temp_f0) - (temp_f1 * temp_f20));
    *((f32 *) (((u8 *) arg0) + 8)) = (f32) ((temp_f2 * temp_f20) + (temp_f1 * temp_f0));
}

void njRotateCameraPositionXYZ(void) {
    scePrintf(D_003FCDB8);
}

void njRotateCameraPositionY(void *arg0, s32 arg1) {
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f3;

    temp_f20 = njSin(arg1);
    temp_f0 = njCos(arg1);
    temp_f3 = *(f32 *)((u8 *)(arg0) + 0);
    temp_f2 = *(f32 *)((u8 *)(arg0) + 8);
    *(f32 *)((u8 *)(arg0) + 0) = (f32) ((temp_f3 * temp_f0) + (temp_f2 * temp_f20));
    *(f32 *)((u8 *)(arg0) + 8) = (f32) (-(temp_f3 * temp_f20) + (temp_f2 * temp_f0));
}

void njRotateCameraPositionZ(void) {
    scePrintf(D_003FCDD8);
}

void njRotateEx(void *arg0, s32 arg1) {
    if (arg1 == 1) {
        njRotateY(0, *(s32 *)((u8 *)(arg0) + 4));
        njRotateX(0, *(s32 *)((u8 *)(arg0) + 0));
        njRotateZ(0, *(s32 *)((u8 *)(arg0) + 8));
        return;
    }
    njRotateXYZ(0, *(s32 *)((u8 *)(arg0) + 0), *(s32 *)((u8 *)(arg0) + 4), *(s32 *)((u8 *)(arg0) + 8));
}

void njRotateLightX(void) {
    scePrintf(D_003FCDF8);
}

void njRotateLightXYZ(void) {
    scePrintf(D_003FCE08);
}

void njRotateLightY(void) {
    scePrintf(D_003FCE20);
}

void njRotateLightZ(void) {
    scePrintf(D_003FCE30);
}

void njRotateX(f32 *m, s32 angle) {
    f32 s = njSin(angle);
    f32 c = njCos(angle);

    if (m == 0) {
        m = njCurrentMatrix;
    }
    njTurnRowsWhole(m, 4, 8, s, c);
}

void njRotateXYZ(f32 *m, s32 x, s32 y, s32 z) {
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

void njRotateY(f32 *m, s32 angle) {
    f32 s = njSin(angle);
    f32 c = njCos(angle);

    if (m == 0) {
        m = njCurrentMatrix;
    }
    njTurnRowsWholeY(m, s, c);
}

void njRotateZ(f32 *m, s32 angle) {
    f32 s = njSin(angle);
    f32 c = njCos(angle);

    if (m == 0) {
        m = njCurrentMatrix;
    }
    njTurnRowsWhole(m, 0, 4, s, c);
}

void njRotateZXY(void) {
    scePrintf(D_003FCE40);
}

f32 njRoundOff(f32 v) {
    return (s32)v;
}
