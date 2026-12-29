/* Occasion handlers: turning and scaling objects. */
#include "common.h"
#include "field_occ.h"
#include "field_gph.h"
#include "field_party.h"
#include "field_tenant.h"
#include "field_evtarea.h"

typedef f32 Vec4[4] __attribute__((aligned(16)));

FieldActorModel *FldObjGet(s32);
FieldModelPart *ChrModelFindPart(FieldActorModel *, s32);
void ChrObjGetRotationOccOp(void *, f32 *);
void ObjGetRotationOccOp(void *, f32 *);
EvtArea *EvtAreaGet(s32);
TenantChr *ChrTenantGet(s32);
FieldActor *PartyGetMemberById(s16);
FldBg *FldBgFindById(s16);
void FldLensFlareSetOn(s32);
void FldLensFlareGet(s16 *, s16 *, f32 *, f32 *);
void OccWrapDegrees3(f32 *);
void OccEnd(OccEntry *);
void ChrObjGetAngleOccOp(void *, s32 *);
void ChrObjSetAngleOccOp(void *, s32 *);
void ObjGetAngleOccOp(void *, s32 *);
void ObjSetAngleOccOp(void *, s32 *);
void ChrObjSetRotationOccOp(void *, f32 *);
void ObjSetRotationOccOp(void *, f32 *);
void FldLensFlareSet(f32 *);
void OccInterpVec(OccEntry *, f32 *);
void ChrObjGetScaleOccOp(void *, f32 *);
void ObjGetScaleOccOp(void *, f32 *);
void ChrObjSetScaleOccOp(void *, f32 *);
void ObjSetScaleOccOp(void *, f32 *);

/* notes where a turn starts, in degrees, and how far it goes */
void OccRotateForwardStart(OccEntry *o) {
    OccTween *s = &o->params.tween;
    f32 *from;

    o->timer = s->time;
    switch (s->ease) {
    case 0:
        {
            s32 a = s->to.i[0];
            s32 b = s->to.i[1];
            s32 c = s->to.i[2];
            s->delta.i[0] = a;
            s->delta.i[1] = b;
            s->delta.i[2] = c;
        }
        s->count = s->interval;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        switch (o->params.tween.target) {
        case OCC_TURN_OBJECT: {
            void *m = FldObjGet(s->id);
            if (m == 0) {
                goto fail;
            }
            if (o->flags & OCC_OPTION_1) {
                void *p = ChrModelFindPart(m, s->part);
                if (p == 0) {
                    goto fail;
                }
                from = s->from;
                ChrObjGetRotationOccOp(p, from);
            } else {
                from = s->from;
                ObjGetRotationOccOp(m, from);
            }
            break;
        }
        case OCC_TURN_AREA: {
            EvtArea *a = EvtAreaGet(s->id);
            if (a == 0) {
                goto fail;
            }
            from = s->from;
            s->from[0] = a->rot[0];
            s->from[1] = a->rot[1];
            s->from[2] = a->rot[2];
            break;
        }
        case OCC_TURN_TENANT: {
            TenantChr *c = ChrTenantGet(s->id);
            if (c == 0) {
                goto fail;
            }
            from = s->from;
            s->from[0] = (double)c->model->ang[0] * 360.0 * (1.0 / 65536.0);
            s->from[1] = (double)c->dir * 360.0 * (1.0 / 65536.0);
            s->from[2] = (double)c->model->ang[2] * 360.0 * (1.0 / 65536.0);
            break;
        }
        case OCC_TURN_CHARACTER:
        case OCC_TURN_PARTY_PLACE: {
            FieldActor *e;
            if (s->target == OCC_TURN_CHARACTER) {
                e = PartyGetMemberById(s->id);
            } else {
                e = PartyMemberGet(s->id);
            }
            if (e == 0) {
                goto fail;
            }
            from = s->from;
            s->from[0] = (double)e->model->ang[0] * 360.0 * (1.0 / 65536.0);
            s->from[1] = (double)e->direction * 360.0 * (1.0 / 65536.0);
            s->from[2] = (double)e->model->ang[2] * 360.0 * (1.0 / 65536.0);
            break;
        }
        case OCC_TURN_BG: {
            FldBg *f = FldBgFindById(s->id);
            if (f == 0) {
        fail:
                OccEnd(o);
                return;
            }
            from = s->from;
            s->from[0] = 0;
            s->from[1] = 0;
            s->from[2] = f->angle;
            break;
        }
        case OCC_TURN_LENS_FLARE: {
            f32 v[4];
            f32 w[4];
            s16 cam[2];
            from = s->from;
            FldLensFlareSetOn(0);
            FldLensFlareGet(&cam[0], &cam[1], v, w);
            s->from[0] = 0;
            s->from[2] = v[3];
            s->from[1] = 0;
            break;
        }
        default:
            from = s->from;
            break;
        }
        OccWrapDegrees3(from);
        s->delta.f[0] = s->to.f[0] - s->from[0];
        s->delta.f[1] = s->to.f[1] - s->from[1];
        s->delta.f[2] = s->to.f[2] - s->from[2];
        s->count = 0;
        break;
    }
}

static inline s32 DegToAng(f32 x) {
    return (s32)((double)x * 65536.0 / 360.0);
}

/* a frame of the turn: a step every interval (ease 0) or along the eased curve */
void OccRotateForward(OccEntry *o) {
    TenantChr *c;
    OccTween *s = &o->params.tween;
    Vec4 v;
    Vec4 eye1;
    Vec4 at1;
    s16 cam1[2];
    Vec4 at2;
    s16 cam2[2];
    void *model;
    FldBg *f;
    FieldActorModel *m2;
    EvtArea *a;
    f32 ang;
    s32 i;
    s32 k;

    switch (s->ease) {
    case 0:
        if (s->count > 0) {
            s->count--;
            o->timer++;
            break;
        }
        switch (o->params.tween.target) {
        case OCC_TURN_OBJECT:
            if (o->flags & OCC_OPTION_1) {
                model = FldObjGet(s->id);
                if (model == 0) {
                    return;
                }
                for (i = s->part; i <= s->last; i++) {
                    void *p = ChrModelFindPart(model, i);
                    if (p != 0) {
                        ChrObjGetAngleOccOp(p, (s32 *)v);
                        for (k = 0; k < 3; k++) {
                            if (s->delta.i[k] != 0) {
                                ((s32 *)v)[k] += s->delta.i[k];
                            }
                        }
                        ChrObjSetAngleOccOp(p, (s32 *)v);
                    }
                }
            } else {
                for (i = 0; i < s->last + 1; i++) {
                    void *n = FldObjGet(s->id + i);
                    if (n != 0) {
                        ObjGetAngleOccOp(n, (s32 *)v);
                        for (k = 0; k < 3; k++) {
                            if (s->delta.i[k] != 0) {
                                ((s32 *)v)[k] += s->delta.i[k];
                            }
                        }
                        ObjSetAngleOccOp(n, (s32 *)v);
                    }
                }
            }
            break;
        case OCC_TURN_AREA:
            for (i = 0; i < s->last + 1; i++) {
                a = EvtAreaGet(s->id + i);
                if (a != 0) {
                    for (k = 0; k < 3; k++) {
                        if (s->delta.i[k] != 0) {
                            a->rot[k] += s->delta.i[k];
                        }
                    }
                }
            }
            break;
        case OCC_TURN_TENANT:
            for (i = 0; i < s->last + 1; i++) {
                TenantChr *c = ChrTenantGet(s->id + i);
                FieldActorModel *m = c->model;
                m->ang[0] += s->delta.i[0];
                c->dir += s->delta.i[1];
                m->ang[2] += s->delta.i[2];
            }
            break;
        case OCC_TURN_CHARACTER:
        case OCC_TURN_PARTY_PLACE: {
            FieldActor *e;
            FieldActorModel *m;
            if (s->target == OCC_TURN_CHARACTER) {
                e = PartyGetMemberById(s->id);
            } else {
                e = PartyMemberGet(s->id);
            }
            if (e == 0) {
                goto fail;
            }
            m = e->model;
            m->ang[0] += s->delta.i[0];
            e->direction += s->delta.i[1];
            m->ang[2] += s->delta.i[2];
            break;
        }
        case OCC_TURN_BG:
            f = FldBgFindById(s->id);
            if (f == 0) {
                goto fail;
            }
            f->angle = (f32)((double)f->angle + (double)s->delta.i[2] * 360.0 * (1.0 / 65536.0));
            break;
        case OCC_TURN_LENS_FLARE:
            FldLensFlareSetOn(0);
            FldLensFlareGet(&cam1[0], &cam1[1], eye1, at1);
            ang = (double)s->to.i[2] * 360.0 * (1.0 / 65536.0);
            if (__builtin_fabsf(ang) >= 0.1) {
                eye1[3] += ang;
            }
            FldLensFlareSet(eye1);
            break;
        }
        s->count = s->interval;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        OccInterpVec(o, v);
        switch (o->params.tween.target) {
        case OCC_TURN_OBJECT: {
            void *h = FldObjGet(s->id);
            if (o->flags & OCC_OPTION_1) {
                ChrObjSetRotationOccOp(ChrModelFindPart(h, s->part), v);
            } else {
                ObjSetRotationOccOp(h, v);
            }
            break;
        }
        case OCC_TURN_AREA: {
            s32 *r;
            f32 *src;
            r = EvtAreaGet(s->id)->rot;
            src = v;
            for (k = 0; k < 3; k++) {
                *r++ = (s32)((double)*src++ * 65536.0 / 360.0);
            }
            break;
        }
        case OCC_TURN_TENANT: {
            TenantChr *c = ChrTenantGet(s->id);
            FieldActorModel *m = c->model;
            m->ang[0] = (s32)((double)v[0] * 65536.0 / 360.0);
            c->dir = (s32)((double)v[1] * 65536.0 / 360.0);
            c->model->ang[2] = (s32)((double)v[2] * 65536.0 / 360.0);
            break;
        }
        case OCC_TURN_CHARACTER:
        case OCC_TURN_PARTY_PLACE: {
            FieldActor *e;
            FieldActorModel *m;
            if (s->target == OCC_TURN_CHARACTER) {
                e = PartyGetMemberById(s->id);
            } else {
                e = PartyMemberGet(s->id);
            }
            m = e->model;
            m->ang[0] = (s32)((double)v[0] * 65536.0 / 360.0);
            e->direction = (s32)((double)v[1] * 65536.0 / 360.0);
            e->model->ang[2] = (s32)((double)v[2] * 65536.0 / 360.0);
            break;
        }
        case OCC_TURN_BG: {
            FldBg *g = FldBgFindById(s->id);
            if (g == 0) {
        fail:
                OccEnd(o);
                return;
            }
            g->angle += v[2];
            break;
        }
        case OCC_TURN_LENS_FLARE:
            FldLensFlareGet(&cam2[0], &cam2[1], eye1, at2);
            if (__builtin_fabsf(s->to.f[2]) >= 0.1) {
                eye1[3] = v[2];
            }
            FldLensFlareSet(eye1);
            break;
        }
        break;
    }
}

/* the same turn back */
void OccRotateBackwardStart(OccEntry *o) {
    OccTween *p = &o->params.tween;

    o->timer = p->time;
    if (p->ease == 0) {
        p->count = p->interval;
    }
}

/* a frame of the turn back */
void OccRotateBackward(OccEntry *o) {
    TenantChr *c;
    OccTween *s = &o->params.tween;
    Vec4 v;
    Vec4 eye1;
    Vec4 at1;
    s16 cam1[2];
    Vec4 at2;
    s16 cam2[2];
    void *model;
    FldBg *f;
    FieldActorModel *m2;
    EvtArea *a;
    f32 ang;
    s32 i;
    s32 k;

    switch (s->ease) {
    case 0:
        if (s->count > 0) {
            s->count--;
            o->timer++;
            break;
        }
        switch (o->params.tween.target) {
        case OCC_TURN_OBJECT:
            if (o->flags & OCC_OPTION_1) {
                model = FldObjGet(s->id);
                if (model == 0) {
                    return;
                }
                for (i = s->part; i <= s->last; i++) {
                    void *p = ChrModelFindPart(model, i);
                    if (p != 0) {
                        ChrObjGetAngleOccOp(p, (s32 *)v);
                        for (k = 0; k < 3; k++) {
                            if (s->delta.i[k] != 0) {
                                ((s32 *)v)[k] -= s->delta.i[k];
                            }
                        }
                        ChrObjSetAngleOccOp(p, (s32 *)v);
                    }
                }
            } else {
                for (i = 0; i < s->last + 1; i++) {
                    void *n = FldObjGet(s->id + i);
                    if (n != 0) {
                        ObjGetAngleOccOp(n, (s32 *)v);
                        for (k = 0; k < 3; k++) {
                            if (s->delta.i[k] != 0) {
                                ((s32 *)v)[k] -= s->delta.i[k];
                            }
                        }
                        ObjSetAngleOccOp(n, (s32 *)v);
                    }
                }
            }
            break;
        case OCC_TURN_AREA:
            for (i = 0; i < s->last + 1; i++) {
                a = EvtAreaGet(s->id + i);
                if (a != 0) {
                    for (k = 0; k < 3; k++) {
                        if (s->delta.i[k] != 0) {
                            a->rot[k] -= s->delta.i[k];
                        }
                    }
                }
            }
            break;
        case OCC_TURN_TENANT:
            for (i = 0; i < s->last + 1; i++) {
                TenantChr *c = ChrTenantGet(s->id + i);
                FieldActorModel *m = c->model;
                m->ang[0] -= s->delta.i[0];
                c->dir -= s->delta.i[1];
                m->ang[2] -= s->delta.i[2];
            }
            break;
        case OCC_TURN_CHARACTER:
        case OCC_TURN_PARTY_PLACE: {
            FieldActor *e;
            FieldActorModel *m;
            if (s->target == OCC_TURN_CHARACTER) {
                e = PartyGetMemberById(s->id);
            } else {
                e = PartyMemberGet(s->id);
            }
            m = e->model;
            m->ang[0] -= s->delta.i[0];
            e->direction -= s->delta.i[1];
            m->ang[2] -= s->delta.i[2];
            break;
        }
        case OCC_TURN_BG:
            f = FldBgFindById(s->id);
            if (f == 0) {
                goto fail;
            }
            f->angle = (f32)((double)f->angle + (double)s->delta.i[2] * 360.0 * (1.0 / 65536.0));
            break;
        case OCC_TURN_LENS_FLARE:
            FldLensFlareGet(&cam1[0], &cam1[1], eye1, at1);
            ang = (double)s->to.i[2] * 360.0 * (1.0 / 65536.0);
            if (__builtin_fabsf(ang) >= 0.1) {
                eye1[3] -= ang;
            }
            FldLensFlareSet(eye1);
            break;
        }
        s->count = s->interval;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        OccInterpVec(o, v);
        switch (o->params.tween.target) {
        case OCC_TURN_OBJECT: {
            void *h = FldObjGet(s->id);
            if (o->flags & OCC_OPTION_1) {
                ChrObjSetRotationOccOp(ChrModelFindPart(h, s->part), v);
            } else {
                ObjSetRotationOccOp(h, v);
            }
            break;
        }
        case OCC_TURN_AREA: {
            s32 *r;
            f32 *src;
            r = EvtAreaGet(s->id)->rot;
            src = v;
            for (k = 0; k < 3; k++) {
                *r++ = (s32)((double)*src++ * 65536.0 / 360.0);
            }
            break;
        }
        case OCC_TURN_TENANT: {
            TenantChr *c = ChrTenantGet(s->id);
            FieldActorModel *m = c->model;
            m->ang[0] = (s32)((double)v[0] * 65536.0 / 360.0);
            c->dir = (s32)((double)v[1] * 65536.0 / 360.0);
            c->model->ang[2] = (s32)((double)v[2] * 65536.0 / 360.0);
            break;
        }
        case OCC_TURN_CHARACTER:
        case OCC_TURN_PARTY_PLACE: {
            FieldActor *e;
            FieldActorModel *m;
            if (s->target == OCC_TURN_CHARACTER) {
                e = PartyGetMemberById(s->id);
            } else {
                e = PartyMemberGet(s->id);
            }
            m = e->model;
            m->ang[0] = (s32)((double)v[0] * 65536.0 / 360.0);
            e->direction = (s32)((double)v[1] * 65536.0 / 360.0);
            e->model->ang[2] = (s32)((double)v[2] * 65536.0 / 360.0);
            break;
        }
        case OCC_TURN_BG: {
            FldBg *g = FldBgFindById(s->id);
            if (g == 0) {
        fail:
                OccEnd(o);
                return;
            }
            g->angle += v[2];
            break;
        }
        case OCC_TURN_LENS_FLARE:
            FldLensFlareGet(&cam2[0], &cam2[1], eye1, at2);
            if (__builtin_fabsf(s->to.f[2]) >= 0.1) {
                eye1[3] = v[2];
            }
            FldLensFlareSet(eye1);
            break;
        }
        break;
    }
}

/* notes where a scaling starts and how far it goes */
void OccScaleForwardStart(OccEntry *obj) {
    OccTween *s = (OccTween *)((u8 *)(obj) + 0x20);
    FieldActorModel *e;
    FieldModelPart *e2;
    EvtArea *e3;
    FldBg *e4;

    obj->timer = s->time;
    switch (s->ease) {
    case 0:
        s->delta.f[0] = s->to.f[0];
        s->delta.f[1] = s->to.f[1];
        s->delta.f[2] = s->to.f[2];
        s->count = s->interval;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        switch (((OccTween *)((u8 *)(obj) + 0x20))->target) {
        case OCC_SCALE_OBJECT:
            e = FldObjGet(s->id);
            if (e == 0) {
                OccEnd(obj);
                return;
            }
            if (obj->flags & OCC_OPTION_1) {
                e2 = ChrModelFindPart(e, s->part);
                if (e2 == 0) {
                    OccEnd(obj);
                    return;
                }
                ChrObjGetScaleOccOp(e2, s->from);
            } else {
                ObjGetScaleOccOp(e, s->from);
            }
            break;
        case OCC_SCALE_AREA:
            e3 = EvtAreaGet(s->id);
            if (e3 == 0) {
                OccEnd(obj);
                return;
            }
            s->from[0] = e3->scale[0];
            s->from[1] = e3->scale[1];
            s->from[2] = e3->scale[2];
            break;
        case OCC_SCALE_BG:
            e4 = FldBgFindById(s->id);
            if (e4 == 0) {
                OccEnd(obj);
                return;
            }
            s->from[0] = e4->scale[1];
            s->from[1] = 0;
            s->from[2] = 0;
            break;
        }
        s->delta.f[0] = s->to.f[0] - s->from[0];
        s->delta.f[1] = s->to.f[1] - s->from[1];
        s->delta.f[2] = s->to.f[2] - s->from[2];
        s->count = 0;
        break;
    }
}

/* a frame of the scaling */
void OccScaleForward(OccEntry *o) {
    OccTween *s = &o->params.tween;
    Vec4 v;
    void *model;
    EvtArea *a;
    FldBg *f;
    s32 i;
    s32 k;

    switch (s->ease) {
    case 0:
        if (s->count > 0) {
            s->count--;
            o->timer++;
            break;
        }
        switch (o->params.tween.target) {
        case OCC_SCALE_OBJECT:
            if (o->flags & OCC_OPTION_1) {
                model = FldObjGet(s->id);
                if (model == 0) {
                    return;
                }
                for (i = s->part; i <= s->last; i++) {
                    void *p = ChrModelFindPart(model, i);
                    if (p != 0) {
                        ChrObjGetScaleOccOp(p, v);
                        for (k = 0; k < 3; k++) {
                            if (s->delta.f[k] != 0.0f) {
                                v[k] += s->delta.f[k];
                            }
                        }
                        ChrObjSetScaleOccOp(p, v);
                    }
                }
            } else {
                for (i = 0; i < s->last + 1; i++) {
                    void *n = FldObjGet(s->id + i);
                    if (n != 0) {
                        ObjGetScaleOccOp(n, v);
                        for (k = 0; k < 3; k++) {
                            if (s->delta.f[k] != 0.0f) {
                                v[k] += s->delta.f[k];
                            }
                        }
                        ObjSetScaleOccOp(n, v);
                    }
                }
            }
            break;
        case OCC_SCALE_AREA:
            for (i = 0; i < s->last + 1; i++) {
                a = EvtAreaGet(s->id + i);
                if (a != 0) {
                    a->scale[0] += s->delta.f[0];
                    a->scale[1] += s->delta.f[1];
                    a->scale[2] += s->delta.f[2];
                }
            }
            /* no break, as in the original */
        case OCC_SCALE_BG:
            f = FldBgFindById(s->id);
            f->scale[1] += s->delta.f[0];
            break;
        }
        for (k = 0; k < 3; k++) {
            if (s->delta.f[k] != 0.0f) {
                s->delta.f[k] += s->accel;
            }
        }
        s->count = s->interval;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        OccInterpVec(o, v);
        switch (o->params.tween.target) {
        case OCC_SCALE_OBJECT: {
            void *h = FldObjGet(s->id);
            if (o->flags & OCC_OPTION_1) {
                ChrObjSetScaleOccOp(ChrModelFindPart(h, s->part), v);
            } else {
                ObjSetScaleOccOp(h, v);
            }
            break;
        }
        case OCC_SCALE_AREA:
            {
                f32 *d = EvtAreaGet(s->id)->scale;
                f32 *src = v;
                *d++ = *src++;
                *d++ = *src++;
                *d++ = *src++;
            }
            break;
        case OCC_SCALE_BG:
            f = FldBgFindById(s->id);
            f->scale[1] = v[0];
            break;
        }
        break;
    }
}

/* the same scaling back */
void OccScaleBackwardStart(OccEntry *o) {
    OccTween *p = &o->params.tween;

    if (FldObjGet(p->id) == 0) {
        o->state = 0;
        o->flags &= 0xFFCF;
    } else {
        o->timer = p->time;
        if (p->ease == 0) {
            p->count = p->interval;
        }
    }
}

/* a frame of the scaling back */
void OccScaleBackward(OccEntry *o) {
    OccTween *s = &o->params.tween;
    Vec4 v;
    void *model;
    EvtArea *a;
    FldBg *f;
    s32 i;
    s32 k;

    switch (s->ease) {
    case 0:
        if (s->count > 0) {
            s->count--;
            o->timer++;
            break;
        }
        for (k = 0; k < 3; k++) {
            if (s->delta.f[k] != 0.0f) {
                s->delta.f[k] -= s->accel;
            }
        }
        switch (s->target) {
        case OCC_SCALE_OBJECT:
            if (o->flags & OCC_OPTION_1) {
                model = FldObjGet(s->id);
                if (model == 0) {
                    return;
                }
                for (i = s->part; i <= s->last; i++) {
                    void *p = ChrModelFindPart(model, i);
                    if (p != 0) {
                        ChrObjGetScaleOccOp(p, v);
                        for (k = 0; k < 3; k++) {
                            if (s->delta.f[k] != 0.0f) {
                                v[k] -= s->delta.f[k];
                            }
                        }
                        ChrObjSetScaleOccOp(p, v);
                    }
                }
            } else {
                for (i = 0; i < s->last + 1; i++) {
                    void *n = FldObjGet(s->id + i);
                    if (n == 0) {
                        return;
                    }
                    ObjGetScaleOccOp(n, v);
                    for (k = 0; k < 3; k++) {
                        if (s->delta.f[k] != 0.0f) {
                            v[k] -= s->delta.f[k];
                        }
                    }
                    ObjSetScaleOccOp(n, v);
                }
            }
            break;
        case OCC_SCALE_AREA:
            for (i = 0; i < s->last + 1; i++) {
                a = EvtAreaGet(s->id + i);
                if (a != 0) {
                    a->scale[0] -= s->delta.f[0];
                    a->scale[1] -= s->delta.f[1];
                    a->scale[2] -= s->delta.f[2];
                }
            }
            /* no break, as in the original */
        case OCC_SCALE_BG:
            f = FldBgFindById(s->id);
            f->scale[1] -= s->delta.f[0];
            break;
        }
        s->count = s->interval;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        OccInterpVec(o, v);
        switch (o->params.tween.target) {
        case OCC_SCALE_OBJECT: {
            void *h = FldObjGet(s->id);
            if (o->flags & OCC_OPTION_1) {
                ChrObjSetScaleOccOp(ChrModelFindPart(h, s->part), v);
            } else {
                ObjSetScaleOccOp(h, v);
            }
            break;
        }
        case OCC_SCALE_AREA:
            {
                f32 *d = EvtAreaGet(s->id)->scale;
                f32 *src = v;
                *d++ = *src++;
                *d++ = *src++;
                *d++ = *src++;
            }
            break;
        case OCC_SCALE_BG:
            f = FldBgFindById(s->id);
            f->scale[1] = v[0];
            break;
        }
        break;
    }
}
