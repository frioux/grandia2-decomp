#include "common.h"

extern void SndSetVolume(s32, s32, s32);
extern s32 SndGetStreamSound();

void SndFadeStream(void) {
    SndSetVolume(SndGetStreamSound(), 0, 0xA);
}
