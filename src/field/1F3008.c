#include "common.h"
#include "field_occs.h"

void OccsWake(s16 index) {
    if (index < occsTable->count) {
        if (occsTable->items[index].state == 0) {
            occsTable->items[index].flags |= 0x10;
            occsTable->items[index].state = 1;
            occsTable->items[index].timer = 0;
            occsTable->items[index].idx = 0;
        }
    }
}
