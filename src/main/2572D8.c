#include "common.h"

extern char D_003FBF70[];
extern void scePrintf(char *);
extern void func_0025CAF8(s32, f32);
extern void _cleanup(s32);
extern void _exit(s32);

void njCnkEasyMultiDrawMotionLink(void) {
    scePrintf(D_003FBF70);
}

void njCnkEasyMultiDrawObject(s32 a) {
    func_0025CAF8(0, 0.0f);
    _cleanup(32);
    _exit(a);
}
