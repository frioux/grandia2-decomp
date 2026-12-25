#include "common.h"

extern s32 D_0023A3F4;

void *func_00208180(s32 arg0) {
    s32 var_a1;
    s32 var_v0;
    void *var_v1;
    var_a1 = 0;
    var_v1 = D_0023A3F4 + 4;
    loop_1:
    var_a1 += 1;
    if ((*((u8 *) (((u8 *) var_v1) + 1))) != 0) {
        if ((*((u8 *) (((u8 *) var_v1) + 0))) == arg0) {
            return var_v1;
        }
        var_v0 = var_a1 < 0x10;
        goto block_5;
    }
    var_v0 = var_a1 < 0x10;
    block_5:
    var_v1 += 0x20;
    if (var_v0 == 0) {
        return 0;
    }
    goto loop_1;
}
