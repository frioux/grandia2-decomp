#include "common.h"

extern s16 *D_002378B4;

void func_001B7F60(void) {
    s16 *var_v0;
    s32 var_v1;

    var_v1 = 0x4AF;
    var_v0 = D_002378B4;
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 += 1;
    } while (var_v1 >= 0);
}
