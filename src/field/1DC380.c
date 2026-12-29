#include "common.h"

typedef struct Entry {
    s32 w[16];
} Entry;

typedef struct EntryList {
    s32 count;
    Entry items[1];
} EntryList;

extern EntryList *gMapPolyList;

void MapPolyAdd(Entry *e) {
    Entry *d = &gMapPolyList->items[gMapPolyList->count];

    *d = *e;
    gMapPolyList->count++;
}
