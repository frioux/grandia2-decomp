#include "common.h"

s32 func_0015F938(s32 arg0, s32 arg1) {
    s32 var_a0;

    var_a0 = arg0;
    if ((var_a0 >> (arg1 - 1)) & 1) {
        var_a0 |= -1 << arg1;
    }
    return var_a0;
}

u32 func_0015F960(s32 arg0) {
    return (u32) (arg0 + 0x8000) >> 0x10;
}
