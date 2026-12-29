/* Occasion handlers: fog, frame and texture animation, lights and UV scrolling. */
#include "common.h"
#include "field_occ.h"
#include "field_gph.h"
#include "field_light.h"
#include "field_party.h"
#include "field_tenant.h"

typedef struct {
    s32 on;
    f32 amount;
    f32 haze;
    s32 color;
} ScreenFadeRecord;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} VuVec3;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} VuVec4;

/* what a light was, for a later command to put back */
typedef struct {
    f32 color[3];
    f32 range[2];
    f32 intensity[2];
    f32 angles[2];
} LightSave;

void FadeGet(s32 *, f32 *);
void FogGetColor(s32 *);
void FogGetRange(f32 *, f32 *, f32 *, f32 *);
ScreenFadeRecord *ScreenFadeGetRecord(s32);
void FadeSet(s32, f32);
void FogSetColor(s32);
void FogSetRange(f32, f32, f32, f32);
void *FldObjGet(s32);
s32 ChrModelSwapTexture(void *, s32, s32);
extern FieldLight *FldPointLightGet(s16);
void OccEnd(struct OccEntry *);
extern void OccRotToVecStub(VuVec3 *, VuVec3 *);
extern LightSave occLightSaveSlots[];
extern void OccInterpVec(OccEntry *, VuVec3 *);
extern void OccVecToRotStub(VuVec3 *, VuVec3 *);
FieldModelPart *ChrModelGetPartByIndex(void *, s32);
FieldModelPart *ChrModelFindPart(void *, s32);
void ChrObjSetFlags2OccOp(FieldModelPart *, s32, s32);
extern TenantChr *ChrTenantGet(s32);
extern FieldActor *PartyGetMemberById(s32);
extern void PartTexAttach(void *, s32, FieldActorModel *);
extern void PartTexDetach(void *, s32, FieldActorModel *);

/* fades the screen's colour (mode 0), the fog (1) or a screen fade's record (2): notes where it starts */
void OccFogFadeForwardStart(OccEntry *o) {
    OccFogFade *s = &o->params.fogFade;
    f32 range[4];
    f32 z[4];
    s32 c;
    ScreenFadeRecord *h;

    switch (s->mode) {
    case 0:
        FadeGet(&c, range);
        range[1] = 0;
        z[0] = 0;
        z[1] = 0;
        break;
    case 1:
        FogGetColor(&c);
        FogGetRange(z, range, &z[1], &range[1]);
        break;
    case 2:
        h = ScreenFadeGetRecord(1);
        h->on = 1;
        range[0] = h->amount;
        range[1] = 0;
        z[0] = 0;
        z[1] = 0;
        h->haze = s->haze;
        c = h->color;
        break;
    }
    o->timer = s->time;
    s->count = 0;
    s->colorFrom[0] = (c >> 16) & 0xFF;
    s->colorFrom[1] = (c >> 8) & 0xFF;
    s->colorFrom[2] = c & 0xFF;
    s->rangeFrom[0] = range[0];
    s->rangeFrom[1] = range[1];
    s->zFrom[0] = z[0];
    s->zFrom[1] = z[1];
    s->colorStep[0] = (f32)s->to[0] - (f32)s->colorFrom[0];
    s->colorStep[1] = (f32)s->to[1] - (f32)s->colorFrom[1];
    s->colorStep[2] = (f32)s->to[2] - (f32)s->colorFrom[2];
    s->rangeStep[0] = s->range[0] - range[0];
    s->rangeStep[1] = s->range[1] - range[1];
    s->zStep[0] = s->z[0] - z[0];
    s->zStep[1] = s->z[1] - z[1];
}

/* a frame of the fade */
void OccFogFadeForward(OccEntry *o) {
    OccFogFade *s = &o->params.fogFade;
    s32 color;
    f32 r;
    s32 cr, cg, cb;
    f32 range[4];
    f32 z[4];
    ScreenFadeRecord *h;

    s->count++;
    r = (f32)s->count / (f32)s->time;
    cr = s->colorFrom[0] + (s32)(s->colorStep[0] * r);
    cg = s->colorFrom[1] + (s32)(s->colorStep[1] * r);
    cb = s->colorFrom[2] + (s32)(s->colorStep[2] * r);
    range[0] = s->rangeFrom[0] + s->rangeStep[0] * r;
    range[1] = s->rangeFrom[1] + s->rangeStep[1] * r;
    z[0] = s->zFrom[0] + s->zStep[0] * r;
    z[1] = s->zFrom[1] + s->zStep[1] * r;
    color = (cr << 16) + (cg << 8) + cb;
    switch (s->mode) {
    case 0:
        if (s->count == s->time) {
            FadeSet(s->color, s->range[0]);
        } else {
            FadeSet(s->color, range[0]);
        }
        break;
    case 1:
        if (s->count == s->time) {
            FogSetColor(s->color);
            FogSetRange(s->z[0], s->range[0], s->z[1], s->range[1]);
        } else {
            FogSetColor(color);
            FogSetRange(z[0], range[0], z[1], range[1]);
        }
        break;
    case 2:
        h = ScreenFadeGetRecord(1);
        if (s->count == s->time) {
            h->color = s->color;
            h->amount = s->range[0];
        } else {
            h->amount = range[0];
            h->color = s->color;
        }
        break;
    }
}

/* a model's frame animation: its frames are the textures after the one it swaps */
void OccFrameAnimForwardStart(OccEntry *o) {
    OccFrameAnim *p = &o->params.frameAnim;
    void *model = FldObjGet(p->id);

    if (model == 0) {
        OccEnd(o);
        return;
    }
    o->timer = 1;
    p->wait = 0;
    p->loop = p->texture + 1;
    p->end = p->texture + p->count;
    p->frame = p->texture + p->start + 1;
    ChrModelSwapTexture(model, p->texture, p->frame);
}

/* the next frame after each delay, looping while bit 0x40 of the flags is clear */
void OccTexAnimForward(OccEntry *o) {
    OccFrameAnim *p = &o->params.frameAnim;
    void *model = FldObjGet(p->id);

    if (p->wait > 0) {
        p->wait--;
        o->timer = 1;
    } else if ((u32)p->frame < (u32)p->end) {
        p->wait = p->delay;
        ChrModelSwapTexture(model, p->frame, p->frame + 1);
        o->timer = 1;
        p->frame++;
    } else if (p->frame == p->end && !(o->flags & 0x40)) {
        p->wait = p->delay;
        ChrModelSwapTexture(model, p->frame, p->loop);
        o->timer = 1;
        p->frame = p->loop;
    } else {
        o->timer = 0;
    }
}

/* starts from the last frame */
void OccFrameAnimBackwardStart(OccEntry *o) {
    OccFrameAnim *p = &o->params.frameAnim;

    o->timer = 1;
    p->wait = 0;
    p->frame = p->end;
}

/* a frame back, to the loop's start */
void OccFrameAnimBackward(OccEntry *o) {
    OccFrameAnim *p = &o->params.frameAnim;
    void *model = FldObjGet(p->id);

    if (p->wait > 0) {
        p->wait--;
        o->timer = 1;
    } else {
        u32 frame = p->frame;

        if ((u32)p->loop < frame) {
            p->wait = p->delay;
            ChrModelSwapTexture(model, frame, frame - 1);
            o->timer = 1;
            p->frame--;
        } else {
            o->timer = 0;
        }
    }
}

/* notes where a light's change starts and ends; save 1 keeps the old value, save 2 goes back to it */
void OccLightForwardStart(OccEntry *obj) {
    OccTween *a = &obj->params.tween;
    VuVec4 r;
    FieldLight *e;
    LightSave *m;

    e = FldPointLightGet(a->id);
    if (e == NULL) {
        OccEnd(obj);
        return;
    }
    m = NULL;
    if (a->save == 1 && a->id < 16) {
        m = &occLightSaveSlots[a->id];
    }
    obj->timer = a->time;
    switch (a->ease) {
    case 0:
        a->delta.f[0] = a->to.f[0];
        a->delta.f[1] = a->to.f[1];
        a->delta.f[2] = a->to.f[2];
        break;
    case 1 ... 4:
        switch (a->target) {
        case 0:
            a->from[0] = e->color[0];
            a->from[1] = e->color[1];
            a->from[2] = e->color[2];
            if (m != NULL) {
                m->color[0] = e->color[0];
                m->color[1] = e->color[1];
                m->color[2] = e->color[2];
            }
            break;
        case 1:
            a->from[0] = e->range[0];
            a->from[1] = e->range[1];
            if (m != NULL) {
                m->range[0] = e->range[0];
                m->range[1] = e->range[1];
            }
            break;
        case 2:
            a->from[0] = e->intensity[0];
            a->from[1] = e->intensity[1];
            if (m != NULL) {
                m->intensity[0] = e->intensity[0];
                m->intensity[1] = e->intensity[1];
            }
            break;
        case 3:
            r.x = -e->direction[0];
            r.y = -e->direction[1];
            r.z = -e->direction[2];
            OccRotToVecStub(&r, a->from);
            if (m != NULL) {
                m->angles[0] = a->from[0];
                m->angles[1] = a->from[1];
            }
            break;
        }
        if (a->save == 2 && a->id < 16) {
            m = &occLightSaveSlots[a->id];
            switch (a->target) {
            case 0:
                a->to.f[0] = m->color[0];
                a->to.f[1] = m->color[1];
                a->to.f[2] = m->color[2];
                break;
            case 1:
                a->to.f[0] = m->range[0];
                a->to.f[1] = m->range[1];
                a->to.f[2] = 0.0f;
                break;
            case 2:
                a->to.f[0] = m->intensity[0];
                a->to.f[1] = m->intensity[1];
                a->to.f[2] = 0.0f;
                break;
            case 3:
                a->to.f[0] = m->angles[0];
                a->to.f[1] = m->angles[1];
                a->to.f[2] = 0.0f;
                break;
            }
        }
        a->delta.f[0] = a->to.f[0] - a->from[0];
        a->count = 0;
        a->delta.f[1] = a->to.f[1] - a->from[1];
        a->delta.f[2] = a->to.f[2] - a->from[2];
        break;
    }
}

/* a frame of a light's change: by steps (ease 0) or along the eased curve */
void OccLightUpdate(OccEntry *command) {
    OccTween *change = &command->params.tween;
    FieldLight *light = FldPointLightGet(change->id);
    VuVec3 value;
    VuVec3 angles;
    VuVec3 polar;

    switch (change->ease) {
    case 0:
        if (command->state == 4) {
            value.x = change->delta.f[0];
            value.y = change->delta.f[1];
            value.z = change->delta.f[2];
        } else {
            value.x = -change->delta.f[0];
            value.y = -change->delta.f[1];
            value.z = -change->delta.f[2];
        }
        switch (change->target) {
        case 0:
            light->color[0] += value.x;
            light->color[1] += value.y;
            light->color[2] += value.z;
            break;
        case 1:
            light->range[0] += value.x;
            light->range[1] += value.y;
            break;
        case 2:
            light->intensity[0] += value.x;
            light->intensity[1] += value.y;
            break;
        case 3:
            angles.x = -light->direction[0];
            angles.y = -light->direction[1];
            angles.z = -light->direction[2];
            OccRotToVecStub(&angles, &polar);
            polar.x += value.x;
            polar.y += value.y;
            OccVecToRotStub(&polar, &angles);
            light->direction[0] = angles.x;
            light->direction[1] = angles.y;
            light->direction[2] = angles.z;
            break;
        }
        break;
    case 1 ... 4:
        OccInterpVec(command, &value);
        switch (command->params.tween.target) {
        case 0:
            light->color[0] = value.x;
            light->color[1] = value.y;
            light->color[2] = value.z;
            break;
        case 1:
            light->range[0] = value.x;
            light->range[1] = value.y;
            break;
        case 2:
            light->intensity[0] = value.x;
            light->intensity[1] = value.y;
            break;
        case 3:
            OccVecToRotStub(&value, &angles);
            light->direction[0] = angles.x;
            light->direction[1] = angles.y;
            light->direction[2] = angles.z;
            break;
        }
        break;
    }
}

/* takes as long backwards */
void OccLightBackwardStart(OccEntry *o) {
    o->timer = o->params.tween.time;
}

void OccUvScrollForwardStart(OccEntry *o) {
    o->timer = 1;
}

/* sets or stops the texture scrolling of a model's parts */
void OccUvScrollForward(OccEntry *o) {
    OccUvScroll *a = &o->params.uvScroll;
    void *m;
    s32 i;
    FieldModelPart *part;

    m = FldObjGet(o->params.uvScroll.id);
    if (m == 0) {
        return;
    }
    if (a->part == 0 && a->last == 0) {
        part = ChrModelGetPartByIndex(m, 0);
        for (i = 0; part != 0;) {
            if (a->u != 0.0f || a->v != 0.0f) {
                ChrObjSetFlags2OccOp(part, 0x82, 1);
                part->shade.scroll.u = a->u;
                part->shade.scroll.v = a->v;
            } else {
                ChrObjSetFlags2OccOp(part, 0x80, 0);
                part->shade.scroll.u = 0;
                part->shade.scroll.v = 0;
                if (!(part->attr >> 2)) {
                    ChrObjSetFlags2OccOp(part, 2, 0);
                }
            }
            i++;
            part = ChrModelGetPartByIndex(m, i);
        }
    } else {
        for (i = a->part; i <= a->last; i++) {
            part = ChrModelFindPart(m, i);
            if (part != 0) {
                if (a->u != 0.0f || a->v != 0.0f) {
                    ChrObjSetFlags2OccOp(part, 0x82, 1);
                    part->shade.scroll.u = a->u;
                    part->shade.scroll.v = a->v;
                } else {
                    ChrObjSetFlags2OccOp(part, 0x80, 0);
                    part->shade.scroll.u = 0;
                    part->shade.scroll.v = 0;
                    if (!(part->attr >> 2)) {
                        ChrObjSetFlags2OccOp(part, 2, 0);
                    }
                }
            }
        }
    }
}

/* hangs a model on a part of an object, a tenant or a party member, or takes it off */
void OccPartTexAttachForward(OccEntry *o) {
    OccPartTexAttach *args = &o->params.attach;
    void *model;
    FieldActorModel *prop;

    switch (args->kind) {
    case OCC_WHO_OBJECT:
        model = FldObjGet(args->owner);
        if (model == 0) {
            return;
        }
        break;
    case OCC_WHO_TENANT: {
        TenantChr *actor = ChrTenantGet(args->owner);

        if (actor == 0) {
            return;
        }
        model = actor->model;
        break;
    }
    case OCC_WHO_PARTY: {
        FieldActor *slot = PartyGetMemberById(args->owner);

        if (slot == 0) {
            return;
        }
        model = slot->model;
        break;
    }
    default:
        return;
    }
    prop = FldObjGet(args->prop);
    if (prop != 0) {
        switch (args->attach) {
        case OCC_ATTACH_ON:
            prop->attr |= 2;
            PartTexAttach(model, args->bone, prop);
            break;
        case OCC_ATTACH_OFF:
            prop->attr &= ~2;
            PartTexDetach(model, args->bone, prop);
            break;
        }
    }
}
