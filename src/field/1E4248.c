#include "common.h"
#include "field_occ.h"

void OccWakeById(s16 id) {
    s32 i;

    for (i = 0; i < D_00238F68->count; i++) {
        if (D_00238F68->items[i].id == id) {
            OccWake(i);
            break;
        }
    }
}
