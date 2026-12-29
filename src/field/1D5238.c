#include "common.h"

typedef struct {
    u16 pad0;
    s16 id;
    u8 pad4[0xb8];
} Entry98;

typedef struct {
    s32 count;
    Entry98 *entries;
} EntryTable;

extern EntryTable *chrTenants;

/* the entry at an index, and the one with an id */

Entry98 *ChrTenantFindById(s32 id) {
    s32 i;

    for (i = 0; i < chrTenants->count; i++) {
        if (chrTenants->entries[i].id == id) {
            return &chrTenants->entries[i];
        }
    }
    return NULL;
}
