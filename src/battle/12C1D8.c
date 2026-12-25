#include "common.h"

extern s32 D_16D958;
extern s32 D_16E958;

void func_0012C1D8(void) {
    s32 *var_v0;
    s32 *var_v0_2;
    s32 var_v1;
    s32 var_v1_2;

    var_v1 = 0x7F;
    var_v0 = &D_16D958;
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 += 8;
    } while (var_v1 >= 0);
    var_v1_2 = 0x1F;
    var_v0_2 = &D_16E958;
    do {
        *var_v0_2 = 0;
        var_v1_2 -= 1;
        var_v0_2 += 1;
    } while (var_v1_2 >= 0);
}
