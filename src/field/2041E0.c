#include "common.h"
#include "field_entrance.h"
#include "field_heap.h"

void MapEntranceAlloc(s32 count) {
    D_002395B0->count = count;
    if (count != 0) {
        EntryPoint *entries = func_00207490(count * sizeof(EntryPoint));

        if (entries != NULL) {
            D_002395B0->entries = entries;
            return;
        }
        D_002395B0->count = 0;
        D_002395B0->entries = NULL;
    }
}
