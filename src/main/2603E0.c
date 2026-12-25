#include "common.h"

extern s32 D_00820B98;
extern u32 *D_00820BA8;

void func_002603E0(void) {
    *D_00820BA8++ = 0x14000000;
    D_00820B98 = 0;
}
