#include "common.h"

extern s32 func_002615C8(s32, s32, s32);
extern s32 D_002E71A8;

s32 func_00261760(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_s0;
    volatile unsigned char new_var;
    ;
    var_s0 = 0;
    if (D_002E71A8 == 0) {
        return 0;
    }
    if (arg0 != 0) {
        var_s0 = func_002615C8(0x10, arg0, arg2);
    }
    if (arg1 != 0) {
        var_s0 |= func_002615C8(0x20, arg1, arg2) * 2;
    }
    return var_s0;
}
