#include "common.h"

void OccFrameAnimBackwardStart(s16 *arg0) {
    void *temp_v0;
    temp_v0 = (s16 *) (((u8 *) arg0) + 0x20);
    *arg0 = 1;
    *((s16 *) (((u8 *) temp_v0) + 0x1C)) = 0;
    *((s32 *) (((u8 *) temp_v0) + 0x18)) = (s32) (*((s32 *) (((u8 *) temp_v0) + 0x14)));
}
