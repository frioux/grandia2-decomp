#include "common.h"

extern s32 D_16CC30;

void func_00118650(void) {
    s32 *var_v0;
    s32 var_v1;

    var_v1 = 0xB;
    var_v0 = &D_16CC30;
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 += 1;
    } while (var_v1 >= 0);
}
