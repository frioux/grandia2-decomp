#include "common.h"
#include "field_occ.h"

OccEntry *OccGet(s32 index) {
    return &D_00238F68->items[index];
}
