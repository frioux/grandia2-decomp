#include "common.h"
#include "field_occ.h"


typedef struct MovePos {
    u8 pad0[8];
    f32 pos[3];
} MovePos;

typedef struct MoveArea {
    u8 pad0[0x10];
    MovePos *model;
} MoveArea;

typedef struct MoveFlare {
    u8 pad0[0x14];
    f32 x;
    f32 y;
} MoveFlare;

typedef struct MoveCam {
    s16 a;
    s16 b;
} MoveCam;

void *FldObjGet(s16);
void *ChrModelFindPart(void *, s16);
void ChrObjGetPositionOccOp(void *, f32 *);
void ObjGetPositionOccOp(void *, f32 *);
void *EvtAreaGet(s16);
void EvtAreaGetPosOccOp(void *, f32 *);
void *FldPointLightGet(s16);
void LightGetPositionOccOp(void *, f32 *);
MoveFlare *FldBgFindById(s16);
MoveArea *FldTreasureGet(s16);
void OccEnd(OccEntry *);
void FldLensFlareSetOn(s32);
void FldLensFlareGet(s16 *, s16 *, f32 *, f32 *);
s32 SndAlloc(s16);
void SndPlay(s32, s16);

void OccMoveForwardStart(OccEntry *o) {
    OccMove *s = (OccMove *)o->params.raw;
    void *m;
    MovePos *p;
    MoveFlare *f;
    MoveArea *a;

    o->timer = s->time;
    switch (s->ease) {
    case 0:
        s->delta[0] = s->to[0];
        s->delta[1] = s->to[1];
        s->delta[2] = s->to[2];
        s->count = s->interval;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        switch (((OccMove *)o->params.raw)->target) {
        case 0:
            m = FldObjGet(s->id);
            if (m == 0) {
                goto fail;
            }
            if (o->flags & 0x100) {
                void *part = ChrModelFindPart(m, s->part);
                if (part == 0) {
                    goto fail;
                }
                ChrObjGetPositionOccOp(part, s->from);
            } else {
                ObjGetPositionOccOp(m, s->from);
            }
            break;
        case 1: {
            void *e = EvtAreaGet(s->id);
            if (e == 0) {
                goto fail;
            }
            EvtAreaGetPosOccOp(e, s->from);
            break;
        }
        case 3: {
            void *l = FldPointLightGet(s->id);
            if (l == 0) {
                goto fail;
            }
            LightGetPositionOccOp(l, s->from);
            break;
        }
        case 4:
            f = FldBgFindById(s->id);
            if (f == 0) {
                goto fail;
            }
            s->from[0] = f->x;
            s->from[1] = f->y;
            s->from[2] = 0;
            break;
        case 5:
            a = FldTreasureGet(s->id);
            if (a == 0) {
        fail:
                OccEnd(o);
                return;
            }
            p = a->model;
            s->from[0] = p->pos[0];
            s->from[1] = p->pos[1];
            s->from[2] = p->pos[2];
            break;
        case 6: {
            f32 v[4];
            f32 w[4];
            s16 cam[2];
            FldLensFlareSetOn(0);
            FldLensFlareGet(&cam[0], &cam[1], v, w);
            s->from[0] = v[0];
            s->from[1] = v[1];
            s->from[2] = v[2];
            break;
        }
        case 7: {
            f32 v[4];
            f32 w[4];
            s16 cam[2];
            FldLensFlareSetOn(1);
            FldLensFlareGet(&cam[0], &cam[1], v, w);
            s->from[0] = w[0];
            s->from[1] = w[1];
            s->from[2] = 0;
            break;
        }
        }
        s->delta[0] = s->to[0] - s->from[0];
        s->delta[1] = s->to[1] - s->from[1];
        s->delta[2] = s->to[2] - s->from[2];
        s->count = 0;
        break;
    }
    if (s->sound > 0) {
        SndPlay(SndAlloc(s->sound), s->sound);
    }
}
