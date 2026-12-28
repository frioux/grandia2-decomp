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

void func_0025BEA0(f32 *m, s32 angle) {
    f32 s = func_0025D528(angle);
    f32 c = func_00257DD0(angle);

    if (m == 0) {
        m = D_002E6BA0;
    }
    njTurnRowsWhole(m, 4, 8, s, c);
}

void func_0025BF98(f32 *m, s32 x, s32 y, s32 z) {
    f32 s;

    if (m == 0) {
        m = D_002E6BA0;
    }
    if (z) {
        s = func_0025D528(z);
        njTurnRows(m, 0, 4, s, func_00257DD0(z));
    }
    if (y) {
        s = func_0025D528(y);
        njTurnRowsY(m, s, func_00257DD0(y));
    }
    if (x) {
        s = func_0025D528(x);
        njTurnRows(m, 4, 8, s, func_00257DD0(x));
    }
}
