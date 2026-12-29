#include "common.h"

extern s32 *gParticleEmitterList;
extern s32 *gParticleList;

void ParticleEmitterSetCount(s32 arg0) {
    *gParticleEmitterList = arg0;
}

void ParticleSetCount(s32 arg0) {
    *gParticleList = arg0;
}
