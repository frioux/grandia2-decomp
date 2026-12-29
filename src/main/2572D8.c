#include "common.h"

extern char D_003FBF70[];
extern void scePrintf(char *);
extern void njCnkStartMotion(s32, f32);
extern void thCnkLightSet(s32);
extern void thCnkDrawObjectTree(s32);

void njCnkEasyMultiDrawMotionLink(void) {
    scePrintf(D_003FBF70);
}

void njCnkEasyMultiDrawObject(s32 a) {
    njCnkStartMotion(0, 0.0f);
    thCnkLightSet(32);
    thCnkDrawObjectTree(a);
}
