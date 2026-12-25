#include "common.h"

void func_001E2128(void *arg0) {
    *(u8 *)((u8 *)(arg0) + 7) = (u8) (*(u8 *)((u8 *)(arg0) + 7) | 1);
}

void func_001E2138(void *arg0) {
    *(u8 *)((u8 *)(arg0) + 7) = (u8) (*(u8 *)((u8 *)(arg0) + 7) & 0xFE);
}

s32 func_001E2148(void *arg0) {
    return *(u8 *)((u8 *)(arg0) + 7) & 1;
}
