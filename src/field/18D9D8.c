#include "common.h"

extern s32 CamScriptNextCommand(s32);
extern s32 D_00236C48;
extern s16 D_00236C4C;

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
        var_v0 = CamScriptNextCommand(var_v0);
        if (var_s0 != arg0) {
            goto loop_3;
        }
    }
    return var_v0;
}

void func_0018DA38(void) {
    s32 var_s0;
    s32 temp_v0;
    s32 var_a0;
    var_s0 = 0;
    if (D_00236C48 != 0) {
        var_a0 = D_00236C48;
        do {
            var_s0 += 1;
            temp_v0 = (var_a0 = CamScriptNextCommand(var_a0));
        }
        while (temp_v0 != 0);
    }
    D_00236C4C = var_s0;
}
