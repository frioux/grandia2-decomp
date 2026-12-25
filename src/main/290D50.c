#include "common.h"

void func_00290D50(void *arg0) {
    *(s32 *)((u8 *)(arg0) + 0xC) = (s32) ((*(s32 *)((u8 *)(arg0) + 0xC) | 1) & ~2);
}
