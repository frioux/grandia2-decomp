/* Occasion handlers: timed motions, character flags and the lens flare. */
#include "common.h"
#include "field_occ.h"
#include "field_party.h"
#include "field_tenant.h"
#include "field_gph.h"
#include "field_chr.h"

/* a tenant (model) or a party member (model2), as the handler treats both */
typedef struct {
    u8 unk0[0x8];
    u16 flags;
    u16 actFlags;
    FieldActorModel *model;
    u8 unk10[0x14];
    FieldActorModel *model2;
} OccWho;

typedef struct {
    s16 kind;
    s16 id;
    s16 unk4;
    s16 unk6;
    s16 mot;
    s16 turning;
    s16 turn;
    s16 unkE;
    s32 unk10;
    f32 endSpeed;
    FieldActorModel *model;
    f32 turnStep;
    f32 length;
    f32 frame;
} OccWalk;

typedef struct {
    u16 kind;
    s16 values[4];
} Setting;

typedef struct {
    u8 unk0[0x20];
    Setting setting;
} Command;

void OccEnd(OccEntry *);
TenantChr *ChrTenantGet(s16);
FieldActor *PartyGetMemberById(s16);
FieldActorModel *FldObjGet(s16);
void ChrObjSetMotionNumberOccOp(FieldActorModel *, s32);
void ChrObjSetFlagsOccOp(FieldActorModel *, s32, s32);
f32 ChrMotGetLastFrame(FieldActorModel *);
void ChrObjSetMotionFrameOccOp(FieldActorModel *, f32);
extern void FldLensFlareSetColor(s16, s16 *);

void OccMotionTimedForwardStart(OccEntry *obj) {
    OccMotionTimed *a = (OccMotionTimed *)((u8 *)(obj) + 0x20);
    FieldActorModel *m;
    OccWho *o;

    switch (a->target) {
    case 0:
        m = FldObjGet(a->id);
        if (m == 0) {
            OccEnd(obj);
            return;
        }
        break;
    case 1:
        o = (OccWho *)ChrTenantGet(a->id);
        if (o == 0) {
            OccEnd(obj);
            return;
        }
        m = o->model;
        o->flags |= 0x40;
        break;
    case 2:
    case 3:
        if (a->target == 2) {
            o = (OccWho *)PartyGetMemberById(a->id);
        } else {
            o = (OccWho *)PartyMemberGet(a->id);
        }
        if (o == 0) {
            OccEnd(obj);
            return;
        }
        m = o->model2;
        o->flags |= 0x40;
        break;
    default:
        OccEnd(obj);
        return;
    }
    {
        s32 n;
        if (a->unk4 > 0) {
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
    a->model = (s32)m;
    a->turnStep = a->turn / a->length;
    if (obj->flags & 0x200) {
        if (a->speed >= 0.099) {
            m->motSpeed = a->speed;
        }
        a->turnStep *= m->motSpeed;
    }
    a->turnStep *= m->motSpeed;
    obj->timer = 1;
}

void OccMotionTimedForward(OccEntry *o) {
    OccWalk *s = (OccWalk *)o->params.raw;
    FieldActorModel *m = s->model;
    TenantChr *e = 0;
    FieldActor *f = 0;
    s32 n;

    switch (((OccWalk *)o->params.raw)->kind) {
    case 1:
        e = ChrTenantGet(s->id);
        break;
    case 2:
    case 3:
        if (s->kind == 2) {
            f = PartyGetMemberById(s->id);
        } else {
            f = PartyMemberGet(s->id);
        }
        break;
    }
    s->frame += m->motSpeed;
    if (s->length < s->frame) {
        if (s->turn != 0) {
            if (e != 0) {
                e->dir += (s32)((double)s->turn * 65536.0 / 360.0);
            } else if (f != 0) {
                f->direction += (s32)((double)s->turn * 65536.0 / 360.0);
            }
        }
        if (o->flags & 0x200) {
            if (s->endSpeed >= 0.099) {
                m->motSpeed = s->endSpeed;
            }
        }
        n = s->mot;
        if (n != 0) {
            if (s->unk4 > 0) {
                n = (s16)(s->mot | 0x80);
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
        ChrObjSetMotionFrameOccOp(m, s->frame);
        if (s->turning != 0) {
            if (e != 0) {
                e->dir += (s32)(s->turnStep * 65536.0 / 360.0);
            } else if (f != 0) {
                f->direction += (s32)(s->turnStep * 65536.0 / 360.0);
            }
        }
        o->timer = 1;
    }
}

void OccChrFlagsForward(u8 *arg0) {
    OccChrFlags *a = (OccChrFlags *)((u8 *)(arg0) + 0x20);
    TenantChr *o;
    FieldActor *p;

    switch (a->target) {
    case 0:
        o = ChrTenantGet(a->id);
        if (o == 0) {
            break;
        }
        if (a->op[0] == 1) {
            o->flags |= 0x8;
        } else if (a->op[0] == 2) {
            o->flags &= ~0x8;
        }
        if (a->op[1] == 1) {
            o->flags |= 0x4;
        } else if (a->op[1] == 2) {
            o->flags &= ~0x4;
        }
        if (a->op[2] == 1) {
            o->flags |= 0x400;
        } else if (a->op[2] == 2) {
            o->flags &= ~0x400;
        }
        if (a->op[3] == 1) {
            o->flags |= 0x800;
        } else if (a->op[3] == 2) {
            o->flags &= ~0x800;
        }
        if (a->op[4] == 1) {
            o->model->attr &= ~2;
        } else if (a->op[4] == 2) {
            o->model->attr |= 2;
        }
        if (a->op[5] == 1) {
            o->flags |= 0x80;
        } else if (a->op[5] == 2) {
            o->flags &= ~0x80;
        }
        if (a->op[6] == 1) {
            o->flags |= 0x20;
        } else if (a->op[6] == 2) {
            o->flags &= ~0x20;
        }
        if (a->op[7] == 1) {
            o->flags &= ~0x1002;
        } else if (a->op[7] == 2) {
            o->flags |= 0x1002;
        }
        if (a->op[8] == 1) {
            o->flags2 |= 1;
        } else if (a->op[8] == 2) {
            o->vel[0] = 0;
            o->flags2 &= ~1;
            o->vel[1] = 0;
            o->vel[2] = 0;
        }
        if (a->op[9] == 1) {
            o->flags |= 0x200;
        } else if (a->op[9] == 2) {
            o->flags &= ~0x200;
        }
        if (a->op[10] == 1) {
            o->flags2 &= ~2;
        } else if (a->op[10] == 2) {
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
        if (a->op[0] == 1) {
            p->attr |= 0x8;
        } else if (a->op[0] == 2) {
            p->attr &= ~0x8;
        }
        if (a->op[1] == 1) {
            p->attr |= 0x4;
        } else if (a->op[1] == 2) {
            p->attr &= ~0x4;
        }
        if (a->op[2] == 1) {
            p->attr |= 0x400;
        } else if (a->op[2] == 2) {
            p->attr &= ~0x400;
        }
        if (a->op[3] == 1) {
            p->attr |= 0x800;
        } else if (a->op[3] == 2) {
            p->attr &= ~0x800;
        }
        if (a->op[4] == 1) {
            p->model->attr &= ~2;
        } else if (a->op[4] == 2) {
            p->model->attr |= 2;
        }
        if (a->op[5] == 1) {
            p->attr |= 0x80;
        } else if (a->op[5] == 2) {
            p->attr &= ~0x80;
        }
        break;
    }
}

void OccLensFlareForward(Command *command) {
    Setting *setting = &command->setting;
    s16 values[4];

    if (setting->kind < 8) {
        values[0] = setting->values[0];
        values[1] = setting->values[1];
        values[2] = setting->values[2];
        values[3] = setting->values[3];
        FldLensFlareSetColor(setting->kind, values);
    }
}
