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

extern EntryTable *D_0023934C;

/* the entry at an index, and the one with an id */
Entry98 *func_001F2B68(s32 index) {
    return &D_0023934C->entries[index];
}

Entry98 *func_001F2B88(s32 id) {
    s32 i;

    for (i = 0; i < D_0023934C->count; i++) {
        if (D_0023934C->entries[i].id == id) {
            return &D_0023934C->entries[i];
        }
    }
    return NULL;
}
