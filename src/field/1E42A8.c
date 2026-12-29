#include "common.h"
#include "field_occ.h"

struct OccCond;
struct OccEntry;
void FieldMapRequest(s32, s32);
struct OccEntry *OccFindById(s32);
s32 OccMapJumpRequest(s32, s32, s32);
void OccWakeById(s16);

#include "field_occ.h"

s32 OccMapJumpRequest(s32 id, s32 mapNo, s32 entrance) {
    OccEntry *o;
    OccMapJump *args;

    if (id == 0) {
        FieldMapRequest(mapNo, entrance);
        return -1;
    }
    o = OccFindById(id);
    if (o->kind != 1) {
        return -1;
    }
    args = &o->params.mapJump;
    args->entrance = entrance;
    args->map = mapNo;
    ((void (*)(s16, OccEntry *))OccWakeById)(id, o);
    return 0;
}
