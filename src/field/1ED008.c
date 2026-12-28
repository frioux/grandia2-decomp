#include "common.h"

struct OccCond;
struct OccEntry;
void OccEnd(struct OccEntry *);
void OccPathForwardStart(struct OccEntry *);

#include "field_occ.h"

typedef struct FldPath {
    s16 id;
    s16 nodeStart;
    s16 nodeCount;
    s16 eventStart;
    s16 eventCount;
    u8 padA[2];
} FldPath;
extern FldPath *D_0023953C;

typedef struct MapPathSmall {
    f32 x[64];
    f32 y[64];
    f32 z[64];
} MapPathSmall;

typedef struct MapPathBig {
    f32 x[0x220];
    f32 y[0x220];
    f32 z[0x220];
} MapPathBig;

typedef struct MapPathWork {
    f32 x[20];
    f32 y[20];
    f32 z[20];
    f32 e[20];
    f32 c[20];
    f32 px[0x220];
    f32 py[0x220];
    f32 pz[0x220];
    MapPathSmall small[8];
    MapPathBig big[8];
    s16 smallUsed[8];
    s16 bigUsed[8];
} MapPathWork;
extern MapPathWork *D_002390EC;
s32 MapPathBuild(FldPath *);
void OccPathForwardStart(OccEntry *o) {
    OccPath *s = (( OccPath *)((u8 *)(o) + 0x20));
    s32 r;

    r = MapPathBuild(&D_0023953C[(( OccPath *)((u8 *)(o) + 0x20))->path]);
    if (r < 0) {
        OccEnd(o);
        return;
    }
    if (r & 0x10000) {
        r &= 0xFF;
        s->big = 1;
        s->slot = r;
        o->timer = D_002390EC->bigUsed[r];
    } else {
        r &= 0xFF;
        s->big = 0;
        s->slot = r;
        o->timer = D_002390EC->smallUsed[r];
    }
    s->frame = 0;
    s->wait = 0;
}
