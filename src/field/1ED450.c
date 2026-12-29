#include "common.h"
#include "field_occ.h"
#include "field_gph.h"

typedef struct GphPart {
    s32 unk0;
    u32 flags;
    s32 unk8;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
    u8 pad30[2];
    u16 drawFlags;
    u8 pad34[2];
    u16 unk36;
    u16 attr;
    u16 gsFlags;
    f32 color[3];
    f32 ambient[3];
    f32 cullSphere[4];
} GphPart;

typedef struct GphModel {
    s32 unk0;
    s32 flags;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
    u16 partCount;
    u8 pad2E[4];
    u16 drawFlags;
    void *parts;
    u8 pad38[0x1C];
    f32 cullSphere[4];
    s32 motionMode;
    f32 blend;
} GphModel;

struct GphPart *ChrModelFindPart(struct GphModel *, s32);
struct OccCond;
struct OccEntry;
struct GphModel *FldObjGet(s32);
void SndPlay(s32, s32);
void OccEnd(struct OccEntry *);
void OccPartPairForwardStart(struct OccEntry *);

typedef f32 FVECTOR[3];
typedef f32 FMATRIX[4][4] __attribute__((aligned(16)));

#include "field_occ.h"

s32 SndAlloc(s32);
static inline GphPart *OccFindPart(GphModel *m, s32 id) {
    if (id == 0) {
        return 0;
    }
    return ChrModelFindPart(m, id);
}

void OccPartPairForwardStart(OccEntry *o) {
    OccPartPair *s = (OccPartPair *)((u8 *)(o) + 0x20);
    s32 unused[4];
    GphModel *r;
    u16 a;
    s32 n;

    r = FldObjGet(((OccPartPair *)((u8 *)(o) + 0x20))->id);
    if (r == 0 || OccFindPart(r, s->part[0]) == 0) {
        OccEnd(o);
    } else {
        o->timer = s->count;
        s->done[0] = 0;
        a = s->delay;
        n = s->se;
        s->done[1] = 0;
        s->wait[0] = a;
        s->wait[1] = a + s->lag;
        if (n > 0) {
            s32 id = n * 2 + 0x404;
            SndPlay(SndAlloc(id), id);
        }
    }
}
