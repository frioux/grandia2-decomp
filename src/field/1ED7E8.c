#include "common.h"

extern s32 SndAlloc(s32);
extern void SndPlay(s32, s32);

void OccPartPairBackwardStart(u16 *arg0) {
    s16 temp_s0;
    s32 temp_s0_2;
    u16 temp_a0;
    void *temp_v0;
    temp_v0 = (u16 *) (((u8 *) arg0) + 0x20);
    *arg0 = *((u16 *) (((u8 *) temp_v0) + 0x16));
    *((s16 *) (((u8 *) temp_v0) + 0x34)) = 0;
    temp_a0 = *((u16 *) (((u8 *) temp_v0) + 0x18));
    temp_s0 = *((s16 *) (((u8 *) temp_v0) + 0x1A));
    *((s16 *) (((u8 *) temp_v0) + 0x36)) = 0;
    *((u16 *) (((u8 *) temp_v0) + 0x38)) = temp_a0;
    *((s16 *) (((u8 *) temp_v0) + 0x3A)) = (s16) (temp_a0 + (*((u16 *) (((u8 *) temp_v0) + 0x14))));
    if (temp_s0 > 0) {
        temp_s0_2 = (temp_s0 * 2) + 0x405;
        SndPlay(SndAlloc(temp_s0_2), temp_s0_2);
    }
}
