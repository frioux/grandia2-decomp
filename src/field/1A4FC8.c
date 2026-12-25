#include "common.h"

extern void func_001A4BB0(s32, s32, s32, s32);

void func_001A4FC8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 var_a1;
    s32 var_s0;
    var_s0 = 0;
    var_a1 = arg1 * 6;
    do {
        var_a1 = var_s0 + (arg1 * 6);
        func_001A4BB0(arg0, var_a1, arg2 + var_s0, arg3);
        var_s0 += 1;
    }
    while (var_s0 < 6);
}
