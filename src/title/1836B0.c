#include "common.h"

extern s32 titleSndManager;

s32 SoundGetEmitterCount(void) {
    return titleSndManager;
}

void SoundSetEmitterCount(s32 value) {
    titleSndManager = value;
}
