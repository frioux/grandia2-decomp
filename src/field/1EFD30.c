#include "common.h"
#include "field_occ.h"

void OccFrameAnimBackwardStart(OccEntry *o) {
    OccFrameAnim *p = &o->params.frameAnim;

    o->timer = 1;
    p->wait = 0;
    p->frame = p->end;
}
