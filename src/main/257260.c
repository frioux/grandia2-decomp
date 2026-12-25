#include "common.h"

extern char D_003FBF50[];
extern void func_002A6A80(char *);
extern void func_00266490(s32);
extern void func_00268540(s32, s32);
extern void func_0025CAF8(s32);
extern void func_00268700(s32, s32);

void njCnkEasyDrawShapeMotionLink(void) {
    func_002A6A80(D_003FBF50);
}

void func_00257270(s32 arg0) {
    func_00266490(0x20);
    func_00268540(arg0, 0);
}

void func_002572A0(s32 arg0, s32 arg1) {
    func_0025CAF8(arg1);
    func_00266490(0x20);
    func_00268700(arg0, 0);
}
