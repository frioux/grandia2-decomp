#include "common.h"

extern u8 *D_00236E28;

s32 func_00192360(s32 arg0) {
    u32 temp_a0;

    temp_a0 = arg0 & 0xFFFF;
    return ((s32) *(D_00236E28 + (temp_a0 >> 3)) >> (~temp_a0 & 7)) & 1;
}
