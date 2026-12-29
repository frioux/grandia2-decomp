#include "common.h"
#include "field_evtarea.h"

EvtArea *EvtAreaFindById(s32 id) {
    s32 i;

    for (i = 0; i < evtAreas->count; i++) {
        if (evtAreas->areas[i].id == id) {
            return &evtAreas->areas[i];
        }
    }
    return NULL;
}
