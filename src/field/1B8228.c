#include "common.h"

extern void func_001B82E8(s32, s32, s32);

void func_001B8228(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 var_a0;
    s32 var_a1;
    s32 var_s0;
    s32 var_s0_2;
    if (arg0 == arg2) {
        var_s0 = arg1;
        if (arg3 >= var_s0) {
            do {
                var_a1 = var_s0;
                var_s0 += 1;
                func_001B82E8(arg0, var_a1, 0x11);
            }
            while (arg3 >= var_s0);
            var_a1 = var_s0;
        }
    } else {
        var_s0_2 = arg0;
        if (arg2 >= var_s0_2) {
            var_a0 = var_s0_2;
            do {
                var_s0_2 += 1;
                func_001B82E8(var_a0, arg1, 0x12);
                var_a0 = var_s0_2;
            }
            while (arg2 >= var_s0_2);
        }
    }
}
