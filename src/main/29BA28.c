#include "common.h"

extern void *D_003FA2A4;

void func_0029BA28(s32 arg0) {
    *(s32 *)((u8 *)(D_003FA2A4) + 0x58) = arg0;
}

s32 func_0029BA38(void) {
    s32 temp_v1;

    temp_v1 = (*(s32 *)((u8 *)(D_003FA2A4) + 0x58) * 0x41C64E6D) + 0x3039;
    *(s32 *)((u8 *)(D_003FA2A4) + 0x58) = temp_v1;
    return temp_v1 & 0x7FFFFFFF;
}
