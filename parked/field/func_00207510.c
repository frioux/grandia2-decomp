/* score 135 - the kind lands in a0 on the disc */
#include "common.h"

extern u16 D_00236CC0;

s32 func_00207510(void) {
    u16 value = D_00236CC0;
    s32 kind;
    if (value == 0xFFFF) {
        return 0;
    }
    kind = value & 0xF000;
    return kind != 0xE000 && kind != 0xF000;
}
