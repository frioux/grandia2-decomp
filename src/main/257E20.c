#include "common.h"

extern char D_003FC2A8[];
extern void scePrintf(char *);
extern char D_003FC2B8[];
extern char D_003FC2C0[];
extern char D_003FC2D0[];
extern char D_003FC2E8[];
extern char D_003FC300[];

void njCosec(void) {
    scePrintf(D_003FC2A8);
}

void njCot(void) {
    scePrintf(D_003FC2B8);
}

void njCreateLight(void) {
    scePrintf(D_003FC2C0);
}

void njCubicBezierSpline(void) {
    scePrintf(D_003FC2D0);
}

void njDeleteAllLight(void) {
    scePrintf(D_003FC2E8);
}

void njDeleteLight(void) {
    scePrintf(D_003FC300);
}

extern f32 *njCurrentMatrix;

f32 func_00257E80(f32 *m) {
    f32 a;
    f32 b;
    f32 c;
    if (m == 0) {
        m = njCurrentMatrix;
    }
    a = ((((((m[5] * m[10]) * m[15]) + ((m[6] * m[11]) * m[13])) + ((m[7] * m[9]) * m[14])) - ((m[7] * m[10]) * m[13])) - ((m[6] * m[9]) * m[15])) - ((m[5] * m[11]) * m[14]);
    b = ((((((m[4] * m[10]) * m[15]) + ((m[6] * m[11]) * m[12])) + ((m[7] * m[8]) * m[14])) - ((m[7] * m[10]) * m[12])) - ((m[6] * m[8]) * m[15])) - ((m[4] * m[11]) * m[14]);
    c = ((((((m[4] * m[9]) * m[15]) + ((m[5] * m[11]) * m[12])) + ((m[7] * m[8]) * m[13])) - ((m[7] * m[9]) * m[12])) - ((m[5] * m[8]) * m[15])) - ((m[4] * m[11]) * m[13]);
    return (((m[0] * a) - (m[1] * b)) + (m[2] * c)) - (m[3] * (((((((m[4] * m[9]) * m[14]) + ((m[5] * m[10]) * m[12])) + ((m[6] * m[8]) * m[13])) - ((m[6] * m[9]) * m[12])) - ((m[5] * m[8]) * m[14])) - ((m[4] * m[10]) * m[13])));
}
