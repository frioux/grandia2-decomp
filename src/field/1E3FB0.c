#include "common.h"
#include "field_occ.h"

void OccCallForward(OccEntry *o) {
    OccFunc func = occForwardTable[o->kind];

    if (func != NULL) {
        func(o);
    }
}

void OccCallBackwardStart(OccEntry *o) {
    OccFunc func = occBackwardStartTable[o->kind];

    if (func != NULL) {
        func(o);
    }
}
