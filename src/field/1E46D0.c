#include "common.h"

extern s32 func_001E1B18(s16);
extern void func_001E3970(s32);

void func_001E46D0(s32 arg0) {
    s32 temp_v0;
    void *temp_a0;

    temp_a0 = arg0 + 0x20;
    if (*(s16 *)((u8 *)(temp_a0) + 2) == 1) {
        temp_v0 = func_001E1B18(*(s16 *)((u8 *)(temp_a0) + 4));
        if (temp_v0 != 0) {
            func_001E3970(temp_v0);
        }
    }
}
