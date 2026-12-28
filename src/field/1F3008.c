#include "common.h"
#include "field_occs.h"

void OccsWake(s16 index) {
    if (index < D_0023934C->count) {
        /* matching quirk: the order of the address's operands */
        OccsEntry *script =
            (OccsEntry *)(index * sizeof(OccsEntry) + (u32)D_0023934C->items);

        if (script->state == 0) {
            script->state = 1;
            script->flags |= 0x10;
            D_0023934C->items[index].timer = 0;
            D_0023934C->items[index].idx = 0;
        }
    }
}
