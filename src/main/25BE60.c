#include "ninja.h"

extern char D_003FCDF8[];
extern void scePrintf(char *);
extern char D_003FCE08[];
extern char D_003FCE20[];
extern char D_003FCE30[];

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
