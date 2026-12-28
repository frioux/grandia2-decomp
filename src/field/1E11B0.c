#include "common.h"
#include "field_evtarea.h"

void EvtAreaClearAllMoves(void) {
    s32 i;
    s32 n = D_00238EF8->count;

    for (i = 0; i < n; i++) {
        s32 *v = D_00238EF8->areas[i].move;

        *v++ = 0;
        *v++ = 0;
        *v = 0;
    }
}
