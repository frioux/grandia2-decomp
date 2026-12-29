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

extern TexList *njCurrentTexList;

u32 *thTexListFind(u32 id) {
    u32 i;

    if (njCurrentTexList == 0) {
        return 0;
    }
    for (i = 0; i < njCurrentTexList->count; i++) {
        if (*njCurrentTexList->entries[i].entry == id) {
            return njCurrentTexList->entries[i].entry;
        }
    }
    return 0;
}
