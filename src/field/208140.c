#include "field_read.h"

FieldReadSlot *FieldReadSlotNew(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        FieldReadSlot *slot = &D_0023A3F4->slots[i];

        if (slot->used == 0) {
            slot->used = 1;
            return slot;
        }
    }
    return NULL;
}
