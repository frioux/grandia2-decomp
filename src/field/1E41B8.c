#include "common.h"

#include "field_occ.h"

s32 OccIsActive(s16 i) {
    if (i < occTable->count) {
        if (occTable->items[i].flags & 0x10) {
            return 1;
        }
    }
    return 0;
}
