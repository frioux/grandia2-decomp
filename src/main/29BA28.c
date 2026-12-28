/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern void *_impure_ptr;

void func_0029BA28(s32 arg0) {
    *(s32 *)((u8 *)(_impure_ptr) + 0x58) = arg0;
}

s32 func_0029BA38(void) {
    s32 temp_v1;

    temp_v1 = (*(s32 *)((u8 *)(_impure_ptr) + 0x58) * 0x41C64E6D) + 0x3039;
    *(s32 *)((u8 *)(_impure_ptr) + 0x58) = temp_v1;
    return temp_v1 & 0x7FFFFFFF;
}
