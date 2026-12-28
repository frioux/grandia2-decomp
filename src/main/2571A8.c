#include "common.h"

extern char D_003FBF30[];
extern void scePrintf(char *);
extern void func_0025CAF8(s32, f32);
extern void _cleanup(s32);
extern void func_00268700(s32, s32);

void njCnkEasyDrawMotionLink(void) {
    scePrintf(D_003FBF30);
}

void njCnkEasyDrawObject(s32 a) {
    func_0025CAF8(0, 0.0f);
    _cleanup(22);
    func_00268700(a, 0);
}
