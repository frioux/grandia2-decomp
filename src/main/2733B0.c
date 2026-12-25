#include "common.h"

typedef struct {
    u32 *name;
    s32 unk4;
    u32 *entry;
} TexEntry;

typedef struct {
    TexEntry *entries;
    u32 count;
} TexList;

extern TexList *D_002E6D18;

u32 *func_002733B0(u32 id) {
    u32 i;

    if (D_002E6D18 == 0) {
        return 0;
    }
    for (i = 0; i < D_002E6D18->count; i++) {
        if (*D_002E6D18->entries[i].entry == id) {
            return D_002E6D18->entries[i].entry;
        }
    }
    return 0;
}
