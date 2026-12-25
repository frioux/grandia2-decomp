#include "common.h"

s32 func_00278200(void *arg0, void **arg1) {
    s32 temp_a0;
    s32 temp_a2;

    temp_a2 = *(s32 *)((u8 *)(arg0) + 0x180004);
    if (temp_a2 != 0) {
        temp_a0 = *(s32 *)((u8 *)(arg0) + 0x180008);
        *arg1 = arg0 + ((s32) ((*(s32 *)((u8 *)(arg0) + 0x180000) - temp_a2) + temp_a0) % temp_a0);
    }
    return temp_a2;
}
