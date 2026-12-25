#include "common.h"

extern void iopCommand(s32, s32, s32, s32);

s32 func_0027C160(void *arg0) {
    iopCommand(0x228, 1, 0, 0);
    *((s32 *) (((u8 *) arg0) + 0)) = 0;
    *((s32 *) (((u8 *) arg0) + 0x2C)) = 0;
    *((s32 *) (((u8 *) arg0) + 0x34)) = 0;
    *((s32 *) (((u8 *) arg0) + 0x38)) = 0;
    *((s32 *) (((u8 *) arg0) + 0x40)) = 0;
    *((s32 *) (((u8 *) arg0) + 0x50)) = 0;
    *((s32 *) (((u8 *) arg0) + 0x4C)) = 0;
    return 0;
}
