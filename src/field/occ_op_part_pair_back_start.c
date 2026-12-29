/* Occasion handler: starting a pair of parts back. Alone between two functions built without scheduling. */
#include "common.h"
#include "field_occ.h"

extern s32 SndAlloc(s32);
extern void SndPlay(s32, s32);

/* sets up the pair's counts for the run back and plays their sound */
void OccPartPairBackwardStart(OccEntry *o) {
    OccPartPair *s = &o->params.partPair;
    s32 n;
    u16 a;

    o->timer = s->count;
    s->done[0] = 0;
    a = s->delay;
    n = s->se;
    s->done[1] = 0;
    s->wait[0] = a;
    s->wait[1] = a + s->lag;
    if (n > 0) {
        s32 id = n * 2 + 0x405;
        SndPlay(SndAlloc(id), id);
    }
}
