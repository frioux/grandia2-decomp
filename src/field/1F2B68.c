#include "common.h"

typedef struct {
    u16 pad0;
    s16 id;
    u8 pad4[0x94];
} Entry98;

typedef struct {
    s32 count;
    Entry98 *entries;
} EntryTable;

extern EntryTable *occsTable;

/* the entry at an index, and the one with an id */
Entry98 *OccsGet(s32 index) {
    return &occsTable->entries[index];
}

Entry98 *OccsFindById(s32 id) {
    s32 i;

    for (i = 0; i < occsTable->count; i++) {
        if (occsTable->entries[i].id == id) {
            return &occsTable->entries[i];
        }
    }
    return NULL;
}
