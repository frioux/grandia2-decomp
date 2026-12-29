#include "common.h"

extern s32 SndAlloc(s16);
extern void SndPlay(s32, s16);

void OccSoundForward(void *arg0) {
    SndPlay(SndAlloc(*(s16 *)((u8 *)(arg0) + 0x20)), *(s16 *)((u8 *)(arg0) + 0x20));
}
