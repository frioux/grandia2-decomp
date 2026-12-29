#include "common.h"
#include "field_evtarea.h"

void EvtAreaEnable(EvtArea *area) {
    area->flags |= 1;
}

void EvtAreaDisable(EvtArea *area) {
    area->flags &= ~1;
}

s32 EvtAreaIsEnabled(EvtArea *area) {
    return area->flags & 1;
}
