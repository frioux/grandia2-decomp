#include "common.h"
#include "field_evtarea.h"

void EvtAreaDebugDrawList(void) {
    s32 i;

    for (i = 0; i < evtAreas->count; i++) {
        EvtAreaDebugDraw(&evtAreas->areas[i]);
    }
}
