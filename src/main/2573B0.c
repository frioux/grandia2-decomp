#include "common.h"

extern char D_003FBFB8[];
extern void scePrintf(char *);
extern void func_0025CAF8(s32, f32);
extern void _cleanup(s32);
extern void _exit(s32);

void njCnkModDrawModel(void) {
    scePrintf(D_003FBFB8);
}

void njCnkModDrawObject(s32 a) {
    func_0025CAF8(0, 0.0f);
    _cleanup(18);
    _exit(a);
}
