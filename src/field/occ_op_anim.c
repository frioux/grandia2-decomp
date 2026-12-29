/* Occasion handlers: alpha, motions and part flips. */
#include "common.h"
#include "field_occ.h"
#include "field_gph.h"
#include "field_party.h"
#include "field_tenant.h"

typedef struct {
    f32 pos[3];
    s32 rot[3];
} RootStep;

FieldActorModel *FldObjGet(s32);
TenantChr *ChrTenantGet(s32);
FieldActor *PartyGetMemberById(s16);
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
FieldModelPart *ChrModelFindPart(FieldActorModel *, s32);

/* fades models, characters or the lens flare to an alpha: notes where it starts */
void OccAlphaForwardStart(OccEntry *obj) {
    OccTween *s = &obj->params.tween;
    s32 val = -1;
    FieldActorModel *h = 0;
    TenantChr *t;
    FieldActor *p;

    switch (obj->params.tween.target) {
    case 0:
        h = FldObjGet(s->id);
        if (h != 0) {
            val = h->alpha;
        }
        break;
    case 1:
        t = ChrTenantGet(s->id);
        if (t != 0) {
            h = t->model;
            if (h != 0) {
                val = h->alpha;
            }
        }
        break;
    case 2:
        p = PartyGetMemberById(s->id);
        if (p != 0) {
            h = p->model;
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
        s->delta.f[1] = 0;
        s->delta.f[0] = s->to.f[0];
        s->delta.f[2] = 0;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        s->from[0] = val;
        s->count = 0;
        s->delta.f[0] = s->to.f[0] - (f32)val;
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

/* a frame of the fade: by steps (ease 0) or along the eased curve */
void OccAlphaUpdate(OccEntry *obj) {
    OccTween *a = &obj->params.tween;
    f32 v[4];
    s32 i;

    switch (a->ease) {
    case 0:
        if (obj->state == OCC_STATE_FORWARD) {
            v[0] = a->delta.f[0];
        } else {
            v[0] = -a->delta.f[0];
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
                TenantChr *e = ChrTenantGet(a->id + i);
                if (e != 0) {
                    e->model->alpha = e->model->alpha + v[0];
                }
            }
            break;
        case 2: {
            FieldActor *e = PartyGetMemberById(a->id);
            if (e != 0) {
                e->model->alpha = e->model->alpha + v[0];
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
        switch (obj->params.tween.target) {
        case 0:
            FldObjGet(a->id)->alpha = v[0];
            break;
        case 1:
            ChrTenantGet(a->id)->model->alpha = v[0];
            break;
        case 2:
            PartyGetMemberById(a->id)->model->alpha = v[0];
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

/* plays a motion on a model or character, frame by frame here or left to run (option 4) */
void OccMotionForwardStart(OccEntry *o) {
    OccMotion *s = &o->params.motion;
    FieldActorModel *m;
    TenantChr *t;
    FieldActor *p;

    switch (o->params.motion.target) {
    case 0:
        m = FldObjGet(s->id);
        if (m == 0) {
            OccEnd(o);
            return;
        }
        break;
    case 1:
        t = ChrTenantGet(s->id);
        {
            FieldActorModel *model;
            if (t == 0 || (model = t->model) == 0) {
                OccEnd(o);
                return;
            }
            m = model;
        }
        t->flags |= 0x40;
        break;
    case 2:
    case 3:
        if (s->target == 2) {
            p = PartyGetMemberById(s->id);
        } else {
            p = PartyMemberGet(s->id);
        }
        if (p == 0) {
            OccEnd(o);
            return;
        }
        m = p->model;
        p->attr |= 0x40;
        break;
    default:
        OccEnd(o);
        return;
    }
    if (o->flags & 0x800) {
        {
            s32 n;
            if (s->secondSet > 0) {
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
            if (s->secondSet > 0) {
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

/* advances the motion's frame until it has run its loops, unless something else changed the motion */
void OccMotionForward(OccEntry *o) {
    OccMotion *s = &o->params.motion;
    FieldActorModel *m;
    TenantChr *t;
    FieldActor *p;
    s32 n;

    m = s->model;
    if (o->flags & 0x800) {
        return;
    }
    if (s->secondSet > 0) {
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
        if (!(m->attr & MODEL_ATTR_PAUSED)) {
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
    } else if (!(m->attr & MODEL_ATTR_HOLD_END)) {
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
        TenantChr *c = ChrTenantGet(s->id);
        c->flags &= ~0x40;
        break;
    }
    case 2:
    case 3:
        if (s->target == 2) {
            p = PartyGetMemberById(s->id);
        } else {
            p = PartyMemberGet(s->id);
        }
        p->attr &= ~0x40;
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

/* stops, pauses, resumes or re-times a motion, or loads a table's motions */
void OccMotionCtrlForward(OccEntry *o) {
    OccMotionCtrl *s = &o->params.motionCtrl;
    TenantChr *e = 0;
    FieldActor *f = 0;
    FieldActorModel *m;
    RootStep step;
    s32 *r;

    switch (o->params.motionCtrl.action) {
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
        case OCC_MOTION_PAUSE:
            ChrObjSetFlagsOccOp(m, 0x100, 1);
            break;
        case OCC_MOTION_RESUME:
            ChrObjSetFlagsOccOp(m, 0x100, 0);
            break;
        case OCC_MOTION_STEP:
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
        case OCC_MOTION_STOP:
            ChrObjSetFlagsOccOp(m, 0x200, 0);
        case OCC_MOTION_END:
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
        case OCC_MOTION_SPEED:
            m->motSpeed = s->speed;
            break;
        }
        break;
    case 1:
        FieldMapKeptTablesLoad(s->table);
        NO_TAIL_CALL();
        break;
    }
}

/* shows one of a run of parts at a time: starts at either end */
void OccPartFlipStart(OccEntry *o) {
    OccPartFlip *s = &o->params.partFlip;
    s32 i;
    FieldModelPart *n;
    do {
        s->model = FldObjGet(o->params.partFlip.id);
    }
    while (0);
    if (s->model == 0) {
        OccEnd(o);
        return;
    }
    s->wait = s->period + 1;
    if (o->state == OCC_STATE_FORWARD) {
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
        if (n == NULL) {
            break;
        }
        if (s->cur != i) {
            n->flags |= MODEL_HIDDEN;
        } else {
            n->flags &= ~MODEL_HIDDEN;
        }
        i++;
    }
    ((s32 (*)(OccEntry *)) OccEnd)(o);
}

/* the next part after each period */
void OccPartFlipUpdate(OccEntry *o) {
    OccPartFlip *s = &o->params.partFlip;
    s32 i;
    FieldModelPart *n;

    if (s->wait > 0) {
        if (--s->wait != 0 || o->timer != 0) {
            o->timer++;
        }
    } else {
        s->wait = s->period;
        if (o->state == OCC_STATE_FORWARD) {
            s->cur++;
        } else {
            s->cur--;
        }
        for (i = s->first; i <= s->last; i++) {
            n = ChrModelFindPart(s->model, i);
            if (s->cur != i) {
                n->flags |= MODEL_HIDDEN;
            } else {
                n->flags &= ~MODEL_HIDDEN;
            }
        }
    }
}
