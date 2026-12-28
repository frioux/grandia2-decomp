#include "common.h"
#include "field_evtarea.h"

s32 EvtAreaGetResult(s32 i) {
    EvtArea *o;

    if (i < 0) {
        return 0;
    }
    if (i > D_00238EF8->count) {
        return 0;
    }
    o = &D_00238EF8->areas[i];
    if (!(o->flags & 1)) {
        return o->result & 0xFE;
    }
    return o->result;
}
