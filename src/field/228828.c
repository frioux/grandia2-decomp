#include "common.h"

extern void *gParticleList;

s32 ParticleGet(s32 arg0) {
    if ((arg0 < 0) || (arg0 >= *(s32 *)((u8 *)(gParticleList) + 0))) {
        return 0;
    }
    return *(s32 *)((u8 *)(gParticleList) + 4) + (arg0 * 0x30);
}
