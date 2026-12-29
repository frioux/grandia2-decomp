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

extern EntryTable *D_0023B2C0;

/* the entry at an index, and the one with an id */

Entry98 *ParticleEmitterFindById(s32 id) {
    s32 i;

    for (i = 0; i < D_0023B2C0->count; i++) {
        if (D_0023B2C0->entries[i].id == id) {
            return &D_0023B2C0->entries[i];
        }
    }
    return NULL;
}
