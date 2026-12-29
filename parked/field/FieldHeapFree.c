/* FieldHeapFree: the search loop exit is laid out differently. */
#include "common.h"
#include "slots.h"

typedef struct {
    void *block;
    s32 size;
} HeapEntry;

typedef struct {
    s32 count;
    HeapEntry entries[1];
} HeapList;

extern HeapList gFieldHeapList;

void FieldHeapFree(void *block) {
    s32 i;
    s32 j;
    s32 count;

    if (block == NULL) {
        return;
    }
    count = gFieldHeapList.count;
    for (i = count - 1; i >= 0; i--) {
        if (gFieldHeapList.entries[i].block == block) {
            memFree(block);
            for (j = i; j < count; j++) {
                gFieldHeapList.entries[j].block = gFieldHeapList.entries[j + 1].block;
                gFieldHeapList.entries[j].size = gFieldHeapList.entries[j + 1].size;
            }
            gFieldHeapList.count--;
            return;
        }
    }
}
