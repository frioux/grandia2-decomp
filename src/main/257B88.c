#include "common.h"

extern char D_003FC0C8[];
extern void func_002A6A80(char *);
extern void func_00266490(s32);
extern void func_00268540(s32, s32);

void func_00257B88(void) {
}

void njCnkSetUvScroll(void) {
    func_002A6A80(D_003FC0C8);
}

void func_00257BA0(s32 arg0) {
    func_00266490(0x1E);
    func_00268540(arg0, 0);
}
