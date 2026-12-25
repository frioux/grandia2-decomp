#include "common.h"

s32 func_00278418(u8 *p) {
    return *(s32 *)(p + 0xA8);
}

s32 func_00278420(void *arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = *(s32 *)((u8 *)(arg0) + 0xA8);
    *(s32 *)((u8 *)(arg0) + 0xA8) = arg1;
    return temp_v0;
}
