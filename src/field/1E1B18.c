#include "common.h"
#include "field_evtarea.h"

EvtArea *EvtAreaGet(s32 index) {
    if (index < 0 || index >= D_00238EF8->count) {
        return NULL;
    }
    return &D_00238EF8->areas[index];
}
