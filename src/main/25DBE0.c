#include "common.h"

extern char D_003FD1F8[];
extern void scePrintf(char *);
extern s32 thPolygonSortEnabled;
extern void thCnkLightSet(s32);
extern void thCnkDrawModel(s32, s32);
extern void njCnkStartMotion(s32, f32);
extern void thCnkDrawMotionTree(s32, s32);

void njYawCameraInterest(void) {
    scePrintf(D_003FD1F8);
}

void thSetPolygonSortEnabled(s32 value) {
    thPolygonSortEnabled = value;
}

void njCnkGaMultiDrawModel(s32 arg0) {
    thCnkLightSet(0x18);
    thCnkDrawModel(arg0, 0);
}

void njCnkGaMultiDrawObject(s32 a) {
    njCnkStartMotion(0, 0.0f);
    thCnkLightSet(24);
    thCnkDrawMotionTree(a, 0);
}
