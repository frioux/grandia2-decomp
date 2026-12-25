#include "common.h"

extern s32 D_00238A68;

void func_001CEDF8(s32 arg0) {
    s32 temp_a1;
    temp_a1 = 1 << (arg0 >> 1);
    if ((1 & arg0) == 1) {
        D_00238A68 |= temp_a1;
        return;
    }
    D_00238A68 &= ~temp_a1;
}
