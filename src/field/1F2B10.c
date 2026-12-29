#include "common.h"
#include "field_occs.h"
#include "field_heap.h"

void OccsAlloc(s32 count) {
    occsTable->count = count;
    if (count != 0) {
        OccsEntry *items = FldMemAlloc(count * sizeof(OccsEntry));

        if (items != NULL) {
            occsTable->items = items;
            return;
        }
        occsTable->count = 0;
        occsTable->items = NULL;
    }
}
