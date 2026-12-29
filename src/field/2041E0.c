#include "common.h"
#include "field_entrance.h"
#include "field_heap.h"

void MapEntranceSetCount(s32 count) {
    mapEntrances->count = count;
    if (count != 0) {
        EntryPoint *entries = FldMemAlloc(count * sizeof(EntryPoint));

        if (entries != NULL) {
            mapEntrances->entries = entries;
            return;
        }
        mapEntrances->count = 0;
        mapEntrances->entries = NULL;
    }
}
