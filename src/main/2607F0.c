#include "common.h"

extern u32 D_002E70D8;
extern s32 *D_00820BA0;
extern s32 D_00820BA4;

s32 func_002607F0(void) {
    return 0x20000 - ((u32) D_002E70D8 >> 4);
}

void func_00260808(void) {
    *D_00820BA0 = D_00820BA4 | 0x51000000;
}
