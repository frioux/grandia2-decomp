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
extern OccsTable *D_00246D88;
OccsEntry *func_001D5278(s32 id) {
    s32 n;
    s32 i;
    OccsEntry *e;

    n = D_00246D88->count;
    for (i = 0; i < n; i++) {
        e = &D_00246D88->items[i];
        if (e->id == id) return e;
    }
    return ((void *)0);
}
