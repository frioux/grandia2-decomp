#include "common.h"
#include "field_occ.h"

void OccCallBegin(OccEntry *o) {
    OccFunc func = occBeginTable[o->kind];

    if (func != NULL) {
        func(o);
    }
}
