#include "common.h"
#include "field_occ.h"

void OccWakeById(s16 id) {
    s32 i;

    for (i = 0; i < occTable->count; i++) {
        if (occTable->items[i].id == id) {
            OccWake(i);
            break;
        }
    }
}
