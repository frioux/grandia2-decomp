#include "common.h"

void func_001BEC60(s32 *arg0, s32 arg1, s32 arg2) {
    s32 *var_a0;
    s32 var_a1;

    var_a0 = arg0;
    var_a1 = arg1;
    if (var_a1 > 0) {
        do {
            *var_a0 = arg2;
            var_a1 -= 1;
            var_a0 += 1;
        } while (var_a1 > 0);
    }
}
