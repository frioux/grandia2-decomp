#include "common.h"

void func_0015F418(f32 *arg0) {
    f32 *var_a0;
    f32 *var_v0;
    f32 temp_f0;
    s32 var_v1;

    var_a0 = arg0;
    var_v1 = 0xF;
    var_v0 = **(f32 ***)0x10200C;
    do {
        temp_f0 = *var_a0;
        var_v1 -= 1;
        var_a0 += 1;
        *var_v0 = temp_f0;
        var_v0 += 1;
    } while (var_v1 >= 0);
}
