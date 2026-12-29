#include "common.h"
#include "field_occs.h"

/* the entry at an index, and the one with an id */
OccsEntry *OccsGet(s32 index) {
    return &occsTable->items[index];
}

OccsEntry *OccsFindById(s32 id) {
    s32 i;

    for (i = 0; i < occsTable->count; i++) {
        if (occsTable->items[i].id == id) {
            return &occsTable->items[i];
        }
    }
    return NULL;
}
