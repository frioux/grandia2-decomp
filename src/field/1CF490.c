#include "common.h"

void func_001CF490(void *arg0, s32 arg1) {
    s32 temp_v0;
    s32 var_a2;
    s32 var_a3;
    void *temp_v0_2;
    var_a2 = 0;
    if (arg1 > 0) {
        do {
            temp_v0 = var_a2 * 0x14;
            var_a2 += 1;
            temp_v0_2 = arg0 + (temp_v0 + 8);
            *((s32 *) (((u8 *) temp_v0_2) + 0)) = 0;
            *((s32 *) (((u8 *) temp_v0_2) + 4)) = 0;
            *((s32 *) (((u8 *) temp_v0_2) + 8)) = 0;
            *((s32 *) (((u8 *) temp_v0_2) + 0xC)) = 0;
            *((s32 *) (((u8 *) temp_v0_2) + 0x10)) = 0;
        }
        while (var_a2 < arg1);
        var_a3 = arg1 - 1;
    } else {
    }
    var_a3 = arg1 - 1;
    *((s32 *) (((u8 *) arg0) + 4)) = var_a3;
    *((s32 *) (((u8 *) arg0) + 0)) = 0;
}
