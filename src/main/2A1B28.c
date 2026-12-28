/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern s32 func_002A3E00;
extern s32 __swrite;
extern s32 __sseek;
extern s32 func_002A3F50;

void func_002A1B28(void *arg0, s16 arg1, s16 arg2, s32 arg3) {
    *((s16 *) (((u8 *) arg0) + 0xC)) = arg1;
    *((s16 *) (((u8 *) arg0) + 0xE)) = arg2;
    *((s32 **) (((u8 *) arg0) + 0x20)) = &func_002A3E00;
    *((s32 **) (((u8 *) arg0) + 0x24)) = &__swrite;
    *((s32 **) (((u8 *) arg0) + 0x28)) = &__sseek;
    *((s32 **) (((u8 *) arg0) + 0x2C)) = &func_002A3F50;
    *((s32 *) (((u8 *) arg0) + 0)) = 0;
    *((s32 *) (((u8 *) arg0) + 4)) = 0;
    *((s32 *) (((u8 *) arg0) + 8)) = 0;
    *((s32 *) (((u8 *) arg0) + 0x10)) = 0;
    *((s32 *) (((u8 *) arg0) + 0x18)) = 0;
    *((void **) (((u8 *) arg0) + 0x1C)) = arg0;
    *((s32 *) (((u8 *) arg0) + 0x54)) = arg3;
}
