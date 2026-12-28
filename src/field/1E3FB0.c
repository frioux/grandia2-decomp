#include "common.h"
#include "field_occ.h"

void OccCallForward(OccEntry *o) {
    OccFunc func = D_00239188[o->kind];

    if (func != NULL) {
        func(o);
    }
}

void OccCallBackwardStart(OccEntry *o) {
    OccFunc func = D_00239220[o->kind];

    if (func != NULL) {
        func(o);
    }
}
