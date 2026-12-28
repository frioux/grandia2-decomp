#include "common.h"
#include "field_evtarea.h"

/* Looks for the id and throws the answer away. */
void EvtAreaFindByIdNoResult(s32 id) {
    s32 n = D_00238EF8->count;
    s32 i = 0;
    EvtArea *area;

    if (i < n) {
        area = D_00238EF8->areas;
        do {
            i++;
            if (area->id == id) {
                return;
            }
            area++;
        } while (i < n);
    }
}
