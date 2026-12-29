#include "common.h"

extern void *gParticleEmitterList;

s32 ParticleEmitterGet(s32 arg0) {
    if ((arg0 < 0) || (arg0 >= *(s32 *)((u8 *)(gParticleEmitterList) + 0))) {
        return 0;
    }
    return *(s32 *)((u8 *)(gParticleEmitterList) + 4) + (arg0 * 0xC0);
}
