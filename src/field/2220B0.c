#include "common.h"

extern s32 D_00249510;
extern s32 D_00249514;

void func_002220B0(void) {
    D_00249510 = 1;
    D_00249514 = 1;
}

void func_002220C8(void) {
    D_00249510 = 0;
}

s32 func_002220D8(void) {
    return D_00249510;
}
