#include "common.h"

extern void *D_0023934C;

void func_001F3070(s16 arg0) {
    u16 temp_v1;
    void *temp_a0;

    if ((arg0 >= 0) && (arg0 < *(s32 *)((u8 *)(D_0023934C) + 0))) {
        temp_a0 = (arg0 * 0x98) + *(s32 *)((u8 *)(D_0023934C) + 4);
        temp_v1 = *(u16 *)((u8 *)(temp_a0) + 6);
        if (temp_v1 & 0x10) {
            *(u16 *)((u8 *)(temp_a0) + 6) = (u16) (temp_v1 | 0x20);
        }
    }
}

void func_001F30C0(s16 arg0) {
    u16 temp_v1;
    void *temp_a0;

    if ((arg0 >= 0) && (arg0 < *(s32 *)((u8 *)(D_0023934C) + 0))) {
        temp_a0 = (arg0 * 0x98) + *(s32 *)((u8 *)(D_0023934C) + 4);
        temp_v1 = *(u16 *)((u8 *)(temp_a0) + 6);
        if (temp_v1 & 0x10) {
            *(s8 *)((u8 *)(temp_a0) + 0) = 0;
            *(u16 *)((u8 *)(temp_a0) + 6) = (u16) (temp_v1 & 0xFFEF);
        }
    }
}
