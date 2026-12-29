#include "common.h"
#include "field_occ.h"

s16 OccGetState(s16 index) {
    if (index < occTable->count) {
        return occTable->items[index].state;
    }
    return -1;
}
