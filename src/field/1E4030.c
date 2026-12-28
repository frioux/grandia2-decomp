#include "common.h"
#include "field_occ.h"

/* A kind without a backward handler just stops. */
void OccCallBackward(OccEntry *o) {
    OccFunc func = D_002392B8[o->kind];

    if (func == NULL) {
        o->state = 0;
        o->flags &= 0xFFCF;
        return;
    }
    func(o);
}
