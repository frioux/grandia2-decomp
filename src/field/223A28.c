#include "common.h"

extern u8 *D_0023B18C;

void func_00223A28(s32 arg0) {
    s32 temp_new;
    temp_new = arg0 * 0x10;
    *(D_0023B18C + temp_new) = 0;
}
