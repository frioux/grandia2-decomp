/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

s32 _sceMpegSetPicBufSize(void *arg0, s32 arg1, s32 arg2) {
    *((s32 *) (((u8 *) arg0) + 4)) = arg1;
    *((s32 *) (((u8 *) arg0) + 8)) = arg2;
    *((s32 *) (((u8 *) arg0) + 0xC)) = (s32) (arg1 >> 4);
    *((s32 *) (((u8 *) arg0) + 0x10)) = (s32) (arg2 >> 4);
    return 1;
}
