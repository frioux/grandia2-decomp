#include "common.h"

extern s32 func_00256440(void);
extern void func_002772A8(void);
extern s32 func_00256458(void);
extern u32 D_002E70D4;
extern s32 func_002771C8(s32);
extern s32 D_002E6AF0;
extern void func_00277318(s32 *, s32 *);
extern void func_002559C0(s32, s32, s32);

void func_00256778(void) {
}

void func_00256780(void) {
    s32 a, b;

    if (func_00256440() != 0) {
        func_002772A8();
    }
    if (func_00256458() != 0) {
        D_002E6AF0 = func_002771C8(D_002E70D4 & 1);
    } else {
        D_002E6AF0 = 0;
    }
    if (func_00256440() != 0 && D_002E6AF0 != 0) {
        func_00277318(&a, &b);
        func_002559C0(D_002E6AF0, a, b);
    }
}
