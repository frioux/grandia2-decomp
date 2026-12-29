#include "common.h"

typedef struct {
    u16 pad0;
    s16 id;
    u8 pad4[0xbc];
} Entry98;

typedef struct {
    s32 count;
    Entry98 *entries;
} EntryTable;

extern EntryTable *gParticleEmitterList;

/* the entry at an index, and the one with an id */

Entry98 *ParticleEmitterFindById(s32 id) {
    s32 i;

    for (i = 0; i < gParticleEmitterList->count; i++) {
        if (gParticleEmitterList->entries[i].id == id) {
            return &gParticleEmitterList->entries[i];
        }
    }
    return NULL;
}
