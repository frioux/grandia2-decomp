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

extern Lists *D_0023A878;
extern void func_001F8380(s32);

/* takes the next free entry; 0xA and 0xB are the errors for a full list */
void *func_00209408(void) {
    SmallList *list = D_0023A878->small;
    s32 index = list->count;
    s32 next = index + 1;

    if (D_0023A878->smallCapacity < next) {
        func_001F8380(0xA);
    }
    list->count = next;
    return &list->entries[index];
}

void *func_00209478(void) {
    LargeList *list = D_0023A878->large;
    s32 index = list->count;
    s32 next = index + 1;

    if (D_0023A878->largeCapacity < next) {
        func_001F8380(0xB);
    }
    list->count = next;
    return &list->entries[index];
}
