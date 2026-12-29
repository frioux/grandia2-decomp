#include "common.h"

extern char D_003FC0C8[];
extern void scePrintf(char *);
extern void thCnkLightSet(s32);
extern void thCnkDrawModel(s32, s32);

void func_00257B88(void) {
}

void njCnkSetUvScroll(void) {
    scePrintf(D_003FC0C8);
}

void njCnkSimpleDrawModel(s32 arg0) {
    thCnkLightSet(0x1E);
    thCnkDrawModel(arg0, 0);
}
