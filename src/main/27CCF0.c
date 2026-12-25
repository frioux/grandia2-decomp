#include "common.h"

s32 func_0027CCF0(u32 *arg0) {
    s32 temp_v0;
    s16 temp_new;
    temp_v0 = *arg0;
    *arg0 = temp_v0 & (~0x100);
    temp_new = temp_v0 >> 8;
    return temp_new & 1;
}
