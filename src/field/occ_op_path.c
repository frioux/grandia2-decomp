/* Occasion handlers: following a path, and starting a pair of parts. */
#include "common.h"
#include "field_occ.h"
#include "field_chr.h"
#include "field_mappath.h"
#include "field_gph.h"

typedef struct {
    s32 unk0;
    u32 flags;
    s32 unk8;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
    u8 unk30[0x2];
    u16 drawFlags;
    u8 unk34[0x2];
    u16 unk36;
    u16 attr;
    u16 gsFlags;
    f32 color[3];
    f32 ambient[3];
    f32 cullSphere[4];
} GphPart;

typedef struct {
    s32 unk0;
    s32 flags;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
    u16 partCount;
    u8 unk2E[0x4];
    u16 drawFlags;
    void *parts;
    u8 unk38[0x1C];
    f32 cullSphere[4];
    s32 motionMode;
    f32 blend;
} GphModel;

typedef struct {
    s16 frame;
    u8 type;
    u8 pad3;
    s16 arg;
    s16 unk6;
} PathEvent;

void OccEnd(struct OccEntry *);
extern FldPath *fldPathTable;
extern MapPathWork *mapPathWork;
s32 MapPathBuild(FldPath *);
struct GphModel *FldObjGet(s32);
extern PathEvent *fldPathEventData;
void ObjMoveToOccOp(GphModel *, f32 *);
void EvtAreaSetPosOccOp(void *, f32 *);
void *FldPointLightGet(s16);
void LightSetPositionOccOp(void *, f32 *);
void *ChrTenantGet(s16);
void *PartyGetMemberById(s16);
void *PartyMemberGet(s16);
void FldObjMoveTo(void *, f32 *, s32, f32);
void FldObjMoveToDirect(void *, f32 *, s32, f32);
void OccsWake(s16);
struct GphPart *ChrModelFindPart(struct GphModel *, s32);
void SndPlay(s32, s32);
s32 SndAlloc(s32);

void OccPathForwardStart(OccEntry *o) {
    OccPath *s = (&o->params.path);
    s32 r;

    r = MapPathBuild(&fldPathTable[o->params.path.path]);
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

void OccPathForward(OccEntry *o) {
    OccPath *s = (OccPath *)((u8 *)(o) + 0x20);
    f32 v[3];
    void *t;
    GphModel *c;
    FldPath *q;
    PathEvent *ev;
    PathEvent *base;
    s32 i;

    if (s->big == 0) {
        v[0] = mapPathWork->small[s->slot].x[s->frame];
        v[1] = mapPathWork->small[s->slot].y[s->frame];
        v[2] = mapPathWork->small[s->slot].z[s->frame];
    } else {
        v[0] = mapPathWork->big[s->slot].x[s->frame];
        v[1] = mapPathWork->big[s->slot].y[s->frame];
        v[2] = mapPathWork->big[s->slot].z[s->frame];
    }
    switch (s->target) {
    case 0: {
        GphModel *m = FldObjGet(s->id);
        if (m != 0) {
            ObjMoveToOccOp(m, v);
        }
        break;
    }
    case 1: {
        void *m = EvtAreaGet(s->id);
        if (m != 0) {
            EvtAreaSetPosOccOp(m, v);
        }
        break;
    }
    case 2:
        break;
    case 3: {
        void *m = FldPointLightGet(s->id);
        if (m != 0) {
            LightSetPositionOccOp(m, v);
        }
        break;
    }
    case 4:
        t = ChrTenantGet(s->id);
        if (t != 0 && (c = *(GphModel **)((u8 *)t + 0xC)) != 0) {
            if (o->flags & 0x800) {
                c->pos[0] = v[0];
                c->pos[1] = v[1];
                c->pos[2] = v[2];
            } else {
                FldObjMoveTo(t, v, 0, 8000.0f);
            }
        }
        break;
    case 5:
    case 6:
        if (s->target == 5) {
            t = PartyGetMemberById(s->id);
        } else if (s->target == 6) {
            t = PartyMemberGet(s->id);
        } else {
            return;
        }
        if (t != 0 && (c = *(GphModel **)((u8 *)t + 0x24)) != 0) {
            if (o->flags & 0x800) {
                c->pos[0] = v[0];
                c->pos[1] = v[1];
                c->pos[2] = v[2];
            } else {
                FldObjMoveToDirect(t, v, 0, 8000.0f);
            }
        }
        break;
    }
    q = &fldPathTable[s->path];
    if (q->eventCount > 0) {
        base = &fldPathEventData[q->eventStart];
        for (i = 0; i < q->eventCount; i++) {
            ev = &base[i];
            if (ev->frame == s->frame) {
                switch (ev->type) {
                case 0:
                    if (ev->arg >= s->wait) {
                        s->frame--;
                        s->wait++;
                        o->timer++;
                    } else {
                        s->wait = 0;
                    }
                    break;
                case 1:
                    OccWake(ev->arg);
                    break;
                case 2:
                    OccsWake(ev->arg);
                    break;
                }
                break;
            }
        }
    }
    s->frame++;
    if (o->timer == 0) {
        if (s->big == 0) {
            mapPathWork->smallUsed[s->slot] = 0;
        } else {
            mapPathWork->bigUsed[s->slot] = 0;
        }
    }
}

static inline GphPart *OccFindPart(GphModel *m, s32 id) {
    if (id == 0) {
        return 0;
    }
    return ChrModelFindPart(m, id);
}

void OccPartPairForwardStart(OccEntry *o) {
    OccPartPair *s = &o->params.partPair;
    s32 unused[4];
    GphModel *r;
    u16 a;
    s32 n;

    r = FldObjGet((&o->params.partPair)->id);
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
