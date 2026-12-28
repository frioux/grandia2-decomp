#include "common.h"

typedef struct Entry {
    s32 w[16];
} Entry;

typedef struct EntryList {
    s32 count;
    Entry items[1];
} EntryList;

extern EntryList *D_00238EE8;

void func_001DC380(Entry *e) {
    Entry *d = &D_00238EE8->items[D_00238EE8->count];

    *d = *e;
    D_00238EE8->count++;
}
