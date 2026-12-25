#include "common.h"

extern f32 func_002112B0(s32);

void func_002113C0(void *arg0, s32 arg1, s32 arg2) {
    f32 temp_f0;

    temp_f0 = func_002112B0(arg2);
    if (arg2 != 0x7FFFFFFF) {
        switch (arg1) {                             
        case 0:
            *(f32 *)((u8 *)(arg0) + 4) = temp_f0;
            break;
        case 1:
            *(f32 *)((u8 *)(arg0) + 8) = temp_f0;
            break;
        case 2:
            *(f32 *)((u8 *)(arg0) + 0xC) = temp_f0;
            break;
        }
    }
}
