#include "common.h"
#include "field_evtarea.h"

extern void *func_00207490(s32 size);

void EvtAreaAlloc(s32 count) {
    EvtArea *areas;

    D_00238EF8->count = count;
    if (count != 0) {
        areas = func_00207490(count * sizeof(EvtArea));
        if (areas != NULL) {
            D_00238EF8->areas = areas;
            return;
        }
        D_00238EF8->count = 0;
        D_00238EF8->areas = NULL;
    }
}
