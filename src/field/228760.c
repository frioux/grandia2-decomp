#include "common.h"

typedef struct {
    s32 count;
    u8 *entries;
} EntryTable;

extern EntryTable *gParticleEmitterList;
extern EntryTable *gParticleList;
extern u8 *D_0023B2C8[2];

/* empties both tables and gives back their memory */
void ParticleReset(void) {
    gParticleEmitterList->count = 0;
    D_0023B2C8[1] = D_0023B2C8[0];
    gParticleList->count = 0;
}
