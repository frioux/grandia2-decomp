#include "common.h"

extern void *D_0023A358;

void func_001925E8(s32 arg0) {
    *(s32 *)((u8 *)(D_0023A358) + 4) = (s32) (*(s32 *)((u8 *)(D_0023A358) + 4) + arg0);
}

void func_00192600(s32 arg0) {
    *(s32 *)((u8 *)(D_0023A358) + 4) = (s32) (*(s32 *)((u8 *)(D_0023A358) + 4) - arg0);
}
