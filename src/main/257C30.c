#include "common.h"

extern char D_003FC118[];
extern void scePrintf(char *);
extern char D_003FC138[];
extern void _cleanup(s32);
extern void func_00268540(s32, s32);

void njCnkSimpleDrawShapeMotion(void) {
    scePrintf(D_003FC118);
}

void njCnkSimpleDrawShapeMotionLink(void) {
    scePrintf(D_003FC138);
}

void njCnkSimpleMultiDrawModel(s32 arg0) {
    _cleanup(0x22);
    func_00268540(arg0, 0);
}
