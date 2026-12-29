/* Occasion handlers: switches. */
#pragma oldas
#include "common.h"
#include "field_occ.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x4];
    u32 flags;
    u8 unk8[0x28];
    void *child;
} SwPart;

typedef struct {
    u8 unk0[0x4];
    s32 flags;
} SwModel;

typedef struct {
    u8 unk0[0x8];
    u16 flags;
    u8 unkA[0x2];
    void *model;
} SwChr;

typedef struct {
    u8 unk0[0x8];
    u16 flags;
    u8 unkA[0x1A];
    void *model;
} SwEnemy;

typedef struct {
    u8 unk0[0x4];
    s16 id;
    u8 unk6[0x6];
    u16 flags;
} SwNear;

typedef struct {
    u8 unk0[0x3];
    u8 bits;
} SwLight;

typedef struct {
    u8 unk0[0x5];
    u8 bits;
} SwFlare;

typedef struct {
    u8 unk0[0x4];
    u16 flags;
} SwObj;

typedef struct {
    u8 unk0[0x4];
    s8 type;
    u8 unk5[0x3];
    u16 flags;
} SwItem;

typedef struct {
    s16 bits;
    s16 other;
} SwCam;

typedef f32 Vec4[4] __attribute__((aligned(16)));

SwModel *FldObjGet(s32);
SwPart *ChrModelFindPart(void *, s32);
void OccPartTreeSetFlags(void *, s32, s32);
void *EvtAreaGet(s32);
void EvtAreaEnable(void *);
void EvtAreaDisable(void *);
s32 EvtAreaIsEnabled(void *);
SwNear *SndGetEmitter(s32);
SwLight *FldPointLightGet(s32);
void LightOnOccOp(SwLight *);
void LightOffOccOp(SwLight *);
void OccStopLoop(s16);
void OccSleep(s16);
void OccsWake(s16);
void OccsStopLoop(s16);
void OccsSleep(s16);
SwChr *ChrTenantGet(s32);
SwEnemy *PartyGetMemberById(s32);
s32 FogOn();
s32 FogOff();
SwFlare *FldBgFindById(s16);
SwObj *ParticleGet(s32);
SwObj *ParticleEmitterGet(s32);
void ParticleEmitterPrewarm(s32, s32);
SwItem *FldTreasureGet(s16);
void FldLensFlareGet(s16 *, s16 *, f32 *, f32 *);
void FldLensFlareSetMask(s16);

void OccSwitchForwardStart(OccEntry *obj) {
    OccSwitch *s = (( OccSwitch *)((u8 *)(obj) + 0x20));

    switch (s->mode) {
    case 0:
    case 1:
        obj->timer = 1;
        break;
    case 2:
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

void OccSwitchForward(OccEntry *o) {
    OccSwitch *s = (OccSwitch *)o->params.raw;
    s32 i;
    SwModel *c;
    SwChr *m;
    SwEnemy *n;
    SwPart *e;
    /* The camera cases share their buffers; declaring them here gives the
     * original's stack layout. */
    Vec4 v0;
    Vec4 v1;
    Vec4 v2;
    SwCam c30;
    Vec4 v4;
    Vec4 v5;
    SwCam c6[2];
    Vec4 v7;
    SwCam c8[3];

    switch (s->mode) {
    case 0:
        switch (((OccSwitch *)o->params.raw)->target) {
        case 0:
            if (o->flags & 0x100) {
                c = FldObjGet(s->id);
                if (c != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = ChrModelFindPart(c, i);
                        if (e != 0) {
                            e->flags |= 8;
                            if (o->flags & 0x200) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, 8, 0);
                                }
                            }
                        }
                    }
                }
            } else {
                for (i = 0; i <= s->last; i++) {
                SwModel *c = FldObjGet(s->id + i);
                if (c != 0) {
                    c->flags |= 8;
                }
            }
            }
            break;
        case 1:
            for (i = 0; i <= s->last; i++) {
                void *h = EvtAreaGet(s->id + i);
                if (h != 0) {
                    EvtAreaDisable(h);
                }
            }
            break;
        case 2:
            for (i = 0; i <= s->last; i++) {
                SwNear *h = SndGetEmitter(s->id + i);
                if (h != 0) {
                    h->flags = (s16)h->flags & ~1;
                    (*(s32 (**)(s32, s8 *))sdGetStatusSlot)(h->id, (s8 *)v0);
                    if (((s8 *)v0)[0] == 3) {
                        sdStop(h->id);
                    }
                }
            }
            break;
        case 3:
            for (i = 0; i <= s->last; i++) {
                SwLight *h = FldPointLightGet(s->id + i);
                if (h != 0) {
                    LightOffOccOp(h);
                }
            }
            break;
        case 4:
            for (i = 0; i <= s->last; i++) {
                OccStopLoop(s->id + i);
            }
            break;
        case 5:
            for (i = 0; i <= s->last; i++) {
                OccsStopLoop(s->id + i);
            }
            break;
        case 6:
            if (o->flags & 0x100) {
                m = ChrTenantGet(s->id);
                if (m != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = ChrModelFindPart(m->model, i);
                        if (e != 0) {
                            e->flags |= 8;
                            if (o->flags & 0x200) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, 8, 0);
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
        case 7:
            if (o->flags & 0x100) {
                n = PartyGetMemberById(s->id);
                if (n != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = ChrModelFindPart(n->model, i);
                        if (e != 0) {
                            e->flags |= 8;
                            if (o->flags & 0x200) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, 8, 0);
                                }
                            }
                        }
                    }
                }
            } else {
                n = PartyGetMemberById(s->id);
                if (n != 0) {
                    n->flags &= ~1;
                }
            }
            break;
        case 8:
            for (i = 0; i <= s->last; i++) {
                OccSleep(s->id + i);
            }
            break;
        case 9:
            for (i = 0; i <= s->last; i++) {
                OccsSleep(s->id + i);
            }
            break;
        case 10:
            FogOff();
        case 11:
            {
                SwFlare *f = FldBgFindById(s->id);
                if (f != 0) {
                    f->bits &= ~2;
                }
            }
            break;
        case 12:
            for (i = 0; i <= s->last; i++) {
                SwObj *h = ParticleGet(s->id + i);
                if (h != 0) {
                    h->flags = (s16)h->flags & ~1;
                }
            }
            break;
        case 13:
            for (i = 0; i <= s->last; i++) {
                SwObj *h = ParticleEmitterGet(s->id + i);
                if (h != 0) {
                    h->flags = (s16)h->flags & ~1;
                }
            }
            break;
        case 14:
            for (i = 0; i <= s->last; i++) {
                SwItem *t = FldTreasureGet(s->id + i);
                if (t != 0) {
                    if (t->type == 3) {
                        t->flags = (s16)t->flags & ~3;
                    } else {
                        t->flags = (s16)t->flags & ~2;
                    }
                }
            }
            break;
        case 15:
            for (i = 0; i <= s->last; i++) {
                SwObj *h = ParticleEmitterGet(s->id + i);
                if (h != 0) {
                    h->flags = (s16)h->flags & ~0x10;
                }
            }
            break;
        case 16:
            {
            FldLensFlareGet(&c30.bits, &c30.other, v1, v2);
            c30.bits &= ~(1 << s->id);
            FldLensFlareSetMask(c30.bits);
        }
            break;
        case 17:
            {
            FldLensFlareGet(&c6[0].bits, &c6[0].other, v4, v5);
            c6[0].bits &= ~(u16)s->id;
            FldLensFlareSetMask(c6[0].bits);
        }
            break;
        }
        break;
    case 1:
        switch (((OccSwitch *)o->params.raw)->target) {
        case 0:
            if (o->flags & 0x100) {
                SwModel *c = FldObjGet(s->id);
                if (c != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = ChrModelFindPart(c, i);
                        if (e != 0) {
                            e->flags &= ~8;
                            if (o->flags & 0x200) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, 8, 1);
                                }
                            }
                        }
                    }
                }
            } else {
                for (i = 0; i <= s->last; i++) {
                SwModel *c = FldObjGet(s->id + i);
                if (c != 0) {
                    c->flags &= ~8;
                }
            }
            }
            break;
        case 1:
            for (i = 0; i <= s->last; i++) {
                void *h = EvtAreaGet(s->id + i);
                if (h != 0) {
                    EvtAreaEnable(h);
                }
            }
            break;
        case 2:
            for (i = 0; i <= s->last; i++) {
                SwNear *h = SndGetEmitter(s->id + i);
                if (h != 0) {
                    h->flags |= 1;
                }
            }
            break;
        case 3:
            for (i = 0; i <= s->last; i++) {
                SwLight *h = FldPointLightGet(s->id + i);
                if (h != 0) {
                    LightOnOccOp(h);
                }
            }
            break;
        case 4:
            for (i = 0; i <= s->last; i++) {
                OccWake(s->id + i);
            }
            break;
        case 5:
            for (i = 0; i <= s->last; i++) {
                OccsWake(s->id + i);
            }
            break;
        case 6:
            if (o->flags & 0x100) {
                m = ChrTenantGet(s->id);
                if (m != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = ChrModelFindPart(m->model, i);
                        if (e != 0) {
                            e->flags &= ~8;
                            if (o->flags & 0x200) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, 8, 1);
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
        case 7:
            if (o->flags & 0x100) {
                n = PartyGetMemberById(s->id);
                if (n != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = ChrModelFindPart(n->model, i);
                        if (e != 0) {
                            e->flags &= ~8;
                            if (o->flags & 0x200) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, 8, 1);
                                }
                            }
                        }
                    }
                }
            } else {
                n = PartyGetMemberById(s->id);
                if (n != 0) {
                    n->flags |= 1;
                }
            }
            break;
        case 10:
            FogOn();
        case 11:
            {
                SwFlare *f = FldBgFindById(s->id);
                if (f != 0) {
                    f->bits |= 2;
                }
            }
            break;
        case 12:
            for (i = 0; i <= s->last; i++) {
                SwObj *h = ParticleGet(s->id + i);
                if (h != 0) {
                    h->flags |= 1;
                }
            }
            break;
        case 13:
            for (i = 0; i <= s->last; i++) {
                SwObj *h = ParticleEmitterGet(s->id + i);
                if (h != 0) {
                    h->flags |= 1;
                    if (((OccSwitch *)s)->sound > 0) {
                        ParticleEmitterPrewarm(s->id, s->sound);
                    }
                }
            }
            break;
        case 14:
            for (i = 0; i <= s->last; i++) {
                SwItem *t = FldTreasureGet(s->id + i);
                if (t != 0) {
                    if (t->type == 3) {
                        t->flags |= 1;
                    } else {
                        t->flags |= 2;
                    }
                }
            }
            break;
        case 15:
            for (i = 0; i <= s->last; i++) {
                SwObj *h = ParticleEmitterGet(s->id + i);
                if (h != 0) {
                    h->flags |= 0x10;
                }
            }
            break;
        case 16:
            {
            FldLensFlareGet(&c6[1].bits, &c6[1].other, v4, v0);
            c6[1].bits |= 1 << s->id;
            FldLensFlareSetMask(c6[1].bits);
        }
            break;
        case 17:
            {
            FldLensFlareGet(&c8[0].bits, &c8[0].other, v1, v7);
            c8[0].bits |= (u16)s->id;
            FldLensFlareSetMask(c8[0].bits);
        }
            break;
        }
        break;
    case 2:
        if (s->wait > 0) {
            s->wait--;
            o->timer++;
            break;
        }
        switch (s->ramp) {
        case 0:
            break;
        case 1:
            if (s->cur > 0) {
                s->cur--;
            }
            break;
        case 2:
            if (s->cur < s->interval) {
                s->cur++;
            }
            break;
        }
        s->wait = s->cur;
        switch (s->target) {
        case 0:
            if (o->flags & 0x100) {
                c = FldObjGet(s->id);
                if (c != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = ChrModelFindPart(c, i);
                        if (e != 0) {
                            e->flags ^= 8;
                            if (o->flags & 0x200) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, 8, 2);
                                }
                            }
                        }
                    }
                }
            } else {
                for (i = 0; i <= s->last; i++) {
                SwModel *c = FldObjGet(s->id + i);
                if (c != 0) {
                    c->flags ^= 8;
                }
            }
            }
            break;
        case 1:
            for (i = 0; i <= s->last; i++) {
                void *h = EvtAreaGet(s->id + i);
                if (h != 0) {
                    if (EvtAreaIsEnabled(h) == 0) {
                        EvtAreaEnable(h);
                    } else {
                        EvtAreaDisable(h);
                    }
                }
            }
            break;
        case 2:
            for (i = 0; i <= s->last; i++) {
                SwNear *h = SndGetEmitter(s->id + i);
                if (h != 0) {
                    if (h->flags & 1) {
                        h->flags = (s16)h->flags & ~1;
                        (*(s32 (**)(s32, s8 *))sdGetStatusSlot)(h->id, (s8 *)v4);
                        if (((s8 *)v4)[0] == 3) {
                            sdStop(h->id);
                        }
                    } else {
                        h->flags |= 1;
                    }
                }
            }
            break;
        case 3:
            for (i = 0; i <= s->last; i++) {
                SwLight *h = FldPointLightGet(s->id + i);
                if (h != 0) {
                    if (h->bits & 1) {
                        LightOffOccOp(h);
                    } else {
                        LightOnOccOp(h);
                    }
                }
            }
            break;
        case 6:
            if (o->flags & 0x100) {
                m = ChrTenantGet(s->id);
                if (m != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = ChrModelFindPart(m->model, i);
                        if (e != 0) {
                            e->flags ^= 8;
                            if (o->flags & 0x200) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, 8, 2);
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
        case 7:
            if (o->flags & 0x100) {
                n = PartyGetMemberById(s->id);
                if (n != 0) {
                    for (i = s->part; i <= s->last; i++) {
                        e = ChrModelFindPart(n->model, i);
                        if (e != 0) {
                            e->flags ^= 8;
                            if (o->flags & 0x200) {
                                if (e->child != 0) {
                                    OccPartTreeSetFlags(e->child, 8, 2);
                                }
                            }
                        }
                    }
                }
            } else {
                n = PartyGetMemberById(s->id);
                if (n != 0) {
                    n->flags ^= 1;
                }
            }
            break;
        case 12:
            for (i = 0; i <= s->last; i++) {
                SwObj *h = ParticleGet(s->id + i);
                if (h != 0) {
                    h->flags ^= 1;
                }
            }
            break;
        case 13:
            for (i = 0; i <= s->last; i++) {
                SwObj *h = ParticleEmitterGet(s->id + i);
                if (h != 0) {
                    h->flags ^= 1;
                }
            }
            break;
        case 14:
            for (i = 0; i <= s->last; i++) {
                SwItem *t = FldTreasureGet(s->id + i);
                if (t != 0) {
                    if (t->type == 3) {
                        t->flags ^= 1;
                    } else {
                        t->flags ^= 2;
                    }
                }
            }
            break;
        case 15:
            for (i = 0; i <= s->last; i++) {
                SwObj *h = ParticleEmitterGet(s->id + i);
                if (h != 0) {
                    h->flags ^= 0x10;
                }
            }
            break;
        case 16:
            {
            FldLensFlareGet(&c8[1].bits, &c8[1].other, v4, v7);
            c8[1].bits ^= 1 << s->id;
            FldLensFlareSetMask(c8[1].bits);
        }
            break;
        case 17:
            {
            FldLensFlareGet(&c8[2].bits, &c8[2].other, v0, v1);
            c8[2].bits ^= (u16)s->id;
            FldLensFlareSetMask(c8[2].bits);
        }
            break;
        }
        break;
    }
}
