#include "common.h"

extern void func_00263FA0(s32);

void func_002658A0(s32 *arg0, s32 arg1) {
    s32 *var_s1;
    s32 temp_a0;
    s32 var_s0;

    if (arg1 > 0) {
        var_s1 = arg0;
        var_s0 = arg1;
        do {
            temp_a0 = *var_s1;
            var_s0 -= 1;
            var_s1 += 1;
            func_00263FA0(temp_a0);
        } while (var_s0 != 0);
    }
}
