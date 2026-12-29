#include "common.h"
#include "field_occ.h"

void OccLightBackwardStart(OccEntry *o) {
    o->timer = o->params.tween.time;
}

void OccUvScrollForwardStart(OccEntry *o) {
    o->timer = 1;
}
