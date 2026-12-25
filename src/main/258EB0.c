#include "common.h"

extern s32 D_002E74F8;

void func_00258EB0(s32 arg0) {
    s32 temp_a1;
    s32 temp_v1;

    temp_v1 = D_002E74F8;
    temp_a1 = temp_v1 | 0x40;
    D_002E74F8 = temp_a1;
    if (arg0 == 1) {
        D_002E74F8 = temp_v1 | 0xC0;
        return;
    }
    D_002E74F8 = temp_a1 & 0xFFFFFF7F;
}
