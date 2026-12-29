#include "common.h"
#include "field_evtarea.h"

EvtArea *EvtAreaGet(s32 index) {
    if (index < 0 || index >= evtAreas->count) {
        return NULL;
    }
    return &evtAreas->areas[index];
}
