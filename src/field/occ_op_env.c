/* Occasion handlers: fog, frame and texture animation, lights and UV scrolling. */
#include "common.h"
#include "field_occ.h"
#include "field_party.h"
#include "field_tenant.h"

typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    s32 color;
} Haze;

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

typedef struct {
    u8 unk0[0x10];
    f32 dir[3];
    f32 range[3];
    f32 color[3];
    u8 unk34[0x8];
    f32 intensity[2];
} GphLight;

typedef struct {
    VuVec3 pos;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
} Mark;

typedef struct {
    f32 x;
    f32 y;
} Vec2;

typedef struct {
    u8 unk0[0x10];
    VuVec3 angles;
    Vec2 unk1C;
    u8 unk24[0x4];
    VuVec3 position;
    u8 unk34[0x8];
    Vec2 unk3C;
} FldLightRec;

typedef struct {
    s16 kind;
    s16 frame;
    s16 unk4;
    u8 unk6[0x2A];
    VuVec3 offset;
} Change;

typedef struct {
    u8 unk0[0x38];
    u16 flags;
    u16 pad3A;
    f32 u;
    f32 v;
} UvPart;

typedef struct {
    s16 id;
    s16 part;
    s16 last;
    s16 unk6;
    f32 u;
    f32 v;
} OccUv;

typedef struct {
    s16 attach;
    s16 kind;
    s16 owner;
    s16 bone;
    s16 prop;
} Attach;

/* the occasion as the handlers that attach textures and change lights see it */
typedef struct {
    u8 unk0[0x2];
    s16 sign;
    u8 unk4[0x1C];
    union {
        Change change;
        Attach args;
    } u;
} Command;

void FadeGet(s32 *, f32 *);
void FogGetColor(s32 *);
void FogGetRange(f32 *, f32 *, f32 *, f32 *);
Haze *ScreenFadeGetRecord(s32);
void FadeSet(s32, f32);
void FogSetColor(s32);
void FogSetRange(f32, f32, f32, f32);
void *FldObjGet(s32);
s32 ChrModelSwapTexture(void *, s32, s32);
extern FldLightRec *FldPointLightGet(s16);
void OccEnd(struct OccEntry *);
extern void OccRotToVecStub(VuVec3 *, VuVec3 *);
extern Mark occLightSaveSlots[];
extern void OccInterpVec(Command *, VuVec3 *);
extern void OccVecToRotStub(VuVec3 *, VuVec3 *);
UvPart *ChrModelGetPartByIndex(void *, s32);
UvPart *ChrModelFindPart(void *, s32);
void ChrObjSetFlags2OccOp(UvPart *, s32, s32);
extern TenantChr *ChrTenantGet(s32);
extern FieldActor *PartyGetMemberById(s32);
extern void PartTexAttach(void *, s32, FieldActorModel *);
extern void PartTexDetach(void *, s32, FieldActorModel *);

void OccFogFadeForwardStart(OccEntry *o) {
    OccFogFade *s = &o->params.fogFade;
    f32 range[4];
    f32 z[4];
    s32 c;
    Haze *h;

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
        h->unk0 = 1;
        range[0] = h->unk4;
        range[1] = 0;
        z[0] = 0;
        z[1] = 0;
        h->unk8 = s->haze;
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

void OccFogFadeForward(OccEntry *o) {
    OccFogFade *s = &o->params.fogFade;
    s32 color;
    f32 r;
    s32 cr, cg, cb;
    f32 range[4];
    f32 z[4];
    Haze *h;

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
            h->unk4 = s->range[0];
        } else {
            h->unk4 = range[0];
            h->color = s->color;
        }
        break;
    }
}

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

void OccFrameAnimBackwardStart(OccEntry *o) {
    OccFrameAnim *p = &o->params.frameAnim;

    o->timer = 1;
    p->wait = 0;
    p->frame = p->end;
}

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

void OccLightForwardStart(s16 *arg0) {
    OccEntry *obj = (OccEntry *)arg0;
    OccTween *a = (( OccTween *)((u8 *)(obj) + 0x20));
    VuVec4 r;
    GphLight *e;
    Mark *m;

    e = FldPointLightGet(a->id);
    if (e == ((void *)0)) {
        OccEnd(obj);
        return;
    }
    m = ((void *)0);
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
            if (m != ((void *)0)) {
                m->pos.x = e->color[0];
                m->pos.y = e->color[1];
                m->pos.z = e->color[2];
            }
            break;
        case 1:
            a->from[0] = e->range[0];
            a->from[1] = e->range[1];
            if (m != ((void *)0)) {
                m->unkC = e->range[0];
                m->unk10 = e->range[1];
            }
            break;
        case 2:
            a->from[0] = e->intensity[0];
            a->from[1] = e->intensity[1];
            if (m != ((void *)0)) {
                m->unk14 = e->intensity[0];
                m->unk18 = e->intensity[1];
            }
            break;
        case 3:
            r.x = -e->dir[0];
            r.y = -e->dir[1];
            r.z = -e->dir[2];
            OccRotToVecStub(&r, a->from);
            if (m != ((void *)0)) {
                m->unk1C = a->from[0];
                m->unk20 = a->from[1];
            }
            break;
        }
        if (a->save == 2 && a->id < 16) {
            m = &occLightSaveSlots[a->id];
            switch (a->target) {
            case 0:
                a->to.f[0] = m->pos.x;
                a->to.f[1] = m->pos.y;
                a->to.f[2] = m->pos.z;
                break;
            case 1:
                a->to.f[0] = m->unkC;
                a->to.f[1] = m->unk10;
                a->to.f[2] = 0.0f;
                break;
            case 2:
                a->to.f[0] = m->unk14;
                a->to.f[1] = m->unk18;
                a->to.f[2] = 0.0f;
                break;
            case 3:
                a->to.f[0] = m->unk1C;
                a->to.f[1] = m->unk20;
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

/* Moves or places part of a camera, as a script command says. */
void OccLightUpdate(Command *command) {
    Change *change = &command->u.change;
    FldLightRec *camera = FldPointLightGet(change->unk4);
    VuVec3 value;
    VuVec3 angles;
    VuVec3 polar;

    switch (change->frame) {
    case 0:
        if (command->sign == 4) {
            value.x = change->offset.x;
            value.y = change->offset.y;
            value.z = change->offset.z;
        } else {
            value.x = -change->offset.x;
            value.y = -change->offset.y;
            value.z = -change->offset.z;
        }
        switch (change->kind) {
        case 0:
            camera->position.x += value.x;
            camera->position.y += value.y;
            camera->position.z += value.z;
            break;
        case 1:
            camera->unk1C.x += value.x;
            camera->unk1C.y += value.y;
            break;
        case 2:
            camera->unk3C.x += value.x;
            camera->unk3C.y += value.y;
            break;
        case 3:
            angles.x = -camera->angles.x;
            angles.y = -camera->angles.y;
            angles.z = -camera->angles.z;
            OccRotToVecStub(&angles, &polar);
            polar.x += value.x;
            polar.y += value.y;
            OccVecToRotStub(&polar, &angles);
            camera->angles.x = angles.x;
            camera->angles.y = angles.y;
            camera->angles.z = angles.z;
            break;
        }
        break;
    case 1 ... 4:
        OccInterpVec(command, &value);
        switch (command->u.change.kind) {
        case 0:
            camera->position.x = value.x;
            camera->position.y = value.y;
            camera->position.z = value.z;
            break;
        case 1:
            camera->unk1C.x = value.x;
            camera->unk1C.y = value.y;
            break;
        case 2:
            camera->unk3C.x = value.x;
            camera->unk3C.y = value.y;
            break;
        case 3:
            OccVecToRotStub(&value, &angles);
            camera->angles.x = angles.x;
            camera->angles.y = angles.y;
            camera->angles.z = angles.z;
            break;
        }
        break;
    }
}

void OccLightBackwardStart(OccEntry *o) {
    o->timer = o->params.tween.time;
}

void OccUvScrollForwardStart(OccEntry *o) {
    o->timer = 1;
}

void OccUvScrollForward(u8 *arg0) {
    OccUv *a = (OccUv *)(arg0 + 0x20);
    void *m;
    s32 i;
    UvPart *o;

    m = FldObjGet(((OccUv *)(arg0 + 0x20))->id);
    if (m == 0) {
        return;
    }
    if (a->part == 0 && a->last == 0) {
        o = ChrModelGetPartByIndex(m, 0);
        for (i = 0; o != 0;) {
            if (a->u != 0.0f || a->v != 0.0f) {
                ChrObjSetFlags2OccOp(o, 0x82, 1);
                o->u = a->u;
                o->v = a->v;
            } else {
                ChrObjSetFlags2OccOp(o, 0x80, 0);
                o->u = 0;
                o->v = 0;
                if (!(o->flags >> 2)) {
                    ChrObjSetFlags2OccOp(o, 2, 0);
                }
            }
            i++;
            o = ChrModelGetPartByIndex(m, i);
        }
    } else {
        for (i = a->part; i <= a->last; i++) {
            o = ChrModelFindPart(m, i);
            if (o != 0) {
                if (a->u != 0.0f || a->v != 0.0f) {
                    ChrObjSetFlags2OccOp(o, 0x82, 1);
                    o->u = a->u;
                    o->v = a->v;
                } else {
                    ChrObjSetFlags2OccOp(o, 0x80, 0);
                    o->u = 0;
                    o->v = 0;
                    if (!(o->flags >> 2)) {
                        ChrObjSetFlags2OccOp(o, 2, 0);
                    }
                }
            }
        }
    }
}

/* script: hangs a prop on a bone of a prop, a map actor or a party member,
   or takes it off */
void OccPartTexAttachForward(Command *command) {
    Attach *args = &command->u.args;
    void *model;
    FieldActorModel *prop;

    switch (args->kind) {
    case 0:
        model = FldObjGet(args->owner);
        if (model == 0) {
            return;
        }
        break;
    case 1: {
        TenantChr *actor = ChrTenantGet(args->owner);

        if (actor == 0) {
            return;
        }
        model = actor->model;
        break;
    }
    case 2: {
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
        case 0:
            prop->attr |= 2;
            PartTexAttach(model, args->bone, prop);
            break;
        case 1:
            prop->attr &= 0xFFFD;
            PartTexDetach(model, args->bone, prop);
            break;
        }
    }
}
