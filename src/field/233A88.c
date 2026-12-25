#include "common.h"

extern s32 D_0023BAD0;

void func_00233A88(s32 arg0) {
    *(s32 *)((u8 *)(&(&D_0023BAD0)[D_0023BAD0]) + 4) = arg0;
    D_0023BAD0 += 1;
}
