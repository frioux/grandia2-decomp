#include "common.h"

s32 func_002730A8(u32 arg0) {
    s32 temp_a0;

    temp_a0 = (arg0 >> 0x10) & 0x7F00;
    if ((temp_a0 == 0x500) || (temp_a0 == 0x600) || (temp_a0 == 0x700) || (temp_a0 == 0x800)) {
        return 1;
    }
    return 0;
}
