#include "common.h"

extern char D_003FC368[];
extern void scePrintf(char *);
extern char D_003FC378[];
extern void __th_PolygonEntry(s32, s32, s32, s32, s32);
extern void njDrawPrimitive2D(s32, s32, s32, s32);

void njDrawPoint2D(void) {
    scePrintf(D_003FC368);
}

void njDrawPoint3D(void) {
    scePrintf(D_003FC378);
}

void njDrawPolygon(s32 a, s32 b, s32 c) {
    __th_PolygonEntry(0, 1, a, b, c != 0 ? 2 : 0);
}

void njDrawPolygon2D(s32 a, s32 b, s32 c) {
    s32 type = 3;

    if (!(c & 0x20)) {
        type = 0xC;
        c |= 2;
        c &= 0x7FFFFFFF;
    }
    njDrawPrimitive2D(type, a, b, c);
}
