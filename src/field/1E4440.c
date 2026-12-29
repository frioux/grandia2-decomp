#include "common.h"
#include "field_occ.h"
#include "field_evtarea.h"

void EvtAreaClearMove(EvtArea *area);

void OccMoveEnd(OccEntry *o) {
    OccMove *p = &o->params.move;
    s32 i;

    if (p->target == 1) {
        for (i = 0; i <= p->last; i++) {
            EvtArea *area = EvtAreaGet(p->id + i);

            if (area != NULL) {
                EvtAreaClearMove(area);
            }
        }
    }
}
