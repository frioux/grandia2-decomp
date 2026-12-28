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

extern TexList *gphLightList;

u32 *func_002733B0(u32 id) {
    u32 i;

    if (gphLightList == 0) {
        return 0;
    }
    for (i = 0; i < gphLightList->count; i++) {
        if (*gphLightList->entries[i].entry == id) {
            return gphLightList->entries[i].entry;
        }
    }
    return 0;
}
