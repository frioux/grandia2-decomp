/* Occasion handlers: pulsing alpha, collapsing parts, wipes and rain. */
#pragma cc 991111-01
#include "common.h"
#include "field_occ.h"
#include "field_gph.h"
#include "field_party.h"
#include "field_tenant.h"

#include "field_gph.h"
#include "field_chr.h"

extern TenantChr *ChrTenantGet(u32);
extern FieldActorModel *FldObjGet(s32);
void OccEnd(struct OccEntry *);
f32 OccEase(s32, f32);
void ChrObjGetPositionOccOp(FieldNode *, f32 *);
f32 OccRandSpread(f32);
void ChrObjSetPositionOccOp(FieldNode *, f32 *);
extern void GphWipeStop(OccWipe *);
extern void GphWipeStart(s16, s16, s16);
void FldRainStart(RainStart *);
void FldRainGetSetup(f32 *, f32 *);
void FldRainSetSetup(f32 *, s32);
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
void OccAlphaPulseForward(OccEntry *o) {
    OccAlphaPulse *a = &o->params.alphaPulse;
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
    FieldNode *o;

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
void OccPartCollapseForward(OccEntry *o) {
    OccPartCollapse *a = &o->params.partCollapse;
    f32 v[3];
    FieldActorModel *m;
    s32 st;
    s32 i;
    s32 j;
    s32 k;
    f32 f;
    FieldNode *o;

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
    FieldNode *o;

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
    f32 setup[RAIN_SETUP_SIZE];
    f32 counts[12];
    s32 i;
    s32 splashMode;

    switch (o->params.rain.action) {
    case OCC_RAIN_START:
        FldRainStart(&o->params.rain.start);
        if (s->preroll > 0) {
            FldRainGetSetup(setup, counts);
            splashMode = setup[RAIN_SPLASH_MODE];
            setup[RAIN_SPLASH_MODE] = 0;
            FldRainSetSetup(setup, 1 << RAIN_SPLASH_MODE);
            for (i = 0; i < s->preroll; i++) {
                FldRainUpdate();
            }
            setup[RAIN_SPLASH_MODE] = splashMode;
            FldRainSetSetup(setup, 1 << RAIN_SPLASH_MODE);
        }
        if (o->flags & OCC_OPTION_1) {
            FldRainSetFlags(s->look, RAIN_ALL);
        }
        break;
    case OCC_RAIN_STOP:
        FldRainFree();
        break;
    case OCC_RAIN_CHANGE:
        FldRainGetSetup(setup, counts);
        setup[RAIN_TOP] = s->start.top;
        setup[RAIN_BOTTOM] = s->start.bottom;
        setup[RAIN_SPREAD] = s->start.spread;
        setup[RAIN_DROP_RATE] = s->start.dropRate;
        setup[RAIN_VELOCITY_X] = s->start.velocity[0];
        setup[RAIN_VELOCITY_Y] = s->start.velocity[1];
        setup[RAIN_VELOCITY_Z] = s->start.velocity[2];
        setup[RAIN_STREAK] = s->start.streak;
        setup[RAIN_SPLASH_MODE] = s->start.splashMode;
        FldRainSetSetup(setup, RAIN_ALL);
        if (o->flags & OCC_OPTION_1) {
            FldRainSetFlags(o->params.rain.look, RAIN_ALL);
        }
        break;
    }
}
