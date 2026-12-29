#include "common.h"
#include "field_occ.h"

extern s32 func_0020DD80(s16);

void OccScaleBackwardStart(OccEntry *o) {
    OccTween *p = &o->params.tween;

    if (func_0020DD80(p->id) == 0) {
        o->state = 0;
        o->flags &= 0xFFCF;
    } else {
        o->timer = p->time;
        if (p->ease == 0) {
            p->count = p->interval;
        }
    }
}
