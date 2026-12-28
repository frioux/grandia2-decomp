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

extern EntryTable *D_00246D88;

/* the entry at an index, and the one with an id */

Entry98 *ChrTenantFindById(s32 id) {
    s32 i;

    for (i = 0; i < D_00246D88->count; i++) {
        if (D_00246D88->entries[i].id == id) {
            return &D_00246D88->entries[i];
        }
    }
    return NULL;
}
