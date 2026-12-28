#ifndef FIELD_HEAP_H
#define FIELD_HEAP_H

#include "common.h"

/* The field's heap blocks are recorded so they can all be freed at once. */

typedef struct {
    void *block;
    s32 size;
} HeapEntry;

typedef struct {
    s32 count;
    HeapEntry entries[1];
} HeapList;

extern HeapList D_0023A440;

void *func_00207490(s32 size); /* allocates a block */

#endif
