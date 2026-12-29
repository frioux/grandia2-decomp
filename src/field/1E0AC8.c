#include "common.h"
#include "field_evtarea.h"

extern void *FldMemAlloc(s32 size);

void EvtAreaAlloc(s32 count) {
    EvtArea *areas;

    evtAreas->count = count;
    if (count != 0) {
        areas = FldMemAlloc(count * sizeof(EvtArea));
        if (areas != NULL) {
            evtAreas->areas = areas;
            return;
        }
        evtAreas->count = 0;
        evtAreas->areas = NULL;
    }
}
