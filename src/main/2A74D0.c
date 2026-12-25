#include "common.h"

void func_002A74D0(void *arg0) {
    *(s32 *)((u8 *)(arg0) + 0x18) = 0;
    *(s32 *)((u8 *)(arg0) + 0x10) = (s32) (*(s32 *)((u8 *)(arg0) + 0x10) & 0xFFFFFFFE);
}
