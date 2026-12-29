#include "common.h"
#include "field_occ.h"

void OccAlphaPulseBackwardStart(OccEntry *o) {
    o->timer = o->params.alphaPulse.backTime;
}
