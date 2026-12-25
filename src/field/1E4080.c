#include "common.h"

extern void *D_00238F68;

void func_001E4080(s16 arg0) {
    void *temp_a0;

    if ((arg0 >= 0) && (arg0 < *(s32 *)((u8 *)(D_00238F68) + 0))) {
        temp_a0 = (arg0 * 0x78) + *(s32 *)((u8 *)(D_00238F68) + 4);
        if (*(s16 *)((u8 *)(temp_a0) + 2) == 0) {
            *(s16 *)((u8 *)(temp_a0) + 2) = 1;
            *(u16 *)((u8 *)(temp_a0) + 0x16) = (u16) (*(u16 *)((u8 *)(temp_a0) + 0x16) | 0x10);
        }
    }
}

void func_001E40D8(s16 arg0) {
    u16 temp_v1;
    void *temp_a0;

    if ((arg0 >= 0) && (arg0 < *(s32 *)((u8 *)(D_00238F68) + 0))) {
        temp_a0 = (arg0 * 0x78) + *(s32 *)((u8 *)(D_00238F68) + 4);
        temp_v1 = *(u16 *)((u8 *)(temp_a0) + 0x16);
        if (temp_v1 & 0x10) {
            *(u16 *)((u8 *)(temp_a0) + 0x16) = (u16) (temp_v1 | 0x20);
        }
    }
}

void func_001E4128(s16 arg0) {
    u16 temp_v1;
    void *temp_a0;

    if ((arg0 >= 0) && (arg0 < *(s32 *)((u8 *)(D_00238F68) + 0))) {
        temp_a0 = (arg0 * 0x78) + *(s32 *)((u8 *)(D_00238F68) + 4);
        temp_v1 = *(u16 *)((u8 *)(temp_a0) + 0x16);
        if (temp_v1 & 0x10) {
            *(s16 *)((u8 *)(temp_a0) + 2) = 0;
            *(u16 *)((u8 *)(temp_a0) + 0x16) = (u16) (temp_v1 & 0xFFEF);
        }
    }
}

s32 func_001E4178(s16 arg0) {
    if (arg0 < *(s32 *)((u8 *)(D_00238F68) + 0)) {
        return *(s16 *)((u8 *)(((arg0 * 0x78) + *(s32 *)((u8 *)(D_00238F68) + 4))) + 2) == 0;
    }
    return -1;
}
