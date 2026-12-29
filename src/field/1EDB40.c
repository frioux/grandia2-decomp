#include "common.h"
#include "field_occ.h"

extern void OccEnd(s16 *);
extern s32 ScriptFlagTestBit(s32, s32, s32);

void OccTrapForwardStart(OccEntry *o) {
    if (ScriptFlagTestBit(0x19, 0, 1) != 0) {
        OccEnd(o);
        return;
    }
    o->timer = 1;
}
