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
    i = count - 1;
    while (i >= 0) {
        if (gFieldHeapList.entries[i].block != block) {
            i--;
            continue;
        }
        memFree(block);
        for (j = i; j < count; j++) {
            gFieldHeapList.entries[j].block = gFieldHeapList.entries[j + 1].block;
            gFieldHeapList.entries[j].size = gFieldHeapList.entries[j + 1].size;
        }
        gFieldHeapList.count--;
        return;
    }
}
