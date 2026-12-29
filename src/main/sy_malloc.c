/* The heap (syMalloc). */
#include "common.h"

extern s32 syMallocUsedSize;
extern s32 syMallocBlocks;
extern s32 realloc();

void func_0025F280(void) {
}

void syMallocFinish(void) {
}

void syMallocInit(void) {
    s32 *var_v0;
    s32 var_v1;

    var_v1 = 0x3FF;
    var_v0 = &syMallocBlocks;
    do {
        *(s32 *)((u8 *)(var_v0) + 0) = 0;
        var_v1 -= 1;
        *(s32 *)((u8 *)(var_v0) + 4) = 0;
        var_v0 += 2;
    } while (var_v1 >= 0);
    syMallocUsedSize = 0;
}

void syMallocStat(void) {
}

s32 syRealloc(void) {
    return realloc();
}
