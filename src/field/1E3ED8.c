#include "common.h"
#include "field_occ.h"

void OccCallBegin(OccEntry *o) {
    OccFunc func = D_00238FC0[o->kind];

    if (func != NULL) {
        func(o);
    }
}
