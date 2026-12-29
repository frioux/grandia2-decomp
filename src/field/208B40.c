#include "field_heap.h"
#include "slots.h"

extern void FieldFatalError(s32);

/* syMalloc, with the block recorded */
void *FieldHeapAlloc(s32 size) {
    s32 n = D_0023A440.count;
    void *block = (*(void *(**)(s32)) memAllocSlot)(size);

    if (block == NULL) {
        FieldFatalError(0);
        return NULL;
    }
    D_0023A440.entries[n].block = block;
    D_0023A440.entries[n].size = size;
    D_0023A440.count++;
    D_0023A440.entries[n + 1].block = NULL;
    D_0023A440.entries[n + 1].size = 0;
    return block;
}
