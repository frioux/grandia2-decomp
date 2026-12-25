#include "common.h"

s32 func_00216C30(void *arg0) {
    s32 var_s1;
    void *temp_a0;
    void *var_s0;

    var_s1 = 0;
    var_s0 = arg0;
    if (var_s0 == 0) {
        return 0;
    }
    do {
        temp_a0 = *(void **)((u8 *)(var_s0) + 0x30);
        if (temp_a0 != 0) {
            var_s1 += func_00216C30(temp_a0);
        }
        var_s0 = *(void **)((u8 *)(var_s0) + 0x34);
        var_s1 += 1;
    } while (var_s0 != 0);
    return var_s1;
}
