#include "common.h"
#include "field_occ.h"

void OccEnd(OccEntry *o) {
    OccFunc func = occEndTable[o->kind];

    if (func != NULL) {
        func(o);
    }
    o->state = 0;
    o->flags &= 0xFFCF;
}

void OccCallForwardStart(OccEntry *o) {
    OccFunc func = occForwardStartTable[o->kind];

    if (func != NULL) {
        func(o);
    }
}
