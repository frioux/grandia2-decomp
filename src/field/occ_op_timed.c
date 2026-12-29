/* Occasion handlers: timed motions, character flags and the lens flare. */
#include "common.h"
#include "field_occ.h"
#include "field_party.h"
#include "field_tenant.h"
#include "field_gph.h"
#include "field_chr.h"

void OccEnd(OccEntry *);
TenantChr *ChrTenantGet(s16);
FieldActor *PartyGetMemberById(s16);
FieldActorModel *FldObjGet(s16);
void ChrObjSetMotionNumberOccOp(FieldActorModel *, s32);
void ChrObjSetFlagsOccOp(FieldActorModel *, s32, s32);
f32 ChrMotGetLastFrame(FieldActorModel *);
void ChrObjSetMotionFrameOccOp(FieldActorModel *, f32);
extern void FldLensFlareSetColor(s16, s16 *);

/* plays a motion on a tenant, party member or object, turning as it goes */
void OccMotionTimedForwardStart(OccEntry *obj) {
    OccMotionTimed *a = &obj->params.motionTimed;
    FieldActorModel *m;
    TenantChr *t;
    FieldActor *p;

    switch (a->target) {
    case 0:
        m = FldObjGet(a->id);
        if (m == 0) {
            OccEnd(obj);
            return;
        }
        break;
    case 1:
        t = ChrTenantGet(a->id);
        if (t == 0) {
            OccEnd(obj);
            return;
        }
        m = t->model;
        t->flags |= 0x40;
        break;
    case 2:
    case 3:
        if (a->target == 2) {
            p = PartyGetMemberById(a->id);
        } else {
            p = PartyMemberGet(a->id);
        }
        if (p == 0) {
            OccEnd(obj);
            return;
        }
        m = p->model;
        p->attr |= 0x40;
        break;
    default:
        OccEnd(obj);
        return;
    }
    {
        s32 n;
        if (a->secondSet > 0) {
            n = (s16)(a->mot | 0x80);
        } else {
            n = a->mot;
        }
        ChrObjSetMotionNumberOccOp(m, n);
    }
    ChrObjSetFlagsOccOp(m, 0xC00, 1);
    ChrObjSetFlagsOccOp(m, 0x1000, 0);
    a->length = ChrMotGetLastFrame(m);
    a->frame.i = 0;
    ChrObjSetMotionFrameOccOp(m, a->frame.f);
    a->model = m;
    a->turnStep = a->turn / a->length;
    if (obj->flags & OCC_OPTION_2) {
        if (a->speed >= 0.099) {
            m->motSpeed = a->speed;
        }
        a->turnStep *= m->motSpeed;
    }
    a->turnStep *= m->motSpeed;
    obj->timer = 1;
}

/* a frame of it; at its end the last turn, the next motion and its speed */
void OccMotionTimedForward(OccEntry *o) {
    OccMotionTimed *s = &o->params.motionTimed;
    FieldActorModel *m = s->model;
    TenantChr *e = 0;
    FieldActor *f = 0;
    s32 n;

    switch (o->params.motionTimed.target) {
    case 1:
        e = ChrTenantGet(s->id);
        break;
    case 2:
    case 3:
        if (s->target == 2) {
            f = PartyGetMemberById(s->id);
        } else {
            f = PartyMemberGet(s->id);
        }
        break;
    }
    s->frame.f += m->motSpeed;
    if (s->length < s->frame.f) {
        if (s->turnEnd != 0) {
            if (e != 0) {
                e->dir += (s32)((double)s->turnEnd * 65536.0 / 360.0);
            } else if (f != 0) {
                f->direction += (s32)((double)s->turnEnd * 65536.0 / 360.0);
            }
        }
        if (o->flags & OCC_OPTION_2) {
            if (s->nextSpeed >= 0.099) {
                m->motSpeed = s->nextSpeed;
            }
        }
        n = s->nextMot;
        if (n != 0) {
            if (s->secondSet > 0) {
                n = (s16)(s->nextMot | 0x80);
            }
        } else {
            n = 1;
            if (e != 0) {
                e->flags &= ~0x40;
            }
            if (f != 0) {
                f->attr &= ~0x40;
            }
        }
        ChrObjSetMotionNumberOccOp(m, n);
        ChrObjSetMotionFrameOccOp(m, 0.0f);
        ChrObjSetFlagsOccOp(m, 0x1000, 1);
        o->timer = 0;
    } else {
        ChrObjSetMotionFrameOccOp(m, s->frame.f);
        if (s->turn != 0) {
            if (e != 0) {
                e->dir += (s32)(s->turnStep * 65536.0 / 360.0);
            } else if (f != 0) {
                f->direction += (s32)(s->turnStep * 65536.0 / 360.0);
            }
        }
        o->timer = 1;
    }
}

/* sets or clears flags of a tenant or party member */
void OccChrFlagsForward(OccEntry *entry) {
    OccChrFlags *a = &entry->params.chrFlags;
    TenantChr *o;
    FieldActor *p;

    switch (a->target) {
    case 0:
        o = ChrTenantGet(a->id);
        if (o == 0) {
            break;
        }
        if (a->op[0] == OCC_FLAG_OP_SET) {
            o->flags |= 0x8;
        } else if (a->op[0] == OCC_FLAG_OP_CLEAR) {
            o->flags &= ~0x8;
        }
        if (a->op[1] == OCC_FLAG_OP_SET) {
            o->flags |= 0x4;
        } else if (a->op[1] == OCC_FLAG_OP_CLEAR) {
            o->flags &= ~0x4;
        }
        if (a->op[2] == OCC_FLAG_OP_SET) {
            o->flags |= 0x400;
        } else if (a->op[2] == OCC_FLAG_OP_CLEAR) {
            o->flags &= ~0x400;
        }
        if (a->op[3] == OCC_FLAG_OP_SET) {
            o->flags |= 0x800;
        } else if (a->op[3] == OCC_FLAG_OP_CLEAR) {
            o->flags &= ~0x800;
        }
        if (a->op[4] == OCC_FLAG_OP_SET) {
            o->model->attr &= ~2;
        } else if (a->op[4] == OCC_FLAG_OP_CLEAR) {
            o->model->attr |= 2;
        }
        if (a->op[5] == OCC_FLAG_OP_SET) {
            o->flags |= 0x80;
        } else if (a->op[5] == OCC_FLAG_OP_CLEAR) {
            o->flags &= ~0x80;
        }
        if (a->op[6] == OCC_FLAG_OP_SET) {
            o->flags |= 0x20;
        } else if (a->op[6] == OCC_FLAG_OP_CLEAR) {
            o->flags &= ~0x20;
        }
        if (a->op[7] == OCC_FLAG_OP_SET) {
            o->flags &= ~0x1002;
        } else if (a->op[7] == OCC_FLAG_OP_CLEAR) {
            o->flags |= 0x1002;
        }
        if (a->op[8] == OCC_FLAG_OP_SET) {
            o->flags2 |= 1;
        } else if (a->op[8] == OCC_FLAG_OP_CLEAR) {
            o->vel[0] = 0;
            o->flags2 &= ~1;
            o->vel[1] = 0;
            o->vel[2] = 0;
        }
        if (a->op[9] == OCC_FLAG_OP_SET) {
            o->flags |= 0x200;
        } else if (a->op[9] == OCC_FLAG_OP_CLEAR) {
            o->flags &= ~0x200;
        }
        if (a->op[10] == OCC_FLAG_OP_SET) {
            o->flags2 &= ~2;
        } else if (a->op[10] == OCC_FLAG_OP_CLEAR) {
            o->flags2 |= 2;
        }
    case 1:
    case 2:
        if (a->target == 1) {
            p = PartyGetMemberById(a->id);
        } else if (a->target == 2) {
            p = PartyMemberGet(a->id);
        } else {
            break;
        }
        if (p == 0) {
            break;
        }
        if (a->op[0] == OCC_FLAG_OP_SET) {
            p->attr |= 0x8;
        } else if (a->op[0] == OCC_FLAG_OP_CLEAR) {
            p->attr &= ~0x8;
        }
        if (a->op[1] == OCC_FLAG_OP_SET) {
            p->attr |= 0x4;
        } else if (a->op[1] == OCC_FLAG_OP_CLEAR) {
            p->attr &= ~0x4;
        }
        if (a->op[2] == OCC_FLAG_OP_SET) {
            p->attr |= 0x400;
        } else if (a->op[2] == OCC_FLAG_OP_CLEAR) {
            p->attr &= ~0x400;
        }
        if (a->op[3] == OCC_FLAG_OP_SET) {
            p->attr |= 0x800;
        } else if (a->op[3] == OCC_FLAG_OP_CLEAR) {
            p->attr &= ~0x800;
        }
        if (a->op[4] == OCC_FLAG_OP_SET) {
            p->model->attr &= ~2;
        } else if (a->op[4] == OCC_FLAG_OP_CLEAR) {
            p->model->attr |= 2;
        }
        if (a->op[5] == OCC_FLAG_OP_SET) {
            p->attr |= 0x80;
        } else if (a->op[5] == OCC_FLAG_OP_CLEAR) {
            p->attr &= ~0x80;
        }
        break;
    }
}

/* sets one of the lens flare's colours */
void OccLensFlareForward(OccEntry *o) {
    OccLensFlare *setting = &o->params.lensFlare;
    s16 values[4];

    if (setting->kind < 8) {
        values[0] = setting->values[0];
        values[1] = setting->values[1];
        values[2] = setting->values[2];
        values[3] = setting->values[3];
        FldLensFlareSetColor(setting->kind, values);
    }
}
