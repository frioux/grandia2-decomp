#include "common.h"

extern s32 D_00236E28;

void func_001920E8(s32 arg0, s32 arg1, u32 arg2) {
    s32 temp_a0;
    s32 temp_t0;
    u8 *temp_a0_3;
    u8 *temp_v1;
    u8 *temp_v1_2;
    void *temp_a0_2;
    void *temp_a0_4;
    void *temp_v1_3;
    void *temp_v1_4;

    temp_a0 = arg0 & 0xFF;
    temp_t0 = arg1 & 0xFFFF;
    switch (temp_a0) {                              
    case 0:
        temp_v1 = D_00236E28 + temp_t0;
        *temp_v1 += arg2;
        return;
    case 1:
        temp_v1_2 = D_00236E28 + temp_t0;
        *temp_v1_2 += arg2 >> 8;
        temp_a0_2 = temp_t0 + D_00236E28;
        *(u8 *)((u8 *)(temp_a0_2) + 1) = (u8) (*(u8 *)((u8 *)(temp_a0_2) + 1) + arg2);
        return;
    case 2:
        temp_a0_3 = D_00236E28 + temp_t0;
        *temp_a0_3 += arg2 >> 0x18;
        temp_v1_3 = temp_t0 + D_00236E28;
        *(u8 *)((u8 *)(temp_v1_3) + 1) = (u8) (*(u8 *)((u8 *)(temp_v1_3) + 1) + (arg2 >> 0x10));
        temp_a0_4 = temp_t0 + D_00236E28;
        *(u8 *)((u8 *)(temp_a0_4) + 2) = (u8) (*(u8 *)((u8 *)(temp_a0_4) + 2) + (arg2 >> 8));
        temp_v1_4 = temp_t0 + D_00236E28;
        *(u8 *)((u8 *)(temp_v1_4) + 3) = (u8) (*(u8 *)((u8 *)(temp_v1_4) + 3) + arg2);
        return;
    }
}
