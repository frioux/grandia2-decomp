#include "common.h"

extern char D_003FC0E0[];
extern void scePrintf(char *);
extern char D_003FC0F8[];
extern void njCnkStartMotion(s32, f32);
extern void thCnkLightSet(s32);
extern void thCnkDrawMotionTree(s32, s32);

void njCnkSimpleDrawMotion(void) {
    scePrintf(D_003FC0E0);
}

void njCnkSimpleDrawMotionLink(void) {
    scePrintf(D_003FC0F8);
}

void njCnkSimpleDrawObject(s32 a) {
    njCnkStartMotion(0, 0.0f);
    thCnkLightSet(30);
    thCnkDrawMotionTree(a, 0);
}
