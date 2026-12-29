/* Occasion handlers: pulsing alpha, collapsing parts, wipes and rain. */
#pragma cc 991111-01
#include "common.h"
#include "field_occ.h"
#include "field_gph.h"
#include "field_party.h"
#include "field_tenant.h"

/* the rain as FldRainGetSetup gives it */
typedef struct {
    f32 v[16];
} RainSetup;
#include "field_gph.h"
#include "field_chr.h"

extern FieldActor *PartyGetMemberById(s32);
extern TenantChr *ChrTenantGet(u32);
extern FieldActorModel *FldObjGet(s32);
void OccEnd(struct OccEntry *);
f32 OccEase(s32, f32);
FieldModelPart *ChrModelFindPart(FieldActorModel *, s32);
void ChrObjGetPositionOccOp(FieldModelPart *, f32 *);
f32 OccRandSpread(f32);
void ChrObjSetPositionOccOp(FieldModelPart *, f32 *);
extern void GphWipeStop(OccWipe *);
extern void GphWipeStart(s16, s16, s16);
void FldRainStart(void *);
void FldRainGetSetup(RainSetup *, f32 *);
void FldRainSetSetup(RainSetup *, s32);
void FldRainUpdate(void);
void FldRainSetFlags(void *, s32);
void FldRainFree(void);

/* fades models to an alpha, holds it and fades on; notes where each starts and ends */
void OccAlphaPulseForwardStart(OccEntry *obj) {
    OccAlphaPulse *a = &obj->params.alphaPulse;
    s32 i;
    FieldActorModel *m;
    s32 t;

    for (i = 0; i <= a->last; i++) {
        switch (a->target) {
        case 0:
            m = FldObjGet(a->id + i);
            break;
        case 1:
            m = ChrTenantGet(a->id + i)->model;
            break;
        case 2:
            m = PartyGetMemberById(a->id + i)->model;
            break;
        }
        if (m == NULL) {
            OccEnd(obj);
            return;
        }
        if (obj->flags & OCC_OPTION_2) {
            m->blend |= 1;
        } else {
            m->blend &= ~1;
        }
        t = m->alpha;
        a->start[i] = t;
        a->delta[i] = a->alpha - t;
        if (obj->flags & OCC_OPTION_1) {
            a->end[i] = a->alphaEnd;
        } else {
            a->end[i] = m->alpha;
        }
    }
    obj->timer = a->timeOut + (a->timeIn + a->hold);
    a->phase = 0;
    a->frame = 0;
}

/* the pulse's steps: fade in (0), hold (1, 2), fade out (3), done (4) */
void OccAlphaPulseForward(OccEntry *arg0) {
    OccAlphaPulse *a = &arg0->params.alphaPulse;
    f32 t;
    s32 i;
    FieldActorModel *m;

    switch (a->phase) {
    case 0:
        if (++a->frame >= a->timeIn) {
            a->phase = 1;
            a->frame = a->hold;
        } else {
            t = OccEase(a->ease, (f32)a->frame / (f32)a->timeIn);
        }
        break;
    case 1:
        a->phase = 2;
    case 2:
        if (a->frame > 0) {
            a->frame--;
            break;
        }
        a->phase = 3;
        a->frame = 0;
        for (i = 0; i <= a->last; i++) {
            a->delta[i] = a->end[i] - a->alpha;
        }
    case 3:
        if (++a->frame >= a->timeOut) {
            a->phase = 4;
        } else {
            t = OccEase(a->ease, (f32)a->frame / (f32)a->timeOut);
        }
        break;
    case 4:
        break;
    }
    for (i = 0; i <= a->last; i++) {
        switch (a->target) {
        case 0:
            m = FldObjGet(a->id + i);
            break;
        case 1:
            m = ChrTenantGet(a->id + i)->model;
            break;
        case 2:
            m = PartyGetMemberById(a->id + i)->model;
            break;
        }
            switch (a->phase) {
            case 0:
                m->alpha = a->start[i] + a->delta[i] * t;
                break;
            case 1:
                m->alpha = a->alpha;
                break;
            case 3:
                m->alpha = a->alpha + a->delta[i] * t;
                break;
            case 4:
                m->alpha = a->end[i];
                break;
            }
    }
}

/* only takes its time backwards */
void OccAlphaPulseBackwardStart(OccEntry *o) {
    o->timer = o->params.alphaPulse.backTime;
}

void OccAlphaPulseBackward(void) {
}

/* draws a run of a model's parts in towards its origin, or out again (expand); keeps their places */
void OccPartCollapseForwardStart(OccEntry *obj) {
    OccPartCollapse *a = &obj->params.partCollapse;
    f32 v[3];
    FieldActorModel *m;
    s32 i;
    s32 j;
    FieldModelPart *o;

    obj->timer = a->time;
    if (a->expand == 0) {
        a->frame = 0;
    } else {
        a->frame = a->time;
    }
    m = FldObjGet(a->id);
    i = a->last - a->first;
    if (m == 0 || i >= 12) {
        OccEnd(obj);
        return;
    }
    j = 0;
    for (i = a->first; i <= a->last; i++, j++) {
        o = ChrModelFindPart(m, i);
        if (o == NULL) {
            OccEnd(obj);
            return;
        }
        ChrObjGetPositionOccOp(o, v);
        a->pos[j][0] = v[0];
        a->pos[j][1] = v[1];
        a->pos[j][2] = v[2];
    }
}

/* scales the parts' places by the eased time, with a random shake on each axis */
void OccPartCollapseForward(OccEntry *arg0) {
    OccPartCollapse *a = &arg0->params.partCollapse;
    f32 v[3];
    FieldActorModel *m;
    s32 st;
    s32 i;
    s32 j;
    s32 k;
    f32 f;
    FieldModelPart *o;

    m = FldObjGet(a->id);
    if (a->expand == 0) {
        st = ++a->frame >= a->time;
    } else {
        st = 2;
        if (--a->frame != 0) {
            st = 0;
        }
    }
    j = 0;
    for (i = a->first; i <= a->last; i++, j++) {
        switch (st) {
        case 0:
            f = 1.0f - OccEase(a->ease, (f32)a->frame / (f32)a->time);
            v[0] = a->pos[j][0] * f;
            v[1] = a->pos[j][1] * f;
            v[2] = a->pos[j][2] * f;
            break;
        case 1:
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[2] = 0.0f;
            break;
        case 2:
            v[0] = a->pos[j][0];
            v[1] = a->pos[j][1];
            v[2] = a->pos[j][2];
            break;
        }
        for (k = 0; k < 3; k++) {
            if (a->jitter[k] != 0) {
                v[k] += OccRandSpread(a->jitter[k]);
            }
        }
        ChrObjSetPositionOccOp(ChrModelFindPart(m, i), v);
    }
}

void OccPartCollapseBackwardStart(OccEntry *o) {
    o->timer = o->params.partCollapse.backTime + 1;
}

/* puts the parts back once the time is up */
void OccPartCollapseBackward(OccEntry *obj) {
    OccPartCollapse *a = &obj->params.partCollapse;
    f32 v[3];
    FieldActorModel *m;
    s32 i;
    s32 j;
    FieldModelPart *o;

    if (obj->timer <= 0) {
        m = FldObjGet(a->id);
        j = 0;
        for (i = a->first; i <= a->last; i++, j++) {
            if (a->expand == 0) {
                v[0] = a->pos[j][0];
                v[1] = a->pos[j][1];
                v[2] = a->pos[j][2];
            } else {
                v[0] = 0.0f;
                v[1] = 0.0f;
                v[2] = 0.0f;
            }
            ChrObjSetPositionOccOp(ChrModelFindPart(m, i), v);
        }
    }
}

/* starts or stops a screen wipe */
void OccWipeForward(OccEntry *o) {
    OccWipe *wipe = &o->params.wipe;

    if (wipe->type >= 2) {
        GphWipeStop(wipe);
    } else {
        GphWipeStart(wipe->x, wipe->y, wipe->type);
    }
}

/* starts the rain (running it ahead if asked), stops it or changes its setup */
void OccRainForward(OccEntry *o) {
    OccRain *s = &o->params.rain;
    RainSetup setup;
    f32 extra[12];
    s32 i;
    s32 v;

    switch (o->params.rain.action) {
    case OCC_RAIN_START:
        FldRainStart(&o->params.rain.setup);
        if (s->preroll > 0) {
            FldRainGetSetup(&setup, extra);
            v = setup.v[13];
            setup.v[13] = 0;
            FldRainSetSetup(&setup, 0x2000);
            for (i = 0; i < s->preroll; i++) {
                FldRainUpdate();
            }
            setup.v[13] = v;
            FldRainSetSetup(&setup, 0x2000);
        }
        if (o->flags & OCC_OPTION_1) {
            FldRainSetFlags(s->flags, 0xFFFF);
        }
        break;
    case OCC_RAIN_STOP:
        FldRainFree();
        break;
    case OCC_RAIN_CHANGE:
        FldRainGetSetup(&setup, extra);
        setup.v[1] = s->values[0];
        setup.v[2] = s->values[1];
        setup.v[3] = s->values[2];
        setup.v[4] = s->values[3];
        setup.v[5] = s->values[4];
        setup.v[6] = s->values[5];
        setup.v[7] = s->values[6];
        setup.v[8] = s->values[7];
        setup.v[13] = s->fall;
        FldRainSetSetup(&setup, 0xFFFF);
        if (o->flags & OCC_OPTION_1) {
            FldRainSetFlags(o->params.rain.flags, 0xFFFF);
        }
        break;
    }
}
