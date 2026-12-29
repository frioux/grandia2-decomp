/* score 30 - same size, a few registers or instructions in another order */
#include "common.h"

extern s32 *gParticleEmitterList;
extern s32 *gParticleList;
extern s32 D_0023B2C8[2];

void ParticleReset(void) {
    s32 *a = gParticleEmitterList;
    s32 *b = gParticleList;
    s32 x = D_0023B2C8[0];

    *a = 0;
    D_0023B2C8[1] = x;
    *b = 0;
}
