#include "common.h"

extern char D_003FBF50[];
extern void scePrintf(char *);
extern void _cleanup(s32);
extern void func_00268540(s32, s32);
extern void func_0025CAF8(s32);
extern void func_00268700(s32, s32);

void njCnkEasyDrawShapeMotionLink(void) {
    scePrintf(D_003FBF50);
}

void njCnkEasyMultiDrawModel(s32 arg0) {
    _cleanup(0x20);
    func_00268540(arg0, 0);
}

void njCnkEasyMultiDrawMotion(s32 arg0, s32 arg1) {
    func_0025CAF8(arg1);
    _cleanup(0x20);
    func_00268700(arg0, 0);
}
