#include "common.h"
#include "field_occ.h"

OccEntry *OccGet(s32 index) {
    return &occTable->items[index];
}
