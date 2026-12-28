#include "common.h"

extern void func_002045D0();
extern s32 D_002395B4;

s32 McEventCallback(s32 arg0, s32 arg1, s32 arg2) {
    void *temp_s0;
    temp_s0 = D_002395B4 + (arg0 * 0x5C);
    switch (arg1) {
        case 18:
            *((s32 *) (((u8 *) temp_s0) + 0x4C)) = 1;
            *((s32 *) (((u8 *) temp_s0) + 0x54)) = (s32) ((arg2 << 9) + 0x20);
            *((s32 *) (((u8 *) temp_s0) + 0x58)) = arg2;
            break;
        case 1:
            if (arg2 == 0) {
            *((s16 *) (((u8 *) temp_s0) + 0)) = arg1;
            if ((*((s32 (**)()) 0x10023C))(arg0, temp_s0 + 0x14) == 0) {
                *((s16 *) (((u8 *) temp_s0) + 2)) = arg1;
            }
            *((s32 *) (((u8 *) temp_s0) + 4)) = 0;
        }
            break;
        case 2:
            if ((*((s32 *) (((u8 *) temp_s0) + 0x50))) != 0) {
            *((s32 *) (((u8 *) temp_s0) + 0x50)) = 0;
        }
            func_002045D0(arg0);
            *((s32 *) (((u8 *) temp_s0) + 0x4C)) = 0;
            break;
        default:
            (*((s32 (**)()) 0x10023C))(arg0, temp_s0 + 0x14);
            *((s32 *) (((u8 *) temp_s0) + 4)) = arg2;
            break;
    }
    *((s32 *) (((u8 *) temp_s0) + 0x10)) = 0;
    return 0;
}
