#include "common.h"
#include "field_occ.h"

extern void *func_00207490(s32 size);

void OccAlloc(s32 count) {
    OccEntry *items;

    D_00238F68->count = count;
    if (count != 0) {
        items = func_00207490(count * sizeof(OccEntry));
        if (items != NULL) {
            D_00238F68->items = items;
            return;
        }
        D_00238F68->count = 0;
        D_00238F68->items = NULL;
    }
}
