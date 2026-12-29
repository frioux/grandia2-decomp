#include "common.h"

extern s32 SndAlloc(s16);
extern void SndPlay(s32, s16);

void OccMoveBackwardStart(u16 *arg0) {
    s16 temp_a0;
    void *temp_s0;
    temp_s0 = (u16 *) (((u8 *) arg0) + 0x20);
    *arg0 = *((u16 *) (((u8 *) temp_s0) + 0xA));
    if ((*((s16 *) (((u8 *) temp_s0) + 2))) == 0) {
        *((u16 *) (((u8 *) temp_s0) + 0x3C)) = (u16) (*((u16 *) (((u8 *) temp_s0) + 0x18)));
    }
    temp_a0 = *((s16 *) (((u8 *) temp_s0) + 0x22));
    if (temp_a0 > 0) {
        SndPlay(SndAlloc(temp_a0), *((s16 *) (((u8 *) temp_s0) + 0x22)));
    }
}
