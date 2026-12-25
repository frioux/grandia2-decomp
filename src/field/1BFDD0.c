#include "common.h"

extern s32 *D_0023848C;

void func_001BFDD0(void) {
    s32 *var_v0;
    s32 var_v1;

    var_v1 = 7;
    var_v0 = D_0023848C;
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 += 10;
    } while (var_v1 >= 0);
}
