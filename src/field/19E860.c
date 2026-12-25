#include "common.h"

extern void SndSetVolume(s32, s32, s32);
extern s32 func_0019E390();

void func_0019E860(void) {
    SndSetVolume(func_0019E390(), 0, 0xA);
}
