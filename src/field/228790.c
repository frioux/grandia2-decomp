#include "common.h"

extern s32 *D_0023B2C0;
extern s32 *D_0023B2C4;

void ParticleEmitterSetCount(s32 arg0) {
    *D_0023B2C0 = arg0;
}

void ParticleSetCount(s32 arg0) {
    *D_0023B2C4 = arg0;
}
