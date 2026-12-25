#include "common.h"

s32 func_00179D28(s32 arg0, void *arg1, s32 arg2) {
    s32 var_v1;
    void *var_a1;
    var_a1 = arg1;
    var_v1 = 0;
    if (arg2 > 0) {
        loop_1:
        var_v1 += 1;
        if ((*((s32 *) (((u8 *) var_a1) + 0))) == arg0) {
            return *((s32 *) (((u8 *) var_a1) + 4));
        }
        var_a1 += 8;
        if (var_v1 >= arg2) {
            if (var_a1) {
                return 0;
            } else
                if (var_a1) {
                return 0;
            } else {
                return 0;
            }
        }
        goto loop_1;
    }
    return 0;
}
