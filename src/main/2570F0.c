#include "common.h"

extern char D_003FBEB0[];
extern void scePrintf(char *);
extern char D_003FBEC8[];
extern char D_003FBEE0[];
extern char D_003FBEF8[];
extern char D_003FBF10[];
extern void thCnkLightSet(s32);
extern void thCnkDrawModel(s32, s32);
extern void njCnkStartMotion(s32);
extern void thCnkDrawMotionTree(s32, s32);

void njCnkDrawMotion(void) {
    scePrintf(D_003FBEB0);
}

void njCnkDrawMotionLink(void) {
    scePrintf(D_003FBEC8);
}

void njCnkDrawObject(void) {
    scePrintf(D_003FBEE0);
}

void njCnkDrawShapeMotion(void) {
    scePrintf(D_003FBEF8);
}

void njCnkDrawShapeMotionLink(void) {
    scePrintf(D_003FBF10);
}

void njCnkEasyDrawModel(s32 arg0) {
    thCnkLightSet(0x16);
    thCnkDrawModel(arg0, 0);
}

void njCnkEasyDrawMotion(s32 arg0, s32 arg1) {
    njCnkStartMotion(arg1);
    thCnkLightSet(0x16);
    thCnkDrawMotionTree(arg0, 0);
}
