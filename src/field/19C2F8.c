#include "common.h"

extern s32 gSndManager;

s32 SndGetEmitterCount(void) {
    return gSndManager;
}

void SndSetEmitterCount(s32 value) {
    gSndManager = value;
}
