#include "common.h"

typedef struct {
    u16 pad0;
    s16 id;
    u8 pad4[0x6c];
} Entry98;

typedef struct {
    s32 count;
    Entry98 *entries;
} EntryTable;

extern EntryTable *D_00238EF8;

/* the entry at an index, and the one with an id */

Entry98 *EvtAreaFindById(s32 id) {
    s32 i;

    for (i = 0; i < D_00238EF8->count; i++) {
        if (D_00238EF8->entries[i].id == id) {
            return &D_00238EF8->entries[i];
        }
    }
    return NULL;
}
