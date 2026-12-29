#include "common.h"
#include "field_occ.h"

void OccAlphaBackwardStart(OccEntry *o) {
    o->timer = o->params.tween.time;
}
