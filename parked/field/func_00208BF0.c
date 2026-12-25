/* FieldHeapFree: the search loop exit is laid out differently. */
#include "common.h"

typedef struct {
    void *block;
    s32 size;
} HeapEntry;

typedef struct {
    s32 count;
    HeapEntry entries[1];
} HeapList;

extern HeapList D_0023A440;

void func_00208BF0(void *block) {
    s32 i;
    s32 j;
    s32 count;

    if (block == NULL) {
        return;
    }
    count = D_0023A440.count;
    for (i = count - 1; i >= 0; i--) {
        if (D_0023A440.entries[i].block == block) {
            (*(void (**)(void *)) 0x101798)(block);
            for (j = i; j < count; j++) {
                D_0023A440.entries[j].block = D_0023A440.entries[j + 1].block;
                D_0023A440.entries[j].size = D_0023A440.entries[j + 1].size;
            }
            D_0023A440.count--;
            return;
        }
    }
}
