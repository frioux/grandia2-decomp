#include "common.h"
#include "field_occ.h"

void OccRotateBackwardStart(OccEntry *o) {
    OccTween *p = &o->params.tween;

    o->timer = p->time;
    if (p->ease == 0) {
        p->count = p->interval;
    }
}
