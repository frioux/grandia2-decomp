#include "common.h"

extern s32 D_246650;

void func_0018E548(void) {
    s8 *var_v0;
    s32 var_v1;
    var_v0 = &D_246650;
    var_v1 = 0xC7;
    var_v0 = var_v0 - -0xC7;
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 -= 1;
    }
    while (var_v1 >= 0);
}
