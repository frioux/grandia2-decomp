#include "common.h"

extern u16 D_00239DB8;
extern s32 gFieldPad;
extern void func_00213020(s32, u16 *);

void func_00212D90(void) {
    if (!(D_00239DB8 & 1)) {
        func_00213020(gFieldPad, &D_00239DB8);
    }
}
