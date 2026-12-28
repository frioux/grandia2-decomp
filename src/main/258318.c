#include "common.h"

extern char D_003FC388[];
extern void scePrintf(char *);
extern char D_003FC3A0[];
extern s32 njDrawFlags;

void njDrawPolygon3D(void) {
    scePrintf(D_003FC388);
}

void njDrawPolygon3DEx(void) {
    scePrintf(D_003FC3A0);
}

void njDrawPolygon3DExEnd(void) {
    njDrawFlags &= 0xFFFFFFEF;
}
