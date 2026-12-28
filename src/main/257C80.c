#include "common.h"

extern char D_003FC158[];
extern void scePrintf(char *);
extern char D_003FC178[];
extern void func_0025CAF8(s32, f32);
extern void _cleanup(s32);
extern void _exit(s32);

void njCnkSimpleMultiDrawMotion(void) {
    scePrintf(D_003FC158);
}

void njCnkSimpleMultiDrawMotionLink(void) {
    scePrintf(D_003FC178);
}

void njCnkSimpleMultiDrawObject(s32 a) {
    func_0025CAF8(0, 0.0f);
    _cleanup(34);
    _exit(a);
}
