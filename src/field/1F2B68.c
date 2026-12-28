#include "common.h"
#include "field_occs.h"

/* the entry at an index, and the one with an id */
OccsEntry *func_001F2B68(s32 index) {
    return &D_0023934C->items[index];
}

OccsEntry *OccsFindById(s32 id) {
    s32 i;

    for (i = 0; i < D_0023934C->count; i++) {
        if (D_0023934C->items[i].id == id) {
            return &D_0023934C->items[i];
        }
    }
    return NULL;
}
