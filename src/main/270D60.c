#include "common.h"

extern void gsMemFree(s32);
extern void **gsMemList;

void gsMemFreeAll(void) {
    void *temp_v0;
    void *var_s0;

    var_s0 = *gsMemList;
    do {
        if ((*(s32 *)((u8 *)(var_s0) + 0xC)) & 0x80000000) {
            gsMemFree((*(s32 *)((u8 *)(var_s0) + 8)));
        }
        temp_v0 = (*(void **)((u8 *)(var_s0) + 0));
        var_s0 = temp_v0;
    } while (temp_v0 != 0);
}
