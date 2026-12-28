#include "common.h"

s32 voBufIsEmpty(void *arg0) {
    return *(s32 *)((u8 *)(arg0) + 0x10) == 0;
}
