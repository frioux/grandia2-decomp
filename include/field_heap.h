#ifndef FIELD_HEAP_H
#define FIELD_HEAP_H

#include "common.h"

/* memory handed out from one end */
typedef struct {
    u32 base;
    u32 next;
    u32 end;
} FieldArena;

void *FieldArenaAlloc32(FieldArena *arena, s32 size);
void *FieldArenaAlloc4(FieldArena *arena, s32 size);
void *FieldStaticAlloc32(s32 size);
void *FieldStaticAlloc(u32 size);

/* The field's heap blocks are recorded so they can all be freed at once. */

typedef struct {
    void *block;
    s32 size;
} HeapEntry;

typedef struct {
    s32 count;
    HeapEntry entries[1];
} HeapList;

extern HeapList gFieldHeapList;

void *FldMemAlloc(s32 size); /* allocates a block */
void *FieldHeapAlloc(s32 size);
void FieldHeapFree(void *block);

#endif
