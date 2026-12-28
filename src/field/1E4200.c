#include "common.h"
#include "field_occ.h"

s16 OccGetState(s16 index) {
    if (index < D_00238F68->count) {
        return D_00238F68->items[index].state;
    }
    return -1;
}
