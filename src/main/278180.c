#include "common.h"

void func_00278180(void) {
}

s32 func_00278188(void *arg0, void **arg1) {
    s32 temp_v1;

    temp_v1 = *(s32 *)((u8 *)(arg0) + 0x180008) - *(s32 *)((u8 *)(arg0) + 0x180004);
    if (temp_v1 != 0) {
        *arg1 = arg0 + *(s32 *)((u8 *)(arg0) + 0x180000);
    }
    return temp_v1;
}
