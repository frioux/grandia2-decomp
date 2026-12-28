#include "common.h"

#include "field_occ.h"

OccEntry *OccFindById(s32 id) {
    s32 n;
    s32 i;
    OccEntry *e;

    n = D_00238F68->count;
    for (i = 0; i < n; i++) {
        e = &D_00238F68->items[i];
        if (e->id == id) return e;
    }
    return ((void *)0);
}
