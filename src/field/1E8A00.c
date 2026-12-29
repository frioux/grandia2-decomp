#include "common.h"
#include "field_occ.h"

extern s32 SndAlloc(s16);
extern void SndPlay(s32, s16);

void OccMoveBackwardStart(OccEntry *o) {
    OccTween *p = &o->params.tween;

    o->timer = p->time;
    if (p->ease == 0) {
        p->count = p->interval;
    }
    if (p->seBackward > 0) {
        SndPlay(SndAlloc(p->seBackward), p->seBackward);
    }
}
