/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

void sceMpegResetDefaultPtsGap(void *arg0) {
    void *temp_v0;
    temp_v0 = *((void **) (((u8 *) arg0) + 0x40));
    *((s32 *) (((u8 *) temp_v0) + 0x70)) = 0;
    *((s64 *) (((u8 *) temp_v0) + 0x78)) = 0;
}
