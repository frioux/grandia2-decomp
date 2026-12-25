#include "common.h"

extern char D_003FC118[];
extern void func_002A6A80(char *);
extern char D_003FC138[];
extern void func_00266490(s32);
extern void func_00268540(s32, s32);

void njCnkSimpleDrawShapeMotion(void) {
    func_002A6A80(D_003FC118);
}

void njCnkSimpleDrawShapeMotionLink(void) {
    func_002A6A80(D_003FC138);
}

void func_00257C50(s32 arg0) {
    func_00266490(0x22);
    func_00268540(arg0, 0);
}
