#include "common.h"

extern char D_003FC118[];
extern void scePrintf(char *);
extern char D_003FC138[];
extern void thCnkLightSet(s32);
extern void thCnkDrawModel(s32, s32);

void njCnkSimpleDrawShapeMotion(void) {
    scePrintf(D_003FC118);
}

void njCnkSimpleDrawShapeMotionLink(void) {
    scePrintf(D_003FC138);
}

void njCnkSimpleMultiDrawModel(s32 arg0) {
    thCnkLightSet(0x22);
    thCnkDrawModel(arg0, 0);
}
