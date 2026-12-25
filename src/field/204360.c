#include "common.h"

extern s32 D_002395B4;

s32 func_00204360(s32 arg0) {
    return D_002395B4 + (arg0 * 0x5C);
}

s32 func_00204378(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;
    s32 var_v0;

    temp_v0 = (*(s32 (**)())0x100244)();
    var_v0 = -1;
    if (temp_v0 > 0) {
        var_v0 = (*(s32 (**)(s32, s32, s32, s32))0x100260)(arg0, arg1, arg2, temp_v0);
    }
    return var_v0;
}
