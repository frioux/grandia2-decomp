#include "common.h"

extern s32 D_00237970;

void func_001BD3C8(s32 arg0) {
    if (arg0 == 0) {
        D_00237970 |= 0x1000;
        return;
    }
    D_00237970 &= 0xFFF;
}
