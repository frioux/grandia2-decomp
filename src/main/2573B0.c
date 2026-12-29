#include "common.h"

extern char D_003FBFB8[];
extern void scePrintf(char *);
extern void njCnkStartMotion(s32, f32);
extern void thCnkLightSet(s32);
extern void thCnkDrawObjectTree(s32);

void njCnkModDrawModel(void) {
    scePrintf(D_003FBFB8);
}

void njCnkModDrawObject(s32 a) {
    njCnkStartMotion(0, 0.0f);
    thCnkLightSet(18);
    thCnkDrawObjectTree(a);
}
