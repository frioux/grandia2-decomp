#include "common.h"

extern char D_003FBF50[];
extern void scePrintf(char *);
extern void thCnkLightSet(s32);
extern void thCnkDrawModel(s32, s32);
extern void njCnkStartMotion(s32);
extern void thCnkDrawMotionTree(s32, s32);

void njCnkEasyDrawShapeMotionLink(void) {
    scePrintf(D_003FBF50);
}

void njCnkEasyMultiDrawModel(s32 arg0) {
    thCnkLightSet(0x20);
    thCnkDrawModel(arg0, 0);
}

void njCnkEasyMultiDrawMotion(s32 arg0, s32 arg1) {
    njCnkStartMotion(arg1);
    thCnkLightSet(0x20);
    thCnkDrawMotionTree(arg0, 0);
}
