#include "common.h"

typedef struct OccsEntry {
    u8 unk0[0x4A];
    s16 id;
    u8 unk4C[0x70];
} OccsEntry;

typedef struct OccsTable {
    s32 count;
    OccsEntry *items;
} OccsTable;
extern OccsTable *chrTenants;
OccsEntry *ChrTenantFindByMessage(s32 id) {
    s32 n;
    s32 i;
    OccsEntry *e;

    n = chrTenants->count;
    for (i = 0; i < n; i++) {
        e = &chrTenants->items[i];
        if (e->id == id) return e;
    }
    return ((void *)0);
}
