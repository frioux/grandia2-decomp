#include "common.h"
#include "field_occs.h"

void OccsWake(s16 index) {
    if (index < occsTable->count) {
        /* matching quirk: the order of the address's operands */
        OccsEntry *script =
            (OccsEntry *)(index * sizeof(OccsEntry) + (u32)occsTable->items);

        if (script->state == 0) {
            script->state = 1;
            script->flags |= 0x10;
            occsTable->items[index].timer = 0;
            occsTable->items[index].idx = 0;
        }
    }
}
