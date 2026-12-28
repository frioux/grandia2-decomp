#include "common.h"

extern s32 D_00237238;

s32 SndGetEmitterCount(void) {
    return D_00237238;
}

void SndSetEmitterCount(s32 value) {
    D_00237238 = value;
}
