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
void OccPartPairBegin(struct OccEntry *);

typedef f32 FVECTOR[3];
typedef f32 FMATRIX[4][4] __attribute__((aligned(16)));

#include "field_occ.h"

void OccPartPairBegin(OccEntry *obj) {
    OccPartPair *s = &obj->params.partPair;
    GphPart *list[2];
    GphModel *e;
    GphPart *e2;
    s32 i;

    e = FldObjGet(s->id);
    if (e != ((void *)0)) {
        for (i = 0; i < 2; i++) {
            if (s->part[i] != 0) {
                e2 = list[i] = ChrModelFindPart(e, s->part[i]);
                if (e2 != ((void *)0)) {
                    switch (s->mode) {
                    case 0:
                        e2->flags &= ~2;
                        break;
                    case 1:
                        e2->flags &= ~1;
                        break;
                    case 2:
                        e2->flags &= ~4;
                        break;
                    }
                }
            }
        }
    }
}
