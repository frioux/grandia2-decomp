#include "common.h"

void func_00251AA0(s32 *arg0, s32 arg1, s32 arg2) {
    s32 *var_a0;
    s32 var_a2;

    var_a0 = arg0;
    var_a2 = arg2;
    if (var_a2 > 0) {
        do {
            *var_a0 = arg1;
            var_a2 -= 1;
            var_a0 += 1;
        } while (var_a2 != 0);
    }
}
