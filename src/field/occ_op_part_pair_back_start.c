/* Occasion handler: starting a pair of parts back. Alone between two functions built without scheduling. */
#include "common.h"
#include "field_occ.h"

extern s32 SndAlloc(s32);
extern void SndPlay(s32, s32);

/* sets up the pair's counts for the run back and plays their sound */
void OccPartPairBackwardStart(OccEntry *o) {
    OccPartPair *s = &o->params.partPair;

    o->timer = s->count;
    s->done[0] = 0;
    s->done[1] = 0;
    s->wait[0] = s->delay;
    s->wait[1] = s->delay + s->lag;
    if (s->se > 0) {
        s32 id = s->se * 2 + 0x405;

        SndPlay(SndAlloc(id), id);
    }
}
