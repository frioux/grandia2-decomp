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

extern HeapList D_0023A440;

void FieldHeapFree(void *block) {
    s32 i;
    s32 j;
    s32 count;

    if (block == NULL) {
        return;
    }
    count = D_0023A440.count;
    i = count - 1;
    while (i >= 0) {
        if (D_0023A440.entries[i].block != block) {
            i--;
            continue;
        }
        memFree(block);
        for (j = i; j < count; j++) {
            D_0023A440.entries[j].block = D_0023A440.entries[j + 1].block;
            D_0023A440.entries[j].size = D_0023A440.entries[j + 1].size;
        }
        D_0023A440.count--;
        return;
    }
}
