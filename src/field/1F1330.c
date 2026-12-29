#include "common.h"
#include "field_occ.h"

void OccPartCollapseBackwardStart(OccEntry *o) {
    o->timer = o->params.partCollapse.backTime + 1;
}
