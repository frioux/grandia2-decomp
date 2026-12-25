#include "common.h"

s32 func_00264210(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;
    s32 temp_v0_2;
    temp_v0_2 = arg0 != 0;
    temp_v0_2 = (arg1 != 0) ? (temp_v0_2 | 2) : (arg0 != 0);
    temp_v0 = temp_v0_2;
    return (arg2 != 0) ? (temp_v0 | 4) : (temp_v0);
}
