/* The list of the map's entrances. */
#include "common.h"
#include "field_entrance.h"
#include "field_heap.h"
#include "slots.h"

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

void MapEntranceClearCount(void) {
    mapEntrances->count = 0;
}

s32 MapEntranceGet(s32 index) {
    if (index < 0 || index >= (s32) mapEntrances->count) {
        return 0;
    }
    return (s32) mapEntrances->entries + index * 0x2C;
}

EntryPoint *MapEntranceFindById(u16 id) {
    EntryTable *table = mapEntrances;
    u32 count = table->count;
    EntryPoint *entry = table->entries;
    u32 i;

    for (i = 0; i < count; i++, entry++) {
        if (entry->id == id) {
            return entry;
        }
    }
    if (mapEntrances->count != 0) {
        return mapEntrances->entries;
    }
    return NULL;
}
