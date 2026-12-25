#include "common.h"

extern char D_003FC0E0[];
extern void func_002A6A80(char *);
extern char D_003FC0F8[];
extern void func_0025CAF8(s32, f32);
extern void func_00266490(s32);
extern void func_00268700(s32, s32);

void njCnkSimpleDrawMotion(void) {
    func_002A6A80(D_003FC0E0);
}

void njCnkSimpleDrawMotionLink(void) {
    func_002A6A80(D_003FC0F8);
}

void func_00257BF0(s32 a) {
    func_0025CAF8(0, 0.0f);
    func_00266490(30);
    func_00268700(a, 0);
}
