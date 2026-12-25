#include "common.h"

volatile unsigned int func_0028E930(u64 *arg0, s32 arg1) {
    s32 temp_new;
    int new_var;
    new_var = 0x20;
    temp_new = ((((u64) (*arg0)) >> (0x40 - arg1)) << 0x20) >> new_var;
    return temp_new;
}
