#include "common.h"

extern s32 D_0023A358;

s32 func_00192400(s32 arg0) {
    u32 temp_a0;

    temp_a0 = arg0 & 0xFFFF;
    return ((s32) *(u8 *)((u8 *)((D_0023A358 + (temp_a0 >> 3))) + 0x574) >> (~temp_a0 & 7)) & 1;
}
