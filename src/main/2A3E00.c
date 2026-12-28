/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern s64 func_002A45B8(s32, s16, s32, s32);

s64 func_002A3E00(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_v1;
    temp_v1 = ((s64) (func_002A45B8(*((s32 *) (((u8 *) arg0) + 0x54)), *((s16 *) (((u8 *) arg0) + 0xE)), arg1, arg2) << 0x20)) >> 0x20;
    if (temp_v1 >= 0) {
        *((s32 *) (((u8 *) arg0) + 0x50)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x50))) + temp_v1);
    } else {
        *((u16 *) (((u8 *) arg0) + 0xC)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0xC))) & 0xEFFF);
    }
    return temp_v1;
}
