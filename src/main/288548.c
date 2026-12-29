/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

void _sceMpegSetNextPts(void *arg0, s64 arg1) {
    void *temp_v1;
    temp_v1 = *((void **) (((u8 *) arg0) + 0x40));
    *((s64 *) (((u8 *) temp_v1) + 0xF0)) = arg1;
    *((s32 *) (((u8 *) temp_v1) + 0xF8)) = 1;
}
