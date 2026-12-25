#include "common.h"

extern char D_003FC158[];
extern void func_002A6A80(char *);
extern char D_003FC178[];
extern void func_0025CAF8(s32, f32);
extern void func_00266490(s32);
extern void func_00268560(s32);

void njCnkSimpleMultiDrawMotion(void) {
    func_002A6A80(D_003FC158);
}

void njCnkSimpleMultiDrawMotionLink(void) {
    func_002A6A80(D_003FC178);
}

void func_00257CA0(s32 a) {
    func_0025CAF8(0, 0.0f);
    func_00266490(34);
    func_00268560(a);
}
