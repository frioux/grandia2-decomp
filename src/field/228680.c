#include "common.h"

extern s32 FldMemAlloc(s32);
extern void *gParticleEmitterList[];
extern void *gParticleList[];

void ParticleEmitterAlloc(s32 arg0) {
    s32 temp_v0;
    *((s32 *) (((u8 *) gParticleEmitterList[0]) + 0)) = arg0;
    if (arg0 != 0) {
        temp_v0 = FldMemAlloc(arg0 * 0xC0);
        if (temp_v0 != 0) {
            *((s32 *) (((u8 *) gParticleEmitterList[0]) + 4)) = temp_v0;
            return;
        }
        *((s32 *) (((u8 *) gParticleEmitterList[0]) + 0)) = arg0;
        *((s32 *) (((u8 *) gParticleEmitterList[0]) + 4)) = 0;
    }
}

void ParticleAlloc(s32 arg0) {
    s32 temp_v0;
    *((s32 *) (((u8 *) gParticleList[0]) + 0)) = arg0;
    if (arg0 != 0) {
        temp_v0 = FldMemAlloc(arg0 * 0x30);
        if (temp_v0 != 0) {
            *((s32 *) (((u8 *) gParticleList[0]) + 4)) = temp_v0;
            return;
        }
        *((s32 *) (((u8 *) gParticleList[0]) + 0)) = arg0;
        *((s32 *) (((u8 *) gParticleList[0]) + 4)) = 0;
    }
}

s32 ParticleEmitterPiecesAlloc(s32 arg0) {
    return FldMemAlloc(arg0 * 0x24);
}
