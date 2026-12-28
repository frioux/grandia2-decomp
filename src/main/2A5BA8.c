/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void _sceTtyQueuePush(void *arg0) {
    void *temp_a0;
    *((s32 *) (((u8 *) arg0) + 4)) = (s32) ((*((s32 *) (((u8 *) arg0) + 4))) + 1);
    temp_a0 = (*((void **) (((u8 *) arg0) + 0xC))) + 1;
    *((void **) (((u8 *) arg0) + 0xC)) = temp_a0;
    if (temp_a0 == (arg0 + ((*((s32 *) (((u8 *) arg0) + 0))) + 0x10))) {
        *((void **) (((u8 *) arg0) + 0xC)) = (void *) (arg0 + 0x10);
    }
}
