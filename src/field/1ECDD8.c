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
} GphPart;
typedef struct GphModel {
    s32 unk0;
    u32 flags;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
    u16 partCount;
} GphModel;
struct GphPart *ChrModelFindPart(struct GphModel *, s32);
struct OccCond;
struct OccEntry;
struct GphModel *FldObjGet(s32);
void OccEnd(struct OccEntry *);
void OccPartFlipStart(struct OccEntry *);
typedef f32 FVECTOR[3];
typedef f32 FMATRIX[4][4];
#include "field_occ.h"

void OccPartFlipStart(OccEntry *o) {
    OccPartFlip *s = (OccPartFlip *) (((u8 *) o) + 0x20);
    s32 i;
    GphPart *n;
    do {
        s->model = FldObjGet(((OccPartFlip *) (((u8 *) o) + 0x20))->id);
    }
    while (0);
    if (s->model == 0) {
        OccEnd(o);
        return;
    }
    s->wait = s->period + 1;
    if (o->state == 4) {
        o->timer = (s->last - s->first) + 1;
        s->cur = s->first;
    } else {
        o->timer = (s->last - s->first) - 1;
        s->cur = s->last - 1;
    }
    i = s->first;
    for (;;) {
        if (i > s->last) {
            return;
        }
        n = ChrModelFindPart(s->model, i);
        if (n == ((void *) 0)) {
            break;
        }
        if (s->cur != i) {
            n->flags |= 8;
        } else {
            n->flags &= ~8;
        }
        i++;
    }
    ((s32 (*)(OccEntry *)) OccEnd)(o);
}
