#include "common.h"
#include "field_evtarea.h"

EvtArea *EvtAreaFindById(s32 id) {
    s32 i;

    for (i = 0; i < D_00238EF8->count; i++) {
        if (D_00238EF8->areas[i].id == id) {
            return &D_00238EF8->areas[i];
        }
    }
    return NULL;
}
