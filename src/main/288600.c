/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

s32 func_00288600(void *arg0) {
    return (*(s32 *)((u8 *)(arg0) + 0) + *(s32 *)((u8 *)(arg0) + 4)) - *(s32 *)((u8 *)(arg0) + 8);
}
