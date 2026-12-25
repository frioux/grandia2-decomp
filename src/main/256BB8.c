#include "common.h"

extern s32 (*D_0040B844)();

void func_00256BB8(void) {
}

s32 func_00256BC0(void) {
    if (D_0040B844 != 0) {
        D_0040B844();
    }
    return 0;
}
