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
void OccObjParamForward(struct OccEntry *);

typedef f32 FVECTOR[3];
typedef f32 FMATRIX[4][4] __attribute__((aligned(16)));

#include "field_occ.h"

extern f32 occObjParamSlots[];

void ChrModelSetPartsHidden(GphModel *, s32);
void OccObjParamForward(OccEntry *o) {
    OccObjParam *s = (( OccObjParam *)((u8 *)(o) + 0x20));
    GphModel *m;
    s32 i;
    s32 j;

    switch (s->type) {
    case 0:
        switch (s->op) {
        case 0:
            for (i = 0; i <= s->last; i++) {
                GphModel *e = FldObjGet(s->id + i);
                if (e != ((void *)0)) {
                    e->cullSphere[3] = s->value;
                }
            }
            break;
        case 1: {
            GphModel *e = FldObjGet((( OccObjParam *)((u8 *)(o) + 0x20))->id);
            if (o->timer == 0) {
                e->cullSphere[3] = s->saved;
            }
            break;
        }
        case 2: {
            GphModel *e = FldObjGet((( OccObjParam *)((u8 *)(o) + 0x20))->id);
            occObjParamSlots[s->slot] = e->cullSphere[3];
            e->cullSphere[3] = s->value;
            break;
        }
        case 3: {
            GphModel *e = FldObjGet((( OccObjParam *)((u8 *)(o) + 0x20))->id);
            e->cullSphere[3] = occObjParamSlots[s->slot];
            break;
        }
        }
        break;
    case 1:
        if (s->part == 0) {
            for (j = 0; j <= s->last; j++) {
                m = FldObjGet(s->id + j);
                if (m != ((void *)0)) {
                    ChrModelSetPartsHidden(m, s->unk14);
                }
            }
        } else {
            m = FldObjGet((( OccObjParam *)((u8 *)(o) + 0x20))->id);
            if (m != ((void *)0)) {
                for (j = 0; j <= s->last; j++) {
                    GphPart *n = ChrModelFindPart(m, s->part + j);
                    if (n != ((void *)0)) {
                        if (s->unk14 == 0) {
                            n->gsFlags = (s16)n->gsFlags & ~1;
                        } else {
                            n->gsFlags |= 1;
                        }
                    }
                }
            }
        }
        break;
    case 2:
        for (j = 0; j <= s->last; j++) {
            GphModel *e = FldObjGet(s->id + j);
            if (e != ((void *)0)) {
                if (s->unk14 == 0) {
                    e->drawFlags &= ~2;
                } else {
                    e->drawFlags |= 2;
                }
            }
        }
        break;
    }
}
