/* Occasion handlers: switches. */
#pragma oldas
#include "common.h"
#include "field_occ.h"
#include "field_evtarea.h"
#include "field_gph.h"
#include "field_party.h"
#include "field_tenant.h"
#include "field_light.h"
#include "field_msg.h"
#include "field_particle.h"
#include "field_treasure.h"
#include "slots.h"

typedef struct {
    s16 mask;
    s16 other;
} LensFlares;

typedef f32 Vec4[4] __attribute__((aligned(16)));

FieldActorModel *FldObjGet(s32);
void OccPartTreeSetFlags(void *, s32, s32);
EvtArea *EvtAreaGet(s32);
void EvtAreaEnable(EvtArea *);
void EvtAreaDisable(EvtArea *);
s32 EvtAreaIsEnabled(EvtArea *);
SndEmitter *SndGetEmitter(s32);
void LightOnOccOp(FieldLight *);
void LightOffOccOp(FieldLight *);
void OccStopLoop(s16);
void OccSleep(s16);
void OccsWake(s16);
void OccsStopLoop(s16);
void OccsSleep(s16);
TenantChr *ChrTenantGet(s32);
s32 FogOn();
s32 FogOff();
FldBg *FldBgFindById(s16);
FldTreasure *FldTreasureGet(s16);
void FldLensFlareGet(s16 *, s16 *, f32 *, f32 *);
void FldLensFlareSetMask(s16);

/* turns things off or on at once; blinking takes its time */
void OccSwitchForwardStart(OccEntry *obj) {
    OccSwitch *s = &obj->params.sw;

    switch (s->mode) {
    case OCC_SWITCH_OFF:
    case OCC_SWITCH_ON:
        obj->timer = 1;
        break;
    case OCC_SWITCH_BLINK:
        switch (s->ramp) {
        case 0:
            s->cur = s->interval;
            break;
        case 1:
            s->cur = s->interval;
            break;
        case 2:
            s->cur = 0;
            break;
        }
        obj->timer = s->time;
        s->wait = 0;
        break;
    }
}

/* switches what the occasion names (OCC_SWITCH_*) off, on, or back and forth */
void OccSwitchForward(OccEntry *o) {
    OccSwitch *s = &o->params.sw;
    s32 i;
    FieldActorModel *c;
    TenantChr *m;
    FieldActor *n;
    FieldNode *e;
    /* The camera cases share their buffers; declaring them here gives the
     * original's stack layout. */
    Vec4 v0;
    Vec4 v1;
    Vec4 v2;
    LensFlares c30;
    Vec4 v4;
    Vec4 v5;
    LensFlares c6[2];
    Vec4 v7;
    LensFlares c8[3];

    switch (s->mode) {
    case OCC_SWITCH_OFF:
        switch (o->params.sw.target) {
        case OCC_SWITCH_OBJECT:
            if (o->flags & OCC_OPTION_1) {
                c = FldObjGet(s->id);
                if (c != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = ChrModelFindPart(c, i);
                        if (e != 0) {
                            e->state |= FIELD_NODE_NO_DRAW;
                            if (o->flags & OCC_OPTION_2) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, FIELD_NODE_NO_DRAW, 0);
                                }
                            }
                        }
                    }
                }
            } else {
                for (i = 0; i <= s->last; i++) {
                FieldActorModel *c = FldObjGet(s->id + i);
                if (c != 0) {
                    c->flags |= FIELD_NODE_NO_DRAW;
                }
            }
            }
            break;
        case OCC_SWITCH_AREA:
            for (i = 0; i <= s->last; i++) {
                EvtArea *h = EvtAreaGet(s->id + i);
                if (h != 0) {
                    EvtAreaDisable(h);
                }
            }
            break;
        case OCC_SWITCH_SOUND:
            for (i = 0; i <= s->last; i++) {
                SndEmitter *h = SndGetEmitter(s->id + i);
                if (h != 0) {
                    h->flags = (s16)h->flags & ~1;
                    (*(s32 (**)(s32, s8 *))sdGetStatusSlot)(h->handle, (s8 *)v0);
                    if (((s8 *)v0)[0] == 3) {
                        sdStop(h->handle);
                    }
                }
            }
            break;
        case OCC_SWITCH_LIGHT:
            for (i = 0; i <= s->last; i++) {
                FieldLight *h = FldPointLightGet(s->id + i);
                if (h != 0) {
                    LightOffOccOp(h);
                }
            }
            break;
        case OCC_SWITCH_OCC:
            for (i = 0; i <= s->last; i++) {
                OccStopLoop(s->id + i);
            }
            break;
        case OCC_SWITCH_OCCS:
            for (i = 0; i <= s->last; i++) {
                OccsStopLoop(s->id + i);
            }
            break;
        case OCC_SWITCH_TENANT:
            if (o->flags & OCC_OPTION_1) {
                m = ChrTenantGet(s->id);
                if (m != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = ChrModelFindPart(m->model, i);
                        if (e != 0) {
                            e->state |= FIELD_NODE_NO_DRAW;
                            if (o->flags & OCC_OPTION_2) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, FIELD_NODE_NO_DRAW, 0);
                                }
                            }
                        }
                    }
                }
            } else {
                for (i = 0; i < s->last + 1; i++) {
                m = ChrTenantGet(s->id + i);
                if (m != 0) {
                    m->flags = (s16)m->flags & ~1;
                }
            }
            }
            break;
        case OCC_SWITCH_PARTY:
            if (o->flags & OCC_OPTION_1) {
                n = PartyGetMemberById(s->id);
                if (n != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = ChrModelFindPart(n->model, i);
                        if (e != 0) {
                            e->state |= FIELD_NODE_NO_DRAW;
                            if (o->flags & OCC_OPTION_2) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, FIELD_NODE_NO_DRAW, 0);
                                }
                            }
                        }
                    }
                }
            } else {
                n = PartyGetMemberById(s->id);
                if (n != 0) {
                    n->attr &= ~1;
                }
            }
            break;
        case OCC_SWITCH_OCC_SLEEP:
            for (i = 0; i <= s->last; i++) {
                OccSleep(s->id + i);
            }
            break;
        case OCC_SWITCH_OCCS_SLEEP:
            for (i = 0; i <= s->last; i++) {
                OccsSleep(s->id + i);
            }
            break;
        case OCC_SWITCH_FOG:
            FogOff();
        case OCC_SWITCH_BG:
            {
                FldBg *f = FldBgFindById(s->id);
                if (f != 0) {
                    f->flags &= ~2;
                }
            }
            break;
        case OCC_SWITCH_PARTICLE:
            for (i = 0; i <= s->last; i++) {
                ParticleWind *wind = ParticleWindGet(s->id + i);
                if (wind != NULL) {
                    wind->flags = (s16)wind->flags & ~WIND_ON;
                }
            }
            break;
        case OCC_SWITCH_EMITTER:
            for (i = 0; i <= s->last; i++) {
                ParticleEmitter *emitter = ParticleEmitterGet(s->id + i);
                if (emitter != NULL) {
                    emitter->flags = (s16)emitter->flags & ~EMITTER_ON;
                }
            }
            break;
        case OCC_SWITCH_TREASURE:
            for (i = 0; i <= s->last; i++) {
                FldTreasure *t = FldTreasureGet(s->id + i);
                if (t != 0) {
                    if (t->kind == 3) {
                        t->state = (s16)t->state & ~3;
                    } else {
                        t->state = (s16)t->state & ~2;
                    }
                }
            }
            break;
        case OCC_SWITCH_EMITTER_10:
            for (i = 0; i <= s->last; i++) {
                ParticleEmitter *emitter = ParticleEmitterGet(s->id + i);
                if (emitter != NULL) {
                    emitter->flags = (s16)emitter->flags & ~EMITTER_SHOWN;
                }
            }
            break;
        case OCC_SWITCH_FLARE:
            {
            FldLensFlareGet(&c30.mask, &c30.other, v1, v2);
            c30.mask &= ~(1 << s->id);
            FldLensFlareSetMask(c30.mask);
        }
            break;
        case OCC_SWITCH_FLARES:
            {
            FldLensFlareGet(&c6[0].mask, &c6[0].other, v4, v5);
            c6[0].mask &= ~(u16)s->id;
            FldLensFlareSetMask(c6[0].mask);
        }
            break;
        }
        break;
    case OCC_SWITCH_ON:
        switch (o->params.sw.target) {
        case OCC_SWITCH_OBJECT:
            if (o->flags & OCC_OPTION_1) {
                FieldActorModel *c = FldObjGet(s->id);
                if (c != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = ChrModelFindPart(c, i);
                        if (e != 0) {
                            e->state &= ~FIELD_NODE_NO_DRAW;
                            if (o->flags & OCC_OPTION_2) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, FIELD_NODE_NO_DRAW, 1);
                                }
                            }
                        }
                    }
                }
            } else {
                for (i = 0; i <= s->last; i++) {
                FieldActorModel *c = FldObjGet(s->id + i);
                if (c != 0) {
                    c->flags &= ~FIELD_NODE_NO_DRAW;
                }
            }
            }
            break;
        case OCC_SWITCH_AREA:
            for (i = 0; i <= s->last; i++) {
                EvtArea *h = EvtAreaGet(s->id + i);
                if (h != 0) {
                    EvtAreaEnable(h);
                }
            }
            break;
        case OCC_SWITCH_SOUND:
            for (i = 0; i <= s->last; i++) {
                SndEmitter *h = SndGetEmitter(s->id + i);
                if (h != 0) {
                    h->flags |= 1;
                }
            }
            break;
        case OCC_SWITCH_LIGHT:
            for (i = 0; i <= s->last; i++) {
                FieldLight *h = FldPointLightGet(s->id + i);
                if (h != 0) {
                    LightOnOccOp(h);
                }
            }
            break;
        case OCC_SWITCH_OCC:
            for (i = 0; i <= s->last; i++) {
                OccWake(s->id + i);
            }
            break;
        case OCC_SWITCH_OCCS:
            for (i = 0; i <= s->last; i++) {
                OccsWake(s->id + i);
            }
            break;
        case OCC_SWITCH_TENANT:
            if (o->flags & OCC_OPTION_1) {
                m = ChrTenantGet(s->id);
                if (m != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = ChrModelFindPart(m->model, i);
                        if (e != 0) {
                            e->state &= ~FIELD_NODE_NO_DRAW;
                            if (o->flags & OCC_OPTION_2) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, FIELD_NODE_NO_DRAW, 1);
                                }
                            }
                        }
                    }
                }
            } else {
                for (i = 0; i < s->last + 1; i++) {
                m = ChrTenantGet(s->id + i);
                if (m != 0) {
                    m->flags |= 1;
                }
            }
            }
            break;
        case OCC_SWITCH_PARTY:
            if (o->flags & OCC_OPTION_1) {
                n = PartyGetMemberById(s->id);
                if (n != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = ChrModelFindPart(n->model, i);
                        if (e != 0) {
                            e->state &= ~FIELD_NODE_NO_DRAW;
                            if (o->flags & OCC_OPTION_2) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, FIELD_NODE_NO_DRAW, 1);
                                }
                            }
                        }
                    }
                }
            } else {
                n = PartyGetMemberById(s->id);
                if (n != 0) {
                    n->attr |= 1;
                }
            }
            break;
        case OCC_SWITCH_FOG:
            FogOn();
        case OCC_SWITCH_BG:
            {
                FldBg *f = FldBgFindById(s->id);
                if (f != 0) {
                    f->flags |= 2;
                }
            }
            break;
        case OCC_SWITCH_PARTICLE:
            for (i = 0; i <= s->last; i++) {
                ParticleWind *wind = ParticleWindGet(s->id + i);
                if (wind != NULL) {
                    wind->flags |= WIND_ON;
                }
            }
            break;
        case OCC_SWITCH_EMITTER:
            for (i = 0; i <= s->last; i++) {
                ParticleEmitter *emitter = ParticleEmitterGet(s->id + i);
                if (emitter != NULL) {
                    emitter->flags |= EMITTER_ON;
                    if (s->prewarm > 0) {
                        /* always the first of them (looks unintended) */
                        ParticleEmitterPrewarm(s->id, s->prewarm);
                    }
                }
            }
            break;
        case OCC_SWITCH_TREASURE:
            for (i = 0; i <= s->last; i++) {
                FldTreasure *t = FldTreasureGet(s->id + i);
                if (t != 0) {
                    if (t->kind == 3) {
                        t->state |= 1;
                    } else {
                        t->state |= 2;
                    }
                }
            }
            break;
        case OCC_SWITCH_EMITTER_10:
            for (i = 0; i <= s->last; i++) {
                ParticleEmitter *emitter = ParticleEmitterGet(s->id + i);
                if (emitter != NULL) {
                    emitter->flags |= EMITTER_SHOWN;
                }
            }
            break;
        case OCC_SWITCH_FLARE:
            {
            FldLensFlareGet(&c6[1].mask, &c6[1].other, v4, v0);
            c6[1].mask |= 1 << s->id;
            FldLensFlareSetMask(c6[1].mask);
        }
            break;
        case OCC_SWITCH_FLARES:
            {
            FldLensFlareGet(&c8[0].mask, &c8[0].other, v1, v7);
            c8[0].mask |= (u16)s->id;
            FldLensFlareSetMask(c8[0].mask);
        }
            break;
        }
        break;
    case OCC_SWITCH_BLINK:
        if (s->wait > 0) {
            s->wait--;
            o->timer++;
            break;
        }
        switch (s->ramp) {
        case OCC_SWITCH_OBJECT:
            break;
        case OCC_SWITCH_AREA:
            if (s->cur > 0) {
                s->cur--;
            }
            break;
        case OCC_SWITCH_SOUND:
            if (s->cur < s->interval) {
                s->cur++;
            }
            break;
        }
        s->wait = s->cur;
        switch (s->target) {
        case OCC_SWITCH_OBJECT:
            if (o->flags & OCC_OPTION_1) {
                c = FldObjGet(s->id);
                if (c != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = ChrModelFindPart(c, i);
                        if (e != 0) {
                            e->state ^= FIELD_NODE_NO_DRAW;
                            if (o->flags & OCC_OPTION_2) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, FIELD_NODE_NO_DRAW, 2);
                                }
                            }
                        }
                    }
                }
            } else {
                for (i = 0; i <= s->last; i++) {
                FieldActorModel *c = FldObjGet(s->id + i);
                if (c != 0) {
                    c->flags ^= FIELD_NODE_NO_DRAW;
                }
            }
            }
            break;
        case OCC_SWITCH_AREA:
            for (i = 0; i <= s->last; i++) {
                EvtArea *h = EvtAreaGet(s->id + i);
                if (h != 0) {
                    if (EvtAreaIsEnabled(h) == 0) {
                        EvtAreaEnable(h);
                    } else {
                        EvtAreaDisable(h);
                    }
                }
            }
            break;
        case OCC_SWITCH_SOUND:
            for (i = 0; i <= s->last; i++) {
                SndEmitter *h = SndGetEmitter(s->id + i);
                if (h != 0) {
                    if (h->flags & 1) {
                        h->flags = (s16)h->flags & ~1;
                        (*(s32 (**)(s32, s8 *))sdGetStatusSlot)(h->handle, (s8 *)v4);
                        if (((s8 *)v4)[0] == 3) {
                            sdStop(h->handle);
                        }
                    } else {
                        h->flags |= 1;
                    }
                }
            }
            break;
        case OCC_SWITCH_LIGHT:
            for (i = 0; i <= s->last; i++) {
                FieldLight *h = FldPointLightGet(s->id + i);
                if (h != 0) {
                    if (h->flags & 1) {
                        LightOffOccOp(h);
                    } else {
                        LightOnOccOp(h);
                    }
                }
            }
            break;
        case OCC_SWITCH_TENANT:
            if (o->flags & OCC_OPTION_1) {
                m = ChrTenantGet(s->id);
                if (m != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = ChrModelFindPart(m->model, i);
                        if (e != 0) {
                            e->state ^= FIELD_NODE_NO_DRAW;
                            if (o->flags & OCC_OPTION_2) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, FIELD_NODE_NO_DRAW, 2);
                                }
                            }
                        }
                    }
                }
            } else {
                for (i = 0; i < s->last + 1; i++) {
                m = ChrTenantGet(s->id + i);
                if (m != 0) {
                    m->flags ^= 1;
                }
            }
            }
            break;
        case OCC_SWITCH_PARTY:
            if (o->flags & OCC_OPTION_1) {
                n = PartyGetMemberById(s->id);
                if (n != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = ChrModelFindPart(n->model, i);
                        if (e != 0) {
                            e->state ^= FIELD_NODE_NO_DRAW;
                            if (o->flags & OCC_OPTION_2) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, FIELD_NODE_NO_DRAW, 2);
                                }
                            }
                        }
                    }
                }
            } else {
                n = PartyGetMemberById(s->id);
                if (n != 0) {
                    n->attr ^= 1;
                }
            }
            break;
        case OCC_SWITCH_PARTICLE:
            for (i = 0; i <= s->last; i++) {
                ParticleWind *wind = ParticleWindGet(s->id + i);
                if (wind != NULL) {
                    wind->flags ^= WIND_ON;
                }
            }
            break;
        case OCC_SWITCH_EMITTER:
            for (i = 0; i <= s->last; i++) {
                ParticleEmitter *emitter = ParticleEmitterGet(s->id + i);
                if (emitter != NULL) {
                    emitter->flags ^= EMITTER_ON;
                }
            }
            break;
        case OCC_SWITCH_TREASURE:
            for (i = 0; i <= s->last; i++) {
                FldTreasure *t = FldTreasureGet(s->id + i);
                if (t != 0) {
                    if (t->kind == 3) {
                        t->state ^= 1;
                    } else {
                        t->state ^= 2;
                    }
                }
            }
            break;
        case OCC_SWITCH_EMITTER_10:
            for (i = 0; i <= s->last; i++) {
                ParticleEmitter *emitter = ParticleEmitterGet(s->id + i);
                if (emitter != NULL) {
                    emitter->flags ^= EMITTER_SHOWN;
                }
            }
            break;
        case OCC_SWITCH_FLARE:
            {
            FldLensFlareGet(&c8[1].mask, &c8[1].other, v4, v7);
            c8[1].mask ^= 1 << s->id;
            FldLensFlareSetMask(c8[1].mask);
        }
            break;
        case OCC_SWITCH_FLARES:
            {
            FldLensFlareGet(&c8[2].mask, &c8[2].other, v0, v1);
            c8[2].mask ^= (u16)s->id;
            FldLensFlareSetMask(c8[2].mask);
        }
            break;
        }
        break;
    }
}
