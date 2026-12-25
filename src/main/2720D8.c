#include "common.h"

extern s32 D_DBB540;

void func_002720D8(void) {
    u32 *var_v0;
    unsigned int new_var;
    s32 var_v1;
    var_v0 = &D_DBB540;
    new_var = 0xFFFFFFFF;
    var_v1 = 0x12B;
    do {
        *var_v0 = new_var;
        var_v1 -= 1;
        var_v0 += 2;
    }
    while (var_v1 >= 0);
}
