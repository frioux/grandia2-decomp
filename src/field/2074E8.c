#include "common.h"

extern u16 D_00236CC0;

s32 func_002074E8(void) {
    if (D_00236CC0 == 0xFFFF) {
        return 0;
    }
    return (D_00236CC0 & 0xF000) != 0xE000;
}
