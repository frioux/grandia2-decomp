#include "common.h"

u32 func_002089A0(void *arg0, s32 arg1) {
    u32 temp_v1;
    u32 temp_v1_2;
    u32 var_v0;
    u32 var_a2;
    temp_v1 = *((u32 *) (((u8 *) arg0) + 4));
    do {
    }
    while (0);
    var_a2 = temp_v1;
    if (temp_v1 & 0x1F) {
        temp_v1_2 = temp_v1 & 0xFFFFFFE0;
  do { var_a2 = temp_v1_2 + 0x20; } while (0);
    }
    temp_v1 = var_a2 + arg1;
    temp_v1_2 = temp_v1;
    var_v0 = temp_v1_2 < ((u32) (*((u32 *) (((u8 *) arg0) + 8))));
    if (var_v0 != 0) {
        *((u32 *) (((u8 *) arg0) + 4)) = temp_v1_2;
        var_v0 = var_a2;
    }
    temp_v1 = (double) temp_v1;
    return var_v0;
}
