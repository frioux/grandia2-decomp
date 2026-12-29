#include "common.h"
#include "field_occ.h"
#include "slots.h"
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
void OccEnd(struct OccEntry *);
void OccShakeForwardStart(struct OccEntry *);

typedef f32 FVECTOR[3];
typedef f32 FMATRIX[4][4] __attribute__((aligned(16)));

#include "field_occ.h"
#include "slots.h"

static inline s32 MaxOf(s32 a, s32 b) {
    return a < b ? b : a;
}

static inline s32 MaxOf2(s32 a, s32 b) {
    return a > b ? a : b;
}

void OccShakeForwardStart(OccEntry *o) {
    OccShake *s = (( OccShake *)((u8 *)(o) + 0x20));
    GphModel *e;
    s32 i;
    s32 m;
    s32 t;

    e = FldObjGet((( OccShake *)((u8 *)(o) + 0x20))->id);
    if (e == ((void *)0)) {
        OccEnd(o);
        return;
    }
    if (s->part != 0) {
        GphPart *n = ChrModelFindPart(e, s->part);
        s->base[0] = n->rot[0];
        s->base[1] = n->rot[1];
        s->base[2] = n->rot[2];
        s->rot[0] = n->rot[0];
        s->rot[1] = n->rot[1];
        s->rot[2] = n->rot[2];
    } else {
        s->base[0] = e->rot[0];
        s->base[1] = e->rot[1];
        s->base[2] = e->rot[2];
        s->rot[0] = e->rot[0];
        s->rot[1] = e->rot[1];
        s->rot[2] = e->rot[2];
    }
    o->timer = 1;
    m = 0;
    for (i = 0; i < 3; i++) {
        t = abs(s->amp[i]);
        if (m < t) {
            m = t;
        }
    }
    switch (s->decayMode) {
    case 0:
        s->decay = 0;
        break;
    case 1:
        s->decay = m * 0.1;
        break;
    case 2:
        s->decay = m * 0.05;
        break;
    case 3:
        s->decay = m * 0.2;
        break;
    }
    for (i = 0; i < 3; i++) {
        if (s->amp[i] > 0) {
            s->dir[i] = 1;
            s->swing[i] = s->amp[i];
            s->speed[i] = s->swing[i];
        } else if (s->amp[i] < 0) {
            s->dir[i] = -1;
            {
                s32 u = s->amp[i];
                s->swing[i] = -u;
                s->speed[i] = u;
            }
        } else {
            s->dir[i] = 0;
        }
        s->wait[i] = s->delay[i];
    }
}
