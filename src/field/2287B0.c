#include "common.h"

extern void *D_0023B2C0;

s32 ParticleEmitterGet(s32 arg0) {
    if ((arg0 < 0) || (arg0 >= *(s32 *)((u8 *)(D_0023B2C0) + 0))) {
        return 0;
    }
    return *(s32 *)((u8 *)(D_0023B2C0) + 4) + (arg0 * 0xC0);
}
