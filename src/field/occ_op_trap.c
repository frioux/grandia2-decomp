/* Occasion handlers: traps, camera, shaking, sound, object parameters, character flags, ladders and walking. */
#include "common.h"
#include "field_occ.h"
#include "slots.h"
#include "field_gph.h"
#include "field_chr.h"
#include "field_party.h"
#include "field_tenant.h"

typedef struct {
    u8 unk0[0x1C];
    s16 max;
    s16 hp;
    u8 unk20[0x3E];
    u8 resist;
    u8 unk5F[0x8];
    u8 status;
    u8 unk68[0x4];
} TrapStat;

typedef struct {
    s16 id;
    s16 part;
    s16 last;
    s16 occ;
    f32 min;
    f32 max;
    f32 min2;
    f32 max2;
    s32 unk18;
    s16 state;
} OccVis;

typedef struct {
    s32 unk0;
    u32 flags;
    s32 unk8;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
    u8 unk30[0x2];
    u16 drawFlags;
    u8 unk34[0x2];
    u16 unk36;
    u16 attr;
    u16 gsFlags;
    f32 color[3];
    f32 ambient[3];
    f32 cullSphere[4];
} GphPart;

typedef struct {
    s32 unk0;
    s32 flags;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
    u16 partCount;
    u8 unk2E[0x4];
    u16 drawFlags;
    void *parts;
    u8 unk38[0x1C];
    f32 cullSphere[4];
    s32 motionMode;
    f32 blend;
} GphModel;

void OccEnd(OccEntry *);
extern s32 ScriptFlagTestBit(s32, s32, s32);
extern TrapStat *gMembers;
void MemberRecalcStats(TrapStat *, s32, s32, s32, s32);
void MemberEquip(TrapStat *, s32, s32, s32);
void FldMoveCmdGlobalAdd22(s32, s32);
s32 SndAlloc(s32);
void SndPlay(s32, s32);
void FldObjMoveVelocityDirect(void *, f32 *, s32, f32);
extern s32 gCamAnglePitch;
extern s32 gCamAngleYaw;
GphModel *FldObjGet(s32);
GphPart *ChrModelFindPart(GphModel *, s32);
s32 EvtAreaGetResult(s32);
s32 CamScrStart(s32);
extern f32 occObjParamSlots[];
void ChrModelSetPartsHidden(GphModel *, s32);
TenantChr *ChrTenantGet(s32);
FieldActor *PartyGetMemberById(s32);
void ChrTenantAiSetMode(TenantChr *, s32);
void FieldBattleStart(TenantChr *);
void ChrTenantSlotsReload(TenantChr *);
extern void ChrLadderStart(void *, f32);
void *EvtAreaGet(s32);
s32 EvtFlagGetByType(s32, s32);
s32 EvtFlagSetByType(s16, s16, s32);
void ChrObjSetFlagsOccOp(void *, s32, s32);
void ChrObjSetMotionNumberOccOp(void *, s32);
void FldObjMoveTo(void *, f32 *, s32, f32);
void FldObjMoveToDirect(void *, f32 *, s32, f32);
void FldObjMoveVelocity(void *, f32 *, s32, f32);
void VecRotateY(f32 *, s32);
void GuestPerchStep(s32);

void OccTrapForwardStart(OccEntry *o) {
    if (ScriptFlagTestBit(0x19, 0, 1) != 0) {
        OccEnd(o);
        return;
    }
    o->timer = 1;
}

void OccTrapForward(OccEntry *o) {
    OccTrap *s = (OccTrap *)o->params.raw;
    s32 hit[4];
    s32 i;
    FieldActor *c;

    for (i = 0; i < 4; i++) {
        hit[i] = 0;
        if ((s->mask >> i) & 1) {
            c = PartyMemberGet(i);
            if (c != 0 && !(c->attr & 0x1000)) {
                TrapStat st;
                TrapStat *p;
                f32 rate;
                hit[i] = 1;
                p = (TrapStat *)((u8 *)gMembers + (c->chrNo - 1) * 0x6C);
                (*(void *(**)(void *, void *, s32))memcpySlot)(&st, p, 0x6C);
                MemberRecalcStats(&st, 0, 0, 0, 3);
                MemberEquip(&st, -1, 0, 3);
                if (p->hp > 0) {
                    switch (s->damage) {
                    case 1:
                        rate = 0.05f;
                        hit[i] = 2;
                        break;
                    case 2:
                        rate = 0.1f;
                        hit[i] = 2;
                        break;
                    case 3:
                        rate = 0.15f;
                        hit[i] = 2;
                        break;
                    default:
                        rate = 0.0f;
                        break;
                    }
                    p->hp -= (s32)(st.max * rate);
                    if (p->hp <= 0) {
                        p->hp = 1;
                    }
                }
                if (o->flags & 0x100) {
                    if (!(st.resist & 1)) {
                        p->status |= 1;
                        hit[i] = 2;
                    }
                }
                if (o->flags & 0x200) {
                    if (!(st.resist & 0x20)) {
                        p->status |= 0x20;
                        hit[i] = 2;
                    }
                }
                FldMoveCmdGlobalAdd22(i, 0x3C);
            }
        }
    }
    if (hit[0] == 2 || hit[1] == 2 || hit[2] == 2 || hit[3] == 2) {
        SndPlay(SndAlloc(0x17), 0x17);
    }
    if (s->mask & 1) {
        c = PartyMemberGet(0);
        if (c != 0 && !(c->attr & 0x1000)) {
            f32 v[3];
            f32 spd;
            s32 k;
            s32 ang;
            f32 x;
            f32 cs;

            v[0] = 0.0f;
            switch (s->size) {
            case 1:
                v[1] = 23.3f;
                v[2] = -70.0f;
                spd = 10.0f;
                break;
            case 2:
                v[1] = 13.3f;
                v[2] = -35.0f;
                spd = 6.0f;
                break;
            case 0:
            default:
                v[1] = 16.7f;
                v[2] = -50.0f;
                spd = 8.0f;
                break;
            }
            if (o->flags & 0x400) {
                v[2] = -s->depth;
            }
            switch (s->knock) {
            case 1:
                v[1] = 0.0f;
                k = 2;
                break;
            case 2:
                k = 3;
                break;
            case 0:
            default:
                return;
            }
            switch (s->dir) {
            case 0:
                ang = 0x8000 - c->direction;
                break;
            case 1:
                ang = 0;
                break;
            case 2:
                ang = -0x2000;
                break;
            case 3:
                ang = -0x4000;
                break;
            case 4:
                ang = -0x6000;
                break;
            case 5:
                ang = -0x8000;
                break;
            case 6:
                ang = -0xA000;
                break;
            case 7:
                ang = -0xC000;
                break;
            case 8:
                ang = -0xE000;
                break;
            }
            x = -njSin(ang) * v[2];
            cs = njCos(ang);
            v[0] = x;
            v[2] = cs * v[2];
            ((void (*)(void *, f32 *, f32, s32))FldObjMoveVelocityDirect)(c, v, spd, k);
        }
    }
}

void OccCamAngleHideForward(OccEntry *o) {
    OccVis *s = (OccVis *)o->params.raw;
    f32 ang;
    f32 lo;
    f32 hi;
    s32 show;
    s32 i;

    show = 1;
    if (s->occ >= 0) {
        if (EvtAreaGetResult(s->occ) & 1) {
            show = 0;
        }
    }
    if ((o->flags & 0x200) && show == 1) {
        ang = gCamAnglePitch * 360.0 / 65536.0;
        lo = s->min;
        hi = s->max;
        if (lo > hi) {
            if (0.0f <= ang) {
                if (lo <= ang) {
                    show = 0;
                }
            } else {
                goto up1;
            }
        } else if (lo <= ang) {
        up1:
            if (ang <= hi) {
                show = 0;
            }
        }
    }
    if ((o->flags & 0x400) && show == 1) {
        ang = gCamAngleYaw * 360.0 / 65536.0;
        lo = s->min2;
        hi = s->max2;
        if (lo > hi) {
            if (0.0f <= ang) {
                if (lo <= ang) {
                    show = 0;
                }
            } else {
                goto up2;
            }
        } else if (lo <= ang) {
        up2:
            if (ang <= hi) {
                show = 0;
            }
        }
    }
    if (s->state != show) {
        s->state = show;
        if (o->flags & 0x100) {
            GphModel *m = FldObjGet(s->id);
            if (m != 0) {
                for (i = s->part; i <= s->last; i++) {
                    GphPart *p = ChrModelFindPart(m, i);
                    if (p != 0) {
                        if (show == 0) {
                            p->flags |= 8;
                        } else {
                            p->flags &= ~8;
                        }
                    }
                }
            }
        } else {
            for (i = 0; i <= s->last; i++) {
                GphModel *m = FldObjGet(s->id + i);
                if (m != 0) {
                    if (show == 0) {
                        m->flags |= 8;
                    } else {
                        m->flags &= ~8;
                    }
                }
            }
        }
    }
}

void OccCamScriptForward(OccEntry *o) {
    OccCamScript *s = (( OccCamScript *)((u8 *)(o) + 0x20));
    if (s->mode == 0) {
        CamScrStart(s->script);
    }
}

static inline s32 MaxOf(s32 a, s32 b) {
    return a < b ? b : a;
}

static inline s32 MaxOf2(s32 a, s32 b) {
    return a > b ? a : b;
}

void OccShakeForwardStart(OccEntry *o) {
    OccShake *s = (( OccShake *)((u8 *)(o) + 0x20));
    GphModel *e;
    s32 i;
    s32 m;
    s32 t;

    e = FldObjGet((( OccShake *)((u8 *)(o) + 0x20))->id);
    if (e == ((void *)0)) {
        OccEnd(o);
        return;
    }
    if (s->part != 0) {
        GphPart *n = ChrModelFindPart(e, s->part);
        s->base[0] = n->rot[0];
        s->base[1] = n->rot[1];
        s->base[2] = n->rot[2];
        s->rot[0] = n->rot[0];
        s->rot[1] = n->rot[1];
        s->rot[2] = n->rot[2];
    } else {
        s->base[0] = e->rot[0];
        s->base[1] = e->rot[1];
        s->base[2] = e->rot[2];
        s->rot[0] = e->rot[0];
        s->rot[1] = e->rot[1];
        s->rot[2] = e->rot[2];
    }
    o->timer = 1;
    m = 0;
    for (i = 0; i < 3; i++) {
        t = abs(s->amp[i]);
        if (m < t) {
            m = t;
        }
    }
    switch (s->decayMode) {
    case 0:
        s->decay = 0;
        break;
    case 1:
        s->decay = m * 0.1;
        break;
    case 2:
        s->decay = m * 0.05;
        break;
    case 3:
        s->decay = m * 0.2;
        break;
    }
    for (i = 0; i < 3; i++) {
        if (s->amp[i] > 0) {
            s->dir[i] = 1;
            s->swing[i] = s->amp[i];
            s->speed[i] = s->swing[i];
        } else if (s->amp[i] < 0) {
            s->dir[i] = -1;
            {
                s32 u = s->amp[i];
                s->swing[i] = -u;
                s->speed[i] = u;
            }
        } else {
            s->dir[i] = 0;
        }
        s->wait[i] = s->delay[i];
    }
}

void OccShakeForward(OccEntry *o) {
    OccShake *s = (( OccShake *)((u8 *)(o) + 0x20));
    GphModel *e;
    GphPart *n;
    s32 i;
    s32 t;
    s32 d;
    s32 r;

    e = FldObjGet((( OccShake *)((u8 *)(o) + 0x20))->id);
    if (s->part != 0) {
        n = ChrModelFindPart(e, s->part);
    } else {
        n = ((void *)0);
    }
    for (i = 0; i < 3; i++) {
        if (s->wait[i] != 0) {
            s->wait[i]--;
            continue;
        }
        if (s->dir[i] == 0) {
            continue;
        }
        t = s->rot[i] + s->speed[i];
        s->rot[i] = t;
        if (n != ((void *)0)) {
            n->rot[i] = t;
        } else {
            e->rot[i] = t;
        }
        if (s->dir[i] > 0) {
            t = s->speed[i];
            r = t - s->accel;
            if (r <= 0 && t > 0) {
                s->speed[i] = -t;
            } else {
                s->speed[i] = r;
            }
            if (s->base[i] < s->rot[i]) {
                continue;
            }
            d = s->swing[i] - s->decay;
            s->swing[i] = d;
            if (s->decay < d) {
                s->speed[i] = -d;
                s->dir[i] = -1;
            } else {
                s->dir[i] = 0;
            }
        } else if (s->dir[i] < 0) {
            t = s->speed[i];
            r = t + s->accel;
            if (r >= 0 && t < 0) {
                s->speed[i] = -t;
            } else {
                s->speed[i] = r;
            }
            if (s->rot[i] < s->base[i]) {
                continue;
            }
            d = s->swing[i] - s->decay;
            s->swing[i] = d;
            if (s->decay < d) {
                s->speed[i] = d;
                s->dir[i] = 1;
            } else {
                s->dir[i] = 0;
            }
        }
    }
    if (s->dir[0] == 0 && s->dir[1] == 0 && s->dir[2] == 0) {
        o->timer = 0;
    } else {
        o->timer = 1;
    }
}

void OccSoundForward(OccEntry *o) {
    s16 *sound = (s16 *)o->params.raw;

    SndPlay(SndAlloc(*sound), *sound);
}

void OccObjParamForwardStart(OccEntry *o) {
    OccObjParam *s = (( OccObjParam *)((u8 *)(o) + 0x20));
    GphModel *e;

    switch (s->type) {
    case 0:
        switch (s->op) {
        case 1:
            e = FldObjGet((( OccObjParam *)((u8 *)(o) + 0x20))->id);
            if (e == ((void *)0)) {
                OccEnd(o);
                return;
            }
            s->saved = *(f32 *)((u8 *)e + 0x60);
            *(f32 *)((u8 *)e + 0x60) = s->value;
            o->timer = s->time;
            break;
        case 0:
        case 2:
        case 3:
            o->timer = 1;
            break;
        }
        break;
    case 1:
    case 2:
        o->timer = 1;
        break;
    }
}

void OccObjParamForward(OccEntry *o) {
    OccObjParam *s = (( OccObjParam *)((u8 *)(o) + 0x20));
    GphModel *m;
    s32 i;
    s32 j;

    switch (s->type) {
    case 0:
        switch (s->op) {
        case 0:
            for (i = 0; i <= s->last; i++) {
                GphModel *e = FldObjGet(s->id + i);
                if (e != ((void *)0)) {
                    e->cullSphere[3] = s->value;
                }
            }
            break;
        case 1: {
            GphModel *e = FldObjGet((( OccObjParam *)((u8 *)(o) + 0x20))->id);
            if (o->timer == 0) {
                e->cullSphere[3] = s->saved;
            }
            break;
        }
        case 2: {
            GphModel *e = FldObjGet((( OccObjParam *)((u8 *)(o) + 0x20))->id);
            occObjParamSlots[s->slot] = e->cullSphere[3];
            e->cullSphere[3] = s->value;
            break;
        }
        case 3: {
            GphModel *e = FldObjGet((( OccObjParam *)((u8 *)(o) + 0x20))->id);
            e->cullSphere[3] = occObjParamSlots[s->slot];
            break;
        }
        }
        break;
    case 1:
        if (s->part == 0) {
            for (j = 0; j <= s->last; j++) {
                m = FldObjGet(s->id + j);
                if (m != ((void *)0)) {
                    ChrModelSetPartsHidden(m, s->unk14);
                }
            }
        } else {
            m = FldObjGet((( OccObjParam *)((u8 *)(o) + 0x20))->id);
            if (m != ((void *)0)) {
                for (j = 0; j <= s->last; j++) {
                    GphPart *n = ChrModelFindPart(m, s->part + j);
                    if (n != ((void *)0)) {
                        if (s->unk14 == 0) {
                            n->gsFlags = (s16)n->gsFlags & ~1;
                        } else {
                            n->gsFlags |= 1;
                        }
                    }
                }
            }
        }
        break;
    case 2:
        for (j = 0; j <= s->last; j++) {
            GphModel *e = FldObjGet(s->id + j);
            if (e != ((void *)0)) {
                if (s->unk14 == 0) {
                    e->drawFlags &= ~2;
                } else {
                    e->drawFlags |= 2;
                }
            }
        }
        break;
    }
}

void OccChrFlagForward(OccEntry *o) {
    OccChrFlag *s = (OccChrFlag *)((u8 *)(o) + 0x20);

    switch (((OccChrFlag *)((u8 *)(o) + 0x20))->target) {
    case 0: {
        TenantChr *e = ChrTenantGet(s->id);
        if (e == 0) {
            break;
        }
        switch (s->op) {
        case 0:
            FieldBattleStart(e);
            NO_TAIL_CALL();
            break;
        case 1:
            ChrTenantAiSetMode(e, s->aiMode);
            NO_TAIL_CALL();
            break;
        case 2:
            if (s->clear == 0) {
                e->flags |= 0x20;
            } else {
                e->flags &= ~0x20;
            }
            break;
        case 3:
            if (s->clear == 0) {
                e->flags |= 0x8;
            } else {
                e->flags &= ~0x8;
            }
            break;
        case 4:
            if (s->clear == 0) {
                e->flags |= 0x4;
            } else {
                e->flags &= ~0x4;
            }
            break;
        case 5:
            if (s->clear == 0) {
                e->flags |= 0x400;
            } else {
                e->flags &= ~0x400;
            }
            break;
        case 6:
            if (s->clear == 0) {
                e->flags |= 0x800;
            } else {
                e->flags &= ~0x800;
            }
            break;
        case 7:
            if (s->clear == 0) {
                e->flags |= 0x200;
            } else {
                e->flags &= ~0x200;
            }
            break;
        case 8:
            if (s->clear == 0) {
                e->flags &= ~0x1002;
            } else {
                e->flags |= 0x1002;
            }
            break;
        case 9:
            if (s->clear == 0) {
                e->model->attr &= ~2;
            } else {
                e->model->attr |= 2;
            }
            break;
        case 10:
            if (s->clear == 0) {
                e->flags2 |= 1;
            } else {
                e->vel[2] = 0;
                e->vel[0] = 0;
                e->vel[1] = 0;
                e->flags2 &= ~1;
            }
            break;
        case 11:
            if (s->clear == 0) {
                e->flags2 &= ~2;
            } else {
                e->flags2 |= 2;
            }
            break;
        case 12:
            ChrTenantSlotsReload(e);
            NO_TAIL_CALL();
            break;
        case 13:
            if (s->clear == 0) {
                e->flags |= 0x80;
            } else {
                e->flags &= ~0x80;
            }
            break;
        }
        break;
    }
    case 1: {
        FieldActor *f = PartyGetMemberById(s->id);
        if (f == 0) {
            break;
        }
        switch (s->op) {
        case 0:
            break;
        case 3:
            if (s->clear == 0) {
                f->attr |= 0x8;
            } else {
                f->attr &= ~0x8;
            }
            break;
        case 4:
            if (s->clear == 0) {
                f->attr |= 0x4;
            } else {
                f->attr &= ~0x4;
            }
            break;
        case 5:
            if (s->clear == 0) {
                f->attr |= 0x400;
            } else {
                f->attr &= ~0x400;
            }
            break;
        case 6:
            if (s->clear == 0) {
                f->attr |= 0x800;
            } else {
                f->attr &= ~0x800;
            }
            break;
        case 9:
            if (s->clear == 0) {
                f->model->attr &= ~2;
            } else {
                f->model->attr |= 2;
            }
            break;
        case 13:
            if (s->clear == 0) {
                f->attr |= 0x80;
            } else {
                f->attr &= ~0x80;
            }
            break;
        }
        break;
    }
    }
}

void OccPlayerLadderForward(s32 arg0) {
    s32 var_s0;
    s32 var_s1;
    void *temp_s2;
    u8 *new_var3;
    short new_var4;
    u8 *new_var2;
    void *temp_v0;
    int new_var;
    temp_s2 = arg0 + 0x20;
    var_s1 = 0;
    var_s0 = 0;
    do {
    }
    while (0);
    new_var3 = (u8 *) temp_s2;
    do {
        new_var = 1;
        temp_v0 = PartyMemberGet(var_s0);
        if (temp_v0 != 0) {
            new_var2 = (u8 *) temp_v0;
            new_var4 = *((s16 *) (new_var2 + 6));
            var_s1 = ((new_var4 ^ 2) == 0) ? (var_s1 + new_var) : (var_s1);
        }
        var_s0 += new_var;
    }
    while (var_s0 < 4);
    if (var_s1 == 0) {
        ChrLadderStart(temp_s2, *((f32 *) (new_var3 + 0x18)));
        if (1) {
        }
    }
}

void OccChrMoveForwardStart(OccEntry *o) {
    OccChrMove *a = (OccChrMove *)o->params.raw;
    s32 fl;
    s32 i;
    f32 f;
    s32 unused[4]; /* the original frame has room for it */

    fl = 0;
    if (o->flags & 0x100) {
        fl = 1;
    }
    if (o->flags & 0x200) {
        fl |= 2;
    }
    if (a->speed > 0.0f) {
        o->timer = 1;
    } else {
        o->timer = 0;
    }
    switch (a->target) {
    case 0: {
        TenantChr *c = ChrTenantGet(a->id);
        FieldActorModel *m;
        if (c == 0 || (m = c->model) == 0) {
            break;
        }
        if (a->mode == 1) {
            o->timer = a->time;
            if (a->time == 0) {
                a->speed = 0.0f;
            } else {
                a->speed = 1.0f;
                f = 1.0f / a->time;
                a->vel[0] = (a->pos[0] - m->pos[0]) * f;
                a->vel[1] = (a->pos[1] - m->pos[1]) * f;
                a->vel[2] = (a->pos[2] - m->pos[2]) * f;
            }
        }
        if (a->speed > 0.0f) {
            if (a->mode != 0) {
                return;
            }
            FldObjMoveTo(c, a->pos, fl, a->speed);
            NO_TAIL_CALL();
            return;
        }
        m->pos[0] = a->pos[0];
        m->pos[1] = a->pos[1];
        m->pos[2] = a->pos[2];
        if (o->flags & 0x400) {
            c->dir = (s32)((double)a->yaw * 65536.0 / 360.0);
        }
        return;
    }
    case 1:
    case 5: {
        FieldActor *c;
        FieldActorModel *m;
        if (a->target == 1) {
            c = PartyGetMemberById(a->id);
        } else {
            c = PartyMemberGet(a->id);
        }
        if (c == 0 || (m = c->model) == 0) {
            break;
        }
        if (a->mode == 1) {
            o->timer = a->time;
            if (a->time == 0) {
                a->speed = 0.0f;
            } else {
                a->speed = 1.0f;
                f = 1.0f / a->time;
                a->vel[0] = (a->pos[0] - m->pos[0]) * f;
                a->vel[1] = (a->pos[1] - m->pos[1]) * f;
                a->vel[2] = (a->pos[2] - m->pos[2]) * f;
            }
        }
        if (a->speed > 0.0f) {
            if (a->mode != 0) {
                return;
            }
            FldObjMoveToDirect(c, a->pos, fl, a->speed);
            NO_TAIL_CALL();
            return;
        }
        m->pos[0] = a->pos[0];
        m->pos[1] = a->pos[1];
        m->pos[2] = a->pos[2];
        if (o->flags & 0x400) {
            c->direction = (s32)((double)a->yaw * 65536.0 / 360.0);
        }
        if (o->flags & 0x800) {
            c->onTarget = EvtAreaGet(a->area);
        }
        return;
    }
    case 2: {
        FieldActor *lead = PartyMemberGet(0);
        for (i = 1; i < 4; i++) {
            FieldActor *q = PartyMemberGet(i);
            if (q != 0) {
                if (a->speed > 0.0f) {
                    FldObjMoveToDirect(q, lead->model->pos, fl, a->speed);
                } else {
                    FieldActorModel *from = lead->model;
                    FieldActorModel *to = q->model;
                    to->pos[0] = from->pos[0];
                    to->pos[1] = from->pos[1];
                    to->pos[2] = from->pos[2];
                    if (o->flags & 0x400) {
                        q->direction = lead->direction;
                    }
                }
            }
        }
        return;
    }
    case 3: {
        FieldActor *c = PartyGetMemberById(9);
        if (EvtFlagGetByType(1, 0xCE) == 0) {
            if (a->speed > 0.0f) {
                c->attr |= 0x40;
                ChrObjSetFlagsOccOp(c->model, 0x1C00, 1);
                ChrObjSetFlagsOccOp(c->model, 0x300, 0);
                if (o->flags & 0x100) {
                    ChrObjSetMotionNumberOccOp(c->model, 4);
                    NO_TAIL_CALL();
                } else {
                    ChrObjSetMotionNumberOccOp(c->model, 2);
                    NO_TAIL_CALL();
                }
            } else {
                c->attr &= ~0x40;
                EvtFlagSetByType(1, 0xCE, 1);
                NO_TAIL_CALL();
            }
            return;
        }
        break;
    }
    case 4:
        if (EvtFlagGetByType(1, 0xCE) != 0) {
            EvtFlagSetByType(1, 0xCE, 0);
            o->timer = 0x5A;
            return;
        }
        break;
    case 6: {
        FieldActor *lead = PartyMemberGet(0);
        TenantChr *c = ChrTenantGet(a->id);
        if (c != 0) {
            if (lead != 0) {
                c->model->pos[0] = lead->model->pos[0];
                c->dir = lead->direction;
                c->model->pos[1] = lead->model->pos[1];
                o->timer = 0;
                c->model->pos[2] = lead->model->pos[2];
            }
        }
        return;
    }
    }
    o->timer = 0;
}

void OccChrMoveForward(OccEntry *o) {
    OccChrMove *a = (OccChrMove *)o->params.raw;
    s32 i;
    s32 n;

    switch (((OccChrMove *)o->params.raw)->target) {
    case 0: {
        TenantChr *c = ChrTenantGet(a->id);
        switch (a->mode) {
        case 0:
            if (c->moves != 0) {
                break;
            }
            if (o->flags & 0x400) {
                c->dir = (s32)((double)a->yaw * 65536.0 / 360.0);
            }
            return;
        case 1:
            if (o->timer > 0) {
                FldObjMoveVelocity(c, a->vel, (o->flags & 0x200) ? 2 : 0, 1.0f);
                return;
            }
            c->model->pos[0] = a->pos[0];
            c->model->pos[1] = a->pos[1];
            c->model->pos[2] = a->pos[2];
            if (o->flags & 0x400) {
                c->dir = (s32)((double)a->yaw * 65536.0 / 360.0);
            }
            return;
        }
        break;
    }
    case 1:
    case 5: {
        FieldActor *c;
        if (a->target == 1) {
            c = PartyGetMemberById(a->id);
        } else if (a->target == 5) {
            c = PartyMemberGet(a->id);
        } else {
            return;
        }
        switch (a->mode) {
        case 0:
            if (c->moves != 0) {
                break;
            }
            if (o->flags & 0x400) {
                c->direction = (s32)((double)a->yaw * 65536.0 / 360.0);
            }
            return;
        case 1:
            if (o->timer > 0) {
                FldObjMoveVelocityDirect(c, a->vel, (o->flags & 0x200) ? 2 : 0, 1.0f);
                return;
            }
            c->model->pos[0] = a->pos[0];
            c->model->pos[1] = a->pos[1];
            c->model->pos[2] = a->pos[2];
            if (o->flags & 0x400) {
                c->direction = (s32)((double)a->yaw * 65536.0 / 360.0);
            }
            return;
        }
        break;
    }
    case 2: {
        FieldActor *lead = PartyMemberGet(0);
        n = 0;
        for (i = 0; i < 4; i++) {
            FieldActor *q = PartyMemberGet(i);
            if (q != 0) {
                if (q->moves == 0) {
                    if (o->flags & 0x400) {
                        q->direction = lead->direction;
                    }
                } else {
                    n++;
                }
            }
        }
        if (n != 0) {
            o->timer = 1;
        }
        return;
    }
    case 3: {
        FieldActor *lead = PartyMemberGet(0);
        FieldActor *c = PartyGetMemberById(9);
        f32 v[3];
        f32 d;
        v[0] = 36.601;
        v[1] = 133.99;
        v[2] = -9.122;
        VecRotateY(v, lead->direction);
        v[0] += lead->model->pos[0] - c->model->pos[0];
        v[1] += lead->model->pos[1] - c->model->pos[1];
        v[2] += lead->model->pos[2] - c->model->pos[2];
        d = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
        if (d < a->speed) {
            c->attr &= ~0x40;
            EvtFlagSetByType(1, 0xCE, 1);
            NO_TAIL_CALL();
            return;
        }
        d = a->speed / d;
        v[0] *= d;
        v[1] *= d;
        v[2] *= d;
        FldObjMoveVelocityDirect(c, v, 0, 1.0f);
        break;
    }
    case 4:
        GuestPerchStep(0x59 - o->timer);
        NO_TAIL_CALL();
        return;
    default:
        return;
    }
    o->timer = 1;
}
