#include "common.h"
#include "field_evtarea.h"

/* Looks for the id and throws the answer away. */
void EvtAreaFindByIdNoResult(s32 id) {
    s32 n = evtAreas->count;
    s32 i = 0;
    EvtArea *area;

    if (i < n) {
        area = evtAreas->areas;
        do {
            i++;
            if (area->id == id) {
                return;
            }
            area++;
        } while (i < n);
    }
}
