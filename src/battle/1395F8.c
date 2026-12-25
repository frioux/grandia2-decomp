#include "common.h"

void func_001395F8(s32 arg0) {
    void *temp_v0;

    temp_v0 = *(void **)0x1703A0;
    if (temp_v0 != 0) {
        *(s32 *)((u8 *)(temp_v0) + 0xBC) = arg0;
    }
}
