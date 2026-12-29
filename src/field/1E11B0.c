#include "common.h"
#include "field_evtarea.h"

void EvtAreaClearMoveAll(void) {
    s32 i;
    s32 n = evtAreas->count;

    for (i = 0; i < n; i++) {
        s32 *v = evtAreas->areas[i].move;

        *v++ = 0;
        *v++ = 0;
        *v = 0;
    }
}
