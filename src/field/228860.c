#include "common.h"

typedef struct {
    u16 pad0;
    s16 id;
    u8 pad4[0x2c];
} Entry98;

typedef struct {
    s32 count;
    Entry98 *entries;
} EntryTable;

extern EntryTable *gParticleList;

/* the entry at an index, and the one with an id */

Entry98 *ParticleFindById(s32 id) {
    s32 i;

    for (i = 0; i < gParticleList->count; i++) {
        if (gParticleList->entries[i].id == id) {
            return &gParticleList->entries[i];
        }
    }
    return NULL;
}
