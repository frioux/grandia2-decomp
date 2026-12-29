#include "common.h"
#include "field_occ.h"

extern s32 func_002075C0(s32, s32, s32);

void OccTrapForwardStart(OccEntry *o) {
    if (func_002075C0(0x19, 0, 1) != 0) {
        OccEnd(o);
        return;
    }
    o->timer = 1;
}
