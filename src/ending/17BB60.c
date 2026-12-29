#include "common.h"

extern s32 endingSndManager;

s32 SoundGetEmitterCount(void) {
    return endingSndManager;
}

void SoundSetEmitterCount(s32 value) {
    endingSndManager = value;
}
