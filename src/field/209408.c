#include "common.h"

typedef struct {
    u8 data[0x44];
} SmallEntry;

typedef struct {
    u8 data[0x80];
} LargeEntry;

typedef struct {
    s32 count;
    SmallEntry entries[1];
} SmallList;

typedef struct {
    s32 count;
    LargeEntry entries[1];
} LargeList;

/* the per-map lists the map data's sections fill */
typedef struct {
    s32 unk0;
    s32 largeCapacity;
    s32 smallCapacity;
    u8 padC[0x10];
    LargeList *large;
    SmallList *small;
} Lists;

extern Lists *gMdlPool;
extern void FieldFatalError(s32);

/* takes the next free entry; 0xA and 0xB are the errors for a full list */
void *MdlPoolAllocPart(void) {
    SmallList *list = gMdlPool->small;
    s32 index = list->count;
    s32 next = index + 1;

    if (gMdlPool->smallCapacity < next) {
        FieldFatalError(0xA);
    }
    list->count = next;
    return &list->entries[index];
}

void *MdlPoolAllocModel(void) {
    LargeList *list = gMdlPool->large;
    s32 index = list->count;
    s32 next = index + 1;

    if (gMdlPool->largeCapacity < next) {
        FieldFatalError(0xB);
    }
    list->count = next;
    return &list->entries[index];
}
