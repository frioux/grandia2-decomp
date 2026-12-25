#include "common.h"

extern s32 func_0018E178(s32);
extern s32 D_00236C48;

s32 func_0018D9D8(s32 arg0) {
    s32 var_s0;
    s32 var_v0;

    if (arg0 == 0) {
        return D_00236C48;
    }
    var_s0 = 0;
    var_v0 = D_00236C48;
loop_3:
    if (var_v0 != 0) {
        var_s0 += 1;
        var_v0 = func_0018E178(var_v0);
        if (var_s0 != arg0) {
            goto loop_3;
        }
    }
    return var_v0;
}
