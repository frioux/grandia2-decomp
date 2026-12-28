#include "common.h"
#include "field_evtarea.h"

void EvtAreaDebugDrawAll(void) {
    s32 i;

    for (i = 0; i < D_00238EF8->count; i++) {
        EvtAreaDebugDraw(&D_00238EF8->areas[i]);
    }
}
