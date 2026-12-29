#include "field_heap.h"
#include "slots.h"

extern void FieldFatalError(s32);

/* syMalloc, with the block recorded */
void *FieldHeapAlloc(s32 size) {
    s32 n = gFieldHeapList.count;
    void *block = (*(void *(**)(s32)) memAllocSlot)(size);

    if (block == NULL) {
        FieldFatalError(0);
        return NULL;
    }
    gFieldHeapList.entries[n].block = block;
    gFieldHeapList.entries[n].size = size;
    gFieldHeapList.count++;
    gFieldHeapList.entries[n + 1].block = NULL;
    gFieldHeapList.entries[n + 1].size = 0;
    return block;
}
