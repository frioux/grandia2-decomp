#include "common.h"

extern char D_003FBE38[];
extern void scePrintf(char *);
extern char D_003FBE50[];
extern char D_003FBE70[];
extern char D_003FBE80[];
extern char D_003FBE90[];
extern char D_003FBEA0[];
extern void thCnkLightSet(s32);
extern void thCnkDrawModel(s32, s32);

void njCardinalSpline(void) {
    scePrintf(D_003FBE38);
}

void njChangeSystem(void) {
}

void njChangeTextureMemorySize(void) {
    scePrintf(D_003FBE50);
}

void njClearMatrix(void) {
    scePrintf(D_003FBE70);
}

void njClip2D(void) {
    scePrintf(D_003FBE80);
}

void njClipZ(void) {
    scePrintf(D_003FBE90);
}

void njCloseBinary(void) {
    scePrintf(D_003FBEA0);
}

void njCnkDrawModel(s32 arg0) {
    thCnkLightSet(0x1A);
    thCnkDrawModel(arg0, 0);
}
