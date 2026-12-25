#include "common.h"

extern s32 func_00207490(s32);

s32 func_001DB8B0(s32 arg0) {
    return func_00207490(((arg0 * 3) + 5) * 4);
}

s32 func_001DB8D8(void) {
    return func_00207490(0x14);
}
