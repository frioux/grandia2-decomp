#include "common.h"
#include "field_occ.h"

extern void *FldMemAlloc(s32 size);

void OccAlloc(s32 count) {
    OccEntry *items;

    occTable->count = count;
    if (count != 0) {
        items = FldMemAlloc(count * sizeof(OccEntry));
        if (items != NULL) {
            occTable->items = items;
            return;
        }
        occTable->count = 0;
        occTable->items = NULL;
    }
}
