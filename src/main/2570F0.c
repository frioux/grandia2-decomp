#include "common.h"

extern char D_003FBEB0[];
extern void func_002A6A80(char *);
extern char D_003FBEC8[];
extern char D_003FBEE0[];
extern char D_003FBEF8[];
extern char D_003FBF10[];
extern void func_00266490(s32);
extern void func_00268540(s32, s32);
extern void func_0025CAF8(s32);
extern void func_00268700(s32, s32);

void njCnkDrawMotion(void) {
    func_002A6A80(D_003FBEB0);
}

void njCnkDrawMotionLink(void) {
    func_002A6A80(D_003FBEC8);
}

void njCnkDrawObject(void) {
    func_002A6A80(D_003FBEE0);
}

void njCnkDrawShapeMotion(void) {
    func_002A6A80(D_003FBEF8);
}

void njCnkDrawShapeMotionLink(void) {
    func_002A6A80(D_003FBF10);
}

void func_00257140(s32 arg0) {
    func_00266490(0x16);
    func_00268540(arg0, 0);
}

void func_00257170(s32 arg0, s32 arg1) {
    func_0025CAF8(arg1);
    func_00266490(0x16);
    func_00268700(arg0, 0);
}
