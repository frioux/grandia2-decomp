#include "common.h"
#include "field_occs.h"
#include "field_heap.h"

void OccsAlloc(s32 count) {
    D_0023934C->count = count;
    if (count != 0) {
        OccsEntry *items = func_00207490(count * sizeof(OccsEntry));

        if (items != NULL) {
            D_0023934C->items = items;
            return;
        }
        D_0023934C->count = 0;
        D_0023934C->items = NULL;
    }
}
