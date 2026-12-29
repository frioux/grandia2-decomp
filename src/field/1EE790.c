#include "common.h"
#include "field_occ.h"

extern s32 SndAlloc(s16);
extern void SndPlay(s32, s16);

void OccSoundForward(OccEntry *o) {
    s16 *sound = (s16 *)o->params.raw;

    SndPlay(SndAlloc(*sound), *sound);
}
