#include "common.h"
#include "field_evtarea.h"

s32 EvtAreaGetResult(s32 i) {
    EvtArea *o;

    if (i < 0) {
        return 0;
    }
    if (i > evtAreas->count) {
        return 0;
    }
    o = &evtAreas->areas[i];
    if (!(o->flags & 1)) {
        return o->result & 0xFE;
    }
    return o->result;
}
