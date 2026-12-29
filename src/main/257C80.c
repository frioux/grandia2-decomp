#include "common.h"

extern char D_003FC158[];
extern void scePrintf(char *);
extern char D_003FC178[];
extern void njCnkStartMotion(s32, f32);
extern void thCnkLightSet(s32);
extern void thCnkDrawObjectTree(s32);

void njCnkSimpleMultiDrawMotion(void) {
    scePrintf(D_003FC158);
}

void njCnkSimpleMultiDrawMotionLink(void) {
    scePrintf(D_003FC178);
}

void njCnkSimpleMultiDrawObject(s32 a) {
    njCnkStartMotion(0, 0.0f);
    thCnkLightSet(34);
    thCnkDrawObjectTree(a);
}
