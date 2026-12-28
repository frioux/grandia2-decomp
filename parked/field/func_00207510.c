/* score 645 - 1 instructions fewer than the disc, so the shape of the code differs */
#include "common.h"

extern u16 D_00236CC0;

s32 func_00207510(void) {
    u16 value = D_00236CC0;
    s32 kind;

    if (value == 0xFFFF) {
        return 0;
    }
    kind = value & 0xF000;
    if (kind == 0xE000) {
        return 0;
    }
    return kind != 0xF000;
}
