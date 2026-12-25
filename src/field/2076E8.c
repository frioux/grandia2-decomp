#include "common.h"

extern s32 D_0023A358;
extern s32 D_002480C0;

void func_002076E8(void) {
    s32 var_a0;
    s8 *var_v0;

    var_a0 = 0x1F;
    var_v0 = D_0023A358 + 0x614;
    do {
        *var_v0 = 0;
        var_a0 -= 1;
        var_v0 += 1;
    } while (var_a0 >= 0);
}

void func_00207720(void) {
    s32 var_a0;
    s8 *var_v0;

    var_a0 = 7;
    var_v0 = D_0023A358 + 0x634;
    do {
        *var_v0 = 0;
        var_a0 -= 1;
        var_v0 += 1;
    } while (var_a0 >= 0);
}

s32 func_00207758(void) {
    return D_002480C0;
}
