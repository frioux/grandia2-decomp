/* Occasion handlers: alpha, motions and part flips. */
#include "common.h"
#include "field_occ.h"
#include "field_gph.h"
#include "field_party.h"
#include "field_tenant.h"

typedef struct {
    s16 target;
    s16 ease;
    s16 id;
    s16 part;
    s16 last;
    s16 time;
    f32 to[3];
    u8 unk18[0xC];
    f32 from[3];
    f32 delta[3];
    s16 count;
} OccAlpha;

typedef struct {
    s16 target;
    s16 id;
    s16 unk4;
    s16 mot;
    s16 loops;
    s16 blend;
    f32 length;
    FieldActorModel *model;
    f32 frame;
    s16 loop;
} OccMot;

typedef struct {
    s16 skip;
    s16 target;
    s16 id;
    s16 op;
    f32 value;
    s16 unkC;
} OccMotCtrl;

typedef struct {
    f32 pos[3];
    s32 rot[3];
} RootStep;

typedef struct {
    s32 unk0;
    u32 flags;
    s32 unk8;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
} GphPart;

typedef struct {
    s32 unk0;
    u32 flags;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
    u16 partCount;
} GphModel;

FieldActorModel *FldObjGet(s32);
OccWho *ChrTenantGet(s32);
OccWho *PartyGetMemberById(s16);
s32 FldLensFlareGetLevel(void);
void FldLensFlareSetLevel(s16);
void OccEnd(OccEntry *);
void OccInterpVec(OccEntry *, f32 *);
void ChrObjSetMotionNumberOccOp(FieldActorModel *, s32);
void ChrObjSetFlagsOccOp(FieldActorModel *, s32, s32);
f32 ChrMotGetLastFrame(FieldActorModel *);
void ChrObjSetMotionFrameOccOp(FieldActorModel *, f32);
void ChrModelGetPartOffset(FieldActorModel *, s16, f32, RootStep *);
void FieldMapKeptTablesLoad(s16);
struct GphPart *ChrModelFindPart(struct GphModel *, s32);

void OccAlphaForwardStart(OccEntry *obj) {
    OccAlpha *s = (OccAlpha *)obj->params.raw;
    s32 val = -1;
    FieldActorModel *h = 0;
    OccWho *e;

    switch (((OccAlpha *)obj->params.raw)->target) {
    case 0:
        h = FldObjGet(s->id);
        if (h != 0) {
            val = h->alpha;
        }
        break;
    case 1:
        e = ChrTenantGet(s->id);
        if (e != 0) {
            h = e->model;
            if (h != 0) {
                val = h->alpha;
            }
        }
        break;
    case 2:
        e = PartyGetMemberById(s->id);
        if (e != 0) {
            h = e->partyModel;
            if (h != 0) {
                val = h->alpha;
            }
        }
        break;
    case 3:
        val = FldLensFlareGetLevel();
        break;
    }
    if (val == -1) {
        OccEnd(obj);
        return;
    }
    switch (s->ease) {
    case 0:
        s->delta[1] = 0;
        s->delta[0] = s->to[0];
        s->delta[2] = 0;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        s->from[0] = val;
        s->count = 0;
        s->delta[0] = s->to[0] - (f32)val;
        break;
    }
    obj->timer = s->time;
    if (s->target != 3) {
        if (obj->flags & 0x200) {
            h->blend |= 1;
        } else {
            h->blend &= ~1;
        }
    }
}

void OccAlphaUpdate(OccEntry *obj) {
    OccAlpha *a = (OccAlpha *)obj->params.raw;
    f32 v[4];
    s32 i;

    switch (a->ease) {
    case 0:
        if (obj->state == 4) {
            v[0] = a->delta[0];
        } else {
            v[0] = -a->delta[0];
        }
        switch (a->target) {
        case 0:
            for (i = 0; i <= a->last; i++) {
                FieldActorModel *m = FldObjGet(a->id + i);
                if (m != 0) {
                    m->alpha = m->alpha + v[0];
                }
            }
            break;
        case 1:
            for (i = 0; i < a->last + 1; i++) {
                OccWho *e = ChrTenantGet(a->id + i);
                if (e != 0) {
                    e->model->alpha = e->model->alpha + v[0];
                }
            }
            break;
        case 2: {
            OccWho *e = PartyGetMemberById(a->id);
            if (e != 0) {
                e->partyModel->alpha = e->partyModel->alpha + v[0];
            }
            break;
        }
        case 3:
            FldLensFlareSetLevel(FldLensFlareGetLevel() + v[0]);
            break;
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        OccInterpVec(obj, v);
        switch (((OccAlpha *)obj->params.raw)->target) {
        case 0:
            FldObjGet(a->id)->alpha = v[0];
            break;
        case 1:
            ChrTenantGet(a->id)->model->alpha = v[0];
            break;
        case 2:
            PartyGetMemberById(a->id)->partyModel->alpha = v[0];
            break;
        case 3:
            FldLensFlareSetLevel(v[0]);
            break;
        }
        break;
    }
}

void OccAlphaBackwardStart(OccEntry *o) {
    o->timer = o->params.tween.time;
}

void OccMotionForwardStart(OccEntry *o) {
    OccMot *s = (OccMot *)o->params.raw;
    FieldActorModel *m;
    OccWho *e;

    switch (((OccMot *)o->params.raw)->target) {
    case 0:
        m = FldObjGet(s->id);
        if (m == 0) {
            OccEnd(o);
            return;
        }
        break;
    case 1:
        e = ChrTenantGet(s->id);
        {
            FieldActorModel *t;
            if (e == 0 || (t = e->model) == 0) {
                OccEnd(o);
                return;
            }
            m = t;
        }
        e->flags |= 0x40;
        break;
    case 2:
    case 3:
        if (s->target == 2) {
            e = PartyGetMemberById(s->id);
        } else {
            e = PartyMemberGet(s->id);
        }
        if (e == 0) {
            OccEnd(o);
            return;
        }
        m = e->partyModel;
        e->flags |= 0x40;
        break;
    default:
        OccEnd(o);
        return;
    }
    if (o->flags & 0x800) {
        {
            s32 n;
            if (s->unk4 > 0) {
                n = (s16)(s->mot | 0x80);
            } else {
                n = s->mot;
            }
            ChrObjSetMotionNumberOccOp(m, n);
        }
        ChrObjSetFlagsOccOp(m, 0x400, 1);
        ChrObjSetFlagsOccOp(m, 0x1000, 1);
        if (o->flags & 0x100) {
            ChrObjSetFlagsOccOp(m, 0x200, 1);
            ChrObjSetFlagsOccOp(m, 0x800, 0);
        } else {
            ChrObjSetFlagsOccOp(m, 0x200, 0);
            ChrObjSetFlagsOccOp(m, 0x800, 1);
        }
        s->length = ChrMotGetLastFrame(m);
        if (o->flags & 0x200) {
            s->frame = s->length;
            ChrObjSetFlagsOccOp(m, 0x200, 1);
            ChrObjSetFlagsOccOp(m, 0x800, 0);
        } else {
            s->frame = 0;
        }
        ChrObjSetMotionFrameOccOp(m, s->frame);
        if (s->loops != 0) {
            o->timer = (s->length + 1.0f) * s->loops - 1.0f;
        } else {
            o->timer = s->length + 1.0f;
        }
        o->timer = o->timer / m->motSpeed;
    } else {
        {
            s32 n;
            if (s->unk4 > 0) {
                n = (s16)(s->mot | 0x80);
            } else {
                n = s->mot;
            }
            ChrObjSetMotionNumberOccOp(m, n);
        }
        ChrObjSetFlagsOccOp(m, 0xC00, 1);
        ChrObjSetFlagsOccOp(m, 0x1000, 0);
        if (o->flags & 0x100) {
            ChrObjSetFlagsOccOp(m, 0x200, 1);
        } else {
            ChrObjSetFlagsOccOp(m, 0x200, 0);
        }
        s->length = ChrMotGetLastFrame(m);
        if (o->flags & 0x200) {
            s->frame = s->length;
            ChrObjSetFlagsOccOp(m, 0x200, 1);
        } else {
            s->frame = 0;
        }
        ChrObjSetMotionFrameOccOp(m, s->frame);
        s->model = m;
        s->loop = 1;
        o->timer = 1;
    }
}

void OccMotionForward(OccEntry *o) {
    OccMot *s = (OccMot *)o->params.raw;
    FieldActorModel *m;
    OccWho *e;
    s32 n;

    m = s->model;
    if (o->flags & 0x800) {
        return;
    }
    if (s->unk4 > 0) {
        n = (s16)(s->mot | 0x80);
    } else {
        n = s->mot;
    }
    if (m->motion != n) {
        o->timer = 0;
        return;
    }
    if (m->frame != s->frame) {
        o->timer = 0;
        return;
    }
    o->timer = 1;
    if (s->frame < s->length) {
        if (!(m->attr & 0x100)) {
            s->frame += m->motSpeed;
            if (s->frame > s->length) {
                s->frame = s->length;
            }
        }
    } else if (s->loops == 0) {
        s->frame -= s->length;
    } else if (s->loop < s->loops) {
        s->loop++;
        s->frame = 0;
    } else if (!(o->flags & 0x100)) {
        o->timer = 0;
    } else if (!(m->attr & 0x200)) {
        o->timer = 0;
    }
    ChrObjSetMotionFrameOccOp(m, s->frame);
    if (o->timer != 0) {
        return;
    }
    switch (s->target) {
    case 0:
        ChrObjSetFlagsOccOp(m, 0x400, 0);
        break;
    case 1: {
        OccWho *c = ChrTenantGet(s->id);
        c->flags &= ~0x40;
        break;
    }
    case 2:
    case 3:
        if (s->target == 2) {
            e = PartyGetMemberById(s->id);
        } else {
            e = PartyMemberGet(s->id);
        }
        e->flags &= ~0x40;
        break;
    }
    ChrObjSetFlagsOccOp(m, 0x1000, 1);
    ChrObjSetFlagsOccOp(m, 0x800, 1);
    ChrObjSetFlagsOccOp(m, 0x100, 0);
    ChrObjSetFlagsOccOp(m, 0x200, 0);
    NO_TAIL_CALL();
}

static inline s32 WrapAngle(s32 a, s32 b) {
    a = (a + b) & 0xFFFF;
    if (a > 0x8000) {
        a -= 0x10000;
    }
    return a;
}

void OccMotionCtrlForward(OccEntry *o) {
    OccMotCtrl *s = (OccMotCtrl *)o->params.raw;
    TenantChr *e = 0;
    FieldActor *f = 0;
    FieldActorModel *m;
    RootStep step;
    s32 *r;

    switch (((OccMotCtrl *)o->params.raw)->skip) {
    case 0:
        switch (s->target) {
        case 0:
            m = FldObjGet(s->id);
            if (m != 0) {
                break;
            }
            goto fail;
        case 1:
            e = ChrTenantGet(s->id);
            if (e != 0) {
                FieldActorModel *t = e->model;
                if (t != 0) {
                    m = t;
                    break;
                }
            }
            goto fail;
        case 2:
        case 3:
            if (s->target == 2) {
                f = PartyGetMemberById(s->id);
            } else {
                f = PartyMemberGet(s->id);
            }
            if (f != 0) {
                m = f->model;
                break;
            }
        default:
        fail:
            OccEnd(o);
            return;
        }
        switch (s->op) {
        case 1:
            ChrObjSetFlagsOccOp(m, 0x100, 1);
            break;
        case 2:
            ChrObjSetFlagsOccOp(m, 0x100, 0);
            break;
        case 5:
            ChrModelGetPartOffset(m, m->motion, m->frame, &step);
            r = step.rot;
            m->pos[0] += step.pos[0];
            m->pos[1] += step.pos[1];
            m->pos[2] += step.pos[2];
            if (e != 0) {
                e->dir = WrapAngle(e->dir, r[1]);
            } else if (f != 0) {
                f->direction = WrapAngle(f->direction, r[1]);
            } else {
                m->ang[0] += r[0];
                m->ang[1] += r[1];
                m->ang[2] += r[2];
            }
        case 0:
            ChrObjSetFlagsOccOp(m, 0x200, 0);
        case 3:
            if (e != 0) {
                e->flags &= ~0x40;
            }
            if (f != 0) {
                f->attr &= ~0x40;
            }
            m->motion = 0;
            ChrObjSetFlagsOccOp(m, 0x1000, 1);
            ChrObjSetFlagsOccOp(m, 0x800, 1);
            ChrObjSetFlagsOccOp(m, 0x100, 0);
            ChrObjSetFlagsOccOp(m, 0x200, 0);
            break;
        case 4:
            m->motSpeed = s->value;
            break;
        }
        break;
    case 1:
        FieldMapKeptTablesLoad(s->unkC);
        NO_TAIL_CALL();
        break;
    }
}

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
