/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

s32 func_00294B78(void *arg0) {
    u8 temp_a1;
    u8 temp_a3;
    u8 temp_t0;

    temp_a3 = *(u8 *)((u8 *)(arg0) + 0);
    temp_t0 = *(u8 *)((u8 *)(arg0) + 1);
    temp_a1 = *(u8 *)((u8 *)(arg0) + 2);
    return (((((((temp_a3 >> 4) * 0xA) + (temp_a3 & 0xF)) * 0x3C) + (((temp_t0 >> 4) * 0xA) + (temp_t0 & 0xF))) * 0x4B) + (((temp_a1 >> 4) * 0xA) + (temp_a1 & 0xF))) - 0x96;
}
