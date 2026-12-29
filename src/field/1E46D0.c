#include "common.h"
#include "field_occ.h"
#include "field_evtarea.h"

void EvtAreaClearMove(EvtArea *area);

void OccPathEnd(OccEntry *o) {
    OccPath *p = &o->params.path;

    if (p->target == 1) {
        EvtArea *area = EvtAreaGet(p->id);

        if (area != NULL) {
            EvtAreaClearMove(area);
        }
    }
}
