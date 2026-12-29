#include "common.h"
#include "field_occ.h"
#include "field_chr.h"
#include "field_mappath.h"

struct OccCond;
struct OccEntry;
void OccEnd(struct OccEntry *);
void OccPathForwardStart(struct OccEntry *);

#include "field_occ.h"

extern FldPath *fldPathTable;

extern MapPathWork *mapPathWork;
s32 MapPathBuild(FldPath *);
void OccPathForwardStart(OccEntry *o) {
    OccPath *s = (( OccPath *)((u8 *)(o) + 0x20));
    s32 r;

    r = MapPathBuild(&fldPathTable[(( OccPath *)((u8 *)(o) + 0x20))->path]);
    if (r < 0) {
        OccEnd(o);
        return;
    }
    if (r & 0x10000) {
        r &= 0xFF;
        s->big = 1;
        s->slot = r;
        o->timer = mapPathWork->bigUsed[r];
    } else {
        r &= 0xFF;
        s->big = 0;
        s->slot = r;
        o->timer = mapPathWork->smallUsed[r];
    }
    s->frame = 0;
    s->wait = 0;
}
