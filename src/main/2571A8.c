#include "common.h"

extern char D_003FBF30[];
extern void scePrintf(char *);
extern void njCnkStartMotion(s32, f32);
extern void thCnkLightSet(s32);
extern void thCnkDrawMotionTree(s32, s32);

void njCnkEasyDrawMotionLink(void) {
    scePrintf(D_003FBF30);
}

void njCnkEasyDrawObject(s32 a) {
    njCnkStartMotion(0, 0.0f);
    thCnkLightSet(22);
    thCnkDrawMotionTree(a, 0);
}
