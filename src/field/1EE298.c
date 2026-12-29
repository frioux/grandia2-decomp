#include "common.h"

#include "field_occ.h"

struct OccCond;
struct OccEntry;
s32 CamScrStart(s32);
void OccCamScriptForward(struct OccEntry *);
void OccCamScriptForward(OccEntry *o) {
    OccCamScript *s = (( OccCamScript *)((u8 *)(o) + 0x20));
    if (s->mode == 0) {
        CamScrStart(s->script);
    }
}
