#include "common.h"

extern char D_003FC0C8[];
extern void scePrintf(char *);
extern void _cleanup(s32);
extern void func_00268540(s32, s32);

void func_00257B88(void) {
}

void njCnkSetUvScroll(void) {
    scePrintf(D_003FC0C8);
}

void njCnkSimpleDrawModel(s32 arg0) {
    _cleanup(0x1E);
    func_00268540(arg0, 0);
}
