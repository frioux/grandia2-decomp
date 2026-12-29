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
void OccPartFlipUpdate(struct OccEntry *);

typedef f32 FVECTOR[3];
typedef f32 FMATRIX[4][4] __attribute__((aligned(16)));

#include "field_occ.h"

void OccPartFlipUpdate(OccEntry *o) {
    OccPartFlip *s = (( OccPartFlip *)((u8 *)(o) + 0x20));
    s32 i;
    GphPart *n;

    if (s->wait > 0) {
        if (--s->wait != 0 || o->timer != 0) {
            o->timer++;
        }
    } else {
        s->wait = s->period;
        if (o->state == 4) {
            s->cur++;
        } else {
            s->cur--;
        }
        for (i = s->first; i <= s->last; i++) {
            n = ChrModelFindPart(s->model, i);
            if (s->cur != i) {
                n->flags |= 8;
            } else {
                n->flags &= ~8;
            }
        }
    }
}
