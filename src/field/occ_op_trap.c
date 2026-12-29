/* Occasion handlers: traps, camera, shaking, sound, object parameters, character flags, ladders and walking. */
#include "common.h"
#include "field_occ.h"
#include "slots.h"
#include "field_gph.h"
#include "field_chr.h"
#include "field_party.h"
#include "field_tenant.h"
#include "field_member.h"
#include "field_evtarea.h"

/* the save flag of bank 1 that says the guest is on the perch */
#define FLAG_GUEST_PERCHED 0xCE

void OccEnd(OccEntry *);
extern s32 ScriptFlagTestBit(s32, s32, s32);
void MemberRecalcStats(SaveMember *, s32, s32, s32, s32);
void MemberEquip(SaveMember *, s32, s32, s32);
void FldMoveCmdGlobalAdd22(s32, s32);
s32 SndAlloc(s32);
void SndPlay(s32, s32);
void FldObjMoveVelocityDirect(void *, f32 *, s32, f32);
extern s32 gCamAnglePitch;
extern s32 gCamAngleYaw;
FieldActorModel *FldObjGet(s32);
FieldModelPart *ChrModelFindPart(FieldActorModel *, s32);
s32 EvtAreaGetResult(s32);
s32 CamScrStart(s32);
extern f32 occObjParamSlots[];
void ChrModelSetPartsHidden(FieldActorModel *, s32);
TenantChr *ChrTenantGet(s32);
FieldActor *PartyGetMemberById(s32);
void ChrTenantAiSetMode(TenantChr *, s32);
void FieldBattleStart(TenantChr *);
void ChrTenantSlotsReload(TenantChr *);
extern void ChrLadderStart(f32 *, f32);
EvtArea *EvtAreaGet(s32);
s32 EvtFlagGetByType(s32, s32);
s32 EvtFlagSetByType(s16, s16, s32);
void ChrObjSetFlagsOccOp(void *, s32, s32);
void ChrObjSetMotionNumberOccOp(void *, s32);
void FldObjMoveTo(void *, f32 *, s32, f32);
void FldObjMoveToDirect(void *, f32 *, s32, f32);
void FldObjMoveVelocity(void *, f32 *, s32, f32);
void VecRotateY(f32 *, s32);
void GuestPerchStep(s32);

/* no traps while the script flag says so */
void OccTrapForwardStart(OccEntry *o) {
    if (ScriptFlagTestBit(0x19, 0, 1) != 0) {
        OccEnd(o);
        return;
    }
    o->timer = 1;
}

/* hurts and poisons the party members inside, and throws the leader */
void OccTrapForward(OccEntry *o) {
    OccTrap *s = &o->params.trap;
    s32 hit[4];
    s32 i;
    FieldActor *c;

    for (i = 0; i < 4; i++) {
        hit[i] = 0;
        if ((s->mask >> i) & 1) {
            c = PartyMemberGet(i);
            if (c != 0 && !(c->attr & 0x1000)) {
                SaveMember st;
                SaveMember *p;
                f32 rate;
                hit[i] = 1;
                {
                    s32 no = c->chrNo - 1;

                    p = &gMembers[no];
                }
                (*(void *(**)(void *, void *, s32))memcpySlot)(&st, p, sizeof(SaveMember));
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
                    p->hp -= (s32)(st.maxHp * rate);
                    if (p->hp <= 0) {
                        p->hp = 1;
                    }
                }
                if (o->flags & OCC_OPTION_1) {
                    if (!(st.resistStatus & 1)) {
                        p->status |= 1;
                        hit[i] = 2;
                    }
                }
                if (o->flags & OCC_OPTION_2) {
                    if (!(st.resistStatus & 0x20)) {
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
            if (o->flags & OCC_OPTION_3) {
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

/* hides the object, or its parts, while the camera looks from the given angles */
void OccCamAngleHideForward(OccEntry *o) {
    OccCamHide *s = &o->params.camHide;
    f32 ang;
    f32 lo;
    f32 hi;
    s32 show;
    s32 i;

    show = 1;
    if (s->area >= 0) {
        if (EvtAreaGetResult(s->area) & 1) {
            show = 0;
        }
    }
    /* A range whose start is above its end goes round through 180 degrees.
       matching quirk: the two upper-bound tests are one in the game's code;
       written twice the compiler merges more than that, so it is one, reached
       by goto */
    if ((o->flags & OCC_OPTION_2) && show == 1) {
        ang = gCamAnglePitch * 360.0 / 65536.0;
        lo = s->pitch[0];
        hi = s->pitch[1];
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
    if ((o->flags & OCC_OPTION_3) && show == 1) {
        ang = gCamAngleYaw * 360.0 / 65536.0;
        lo = s->yaw[0];
        hi = s->yaw[1];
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
    if (s->shown != show) {
        s->shown = show;
        if (o->flags & OCC_OPTION_1) {
            FieldActorModel *m = FldObjGet(s->id);
            if (m != 0) {
                for (i = s->part; i <= s->last; i++) {
                    FieldModelPart *p = ChrModelFindPart(m, i);
                    if (p != 0) {
                        if (show == 0) {
                            p->flags |= MODEL_HIDDEN;
                        } else {
                            p->flags &= ~MODEL_HIDDEN;
                        }
                    }
                }
            }
        } else {
            for (i = 0; i <= s->last; i++) {
                FieldActorModel *m = FldObjGet(s->id + i);
                if (m != 0) {
                    if (show == 0) {
                        m->flags |= MODEL_HIDDEN;
                    } else {
                        m->flags &= ~MODEL_HIDDEN;
                    }
                }
            }
        }
    }
}

/* starts a camera script */
void OccCamScriptForward(OccEntry *o) {
    OccCamScript *s = &o->params.camScript;
    if (s->mode == 0) {
        CamScrStart(s->script);
    }
}

/* notes the angles an object or part shakes about, and how the swing dies down */
void OccShakeForwardStart(OccEntry *o) {
    OccShake *s = &o->params.shake;
    FieldActorModel *e;
    s32 i;
    s32 m;
    s32 t;

    e = FldObjGet(o->params.shake.id);
    if (e == NULL) {
        OccEnd(o);
        return;
    }
    if (s->part != 0) {
        FieldModelPart *n = ChrModelFindPart(e, s->part);
        s->base[0] = n->ang[0];
        s->base[1] = n->ang[1];
        s->base[2] = n->ang[2];
        s->rot[0] = n->ang[0];
        s->rot[1] = n->ang[1];
        s->rot[2] = n->ang[2];
    } else {
        s->base[0] = e->ang[0];
        s->base[1] = e->ang[1];
        s->base[2] = e->ang[2];
        s->rot[0] = e->ang[0];
        s->rot[1] = e->ang[1];
        s->rot[2] = e->ang[2];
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

/* a frame of the shaking */
void OccShakeForward(OccEntry *o) {
    OccShake *s = &o->params.shake;
    FieldActorModel *e;
    FieldModelPart *n;
    s32 i;
    s32 t;
    s32 d;
    s32 r;

    e = FldObjGet(o->params.shake.id);
    if (s->part != 0) {
        n = ChrModelFindPart(e, s->part);
    } else {
        n = NULL;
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
        if (n != NULL) {
            n->ang[i] = t;
        } else {
            e->ang[i] = t;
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

/* plays a sound effect */
void OccSoundForward(OccEntry *o) {
    s16 *se = &o->params.playSe.se;

    SndPlay(SndAlloc(*se), *se);
}

/* for a timed change of radius, keeps the old one */
void OccObjParamForwardStart(OccEntry *o) {
    OccObjParam *s = &o->params.objParam;
    FieldActorModel *e;

    switch (s->type) {
    case 0:
        switch (s->op) {
        case 1:
            e = FldObjGet(o->params.objParam.id);
            if (e == NULL) {
                OccEnd(o);
                return;
            }
            s->saved = e->radius;
            e->radius = s->value;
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

/* sets objects' draw radius, or hides their parts, or sets a drawing attribute */
void OccObjParamForward(OccEntry *o) {
    OccObjParam *s = &o->params.objParam;
    FieldActorModel *m;
    s32 i;
    s32 j;

    switch (s->type) {
    case 0:
        switch (s->op) {
        case 0:
            for (i = 0; i <= s->last; i++) {
                FieldActorModel *e = FldObjGet(s->id + i);
                if (e != NULL) {
                    e->radius = s->value;
                }
            }
            break;
        case 1: {
            FieldActorModel *e = FldObjGet(o->params.objParam.id);
            if (o->timer == 0) {
                e->radius = s->saved;
            }
            break;
        }
        case 2: {
            FieldActorModel *e = FldObjGet(o->params.objParam.id);
            occObjParamSlots[s->slot] = e->radius;
            e->radius = s->value;
            break;
        }
        case 3: {
            FieldActorModel *e = FldObjGet(o->params.objParam.id);
            e->radius = occObjParamSlots[s->slot];
            break;
        }
        }
        break;
    case 1:
        if (s->part == 0) {
            for (j = 0; j <= s->last; j++) {
                m = FldObjGet(s->id + j);
                if (m != NULL) {
                    ChrModelSetPartsHidden(m, s->on);
                }
            }
        } else {
            m = FldObjGet(o->params.objParam.id);
            if (m != NULL) {
                for (j = 0; j <= s->last; j++) {
                    FieldModelPart *n = ChrModelFindPart(m, s->part + j);
                    if (n != NULL) {
                        if (s->on == 0) {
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
            FieldActorModel *e = FldObjGet(s->id + j);
            if (e != NULL) {
                if (s->on == 0) {
                    e->attr &= ~2;
                } else {
                    e->attr |= 2;
                }
            }
        }
        break;
    }
}

/* one change to a tenant or party member (OCC_CHR_OP_*) */
void OccChrFlagForward(OccEntry *o) {
    OccChrFlag *s = &o->params.chrFlag;

    switch (o->params.chrFlag.target) {
    case 0: {
        TenantChr *e = ChrTenantGet(s->id);
        if (e == 0) {
            break;
        }
        switch (s->op) {
        case OCC_CHR_OP_BATTLE:
            FieldBattleStart(e);
            NO_TAIL_CALL();
            break;
        case OCC_CHR_OP_AI_MODE:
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
        case OCC_CHR_OP_RELOAD:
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
        case OCC_CHR_OP_BATTLE:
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

/* puts the party on a ladder, unless someone is on one */
void OccPlayerLadderForward(OccEntry *o) {
    OccLadder *ladder = &o->params.ladder;
    s32 climbing = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        FieldActor *c = PartyMemberGet(i);

        if (c != 0 && c->mode == 2) {
            climbing++;
        }
    }
    if (climbing == 0) {
        ChrLadderStart(ladder->end0, ladder->angle);
    }
}

/* sends characters somewhere (OCC_MOVE_*), at once, by speed or in a given time */
void OccChrMoveForwardStart(OccEntry *o) {
    OccChrMove *a = &o->params.chrMove;
    s32 fl;
    s32 i;
    f32 f;
    s32 unused[4]; /* matching quirk: the original frame has room for it */

    fl = 0;
    if (o->flags & OCC_OPTION_1) {
        fl = 1;
    }
    if (o->flags & OCC_OPTION_2) {
        fl |= 2;
    }
    if (a->speed > 0.0f) {
        o->timer = 1;
    } else {
        o->timer = 0;
    }
    switch (a->target) {
    case OCC_MOVE_TENANT: {
        TenantChr *c = ChrTenantGet(a->id);
        FieldActorModel *m;
        if (c == 0 || (m = c->model) == 0) {
            break;
        }
        if (a->mode == OCC_MOVE_IN_TIME) {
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
            if (a->mode != OCC_MOVE_BY_SPEED) {
                return;
            }
            FldObjMoveTo(c, a->pos, fl, a->speed);
            NO_TAIL_CALL();
            return;
        }
        m->pos[0] = a->pos[0];
        m->pos[1] = a->pos[1];
        m->pos[2] = a->pos[2];
        if (o->flags & OCC_OPTION_3) {
            c->dir = (s32)((double)a->yaw * 65536.0 / 360.0);
        }
        return;
    }
    case OCC_MOVE_MEMBER:
    case OCC_MOVE_PLACE: {
        FieldActor *c;
        FieldActorModel *m;
        if (a->target == OCC_MOVE_MEMBER) {
            c = PartyGetMemberById(a->id);
        } else {
            c = PartyMemberGet(a->id);
        }
        if (c == 0 || (m = c->model) == 0) {
            break;
        }
        if (a->mode == OCC_MOVE_IN_TIME) {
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
            if (a->mode != OCC_MOVE_BY_SPEED) {
                return;
            }
            FldObjMoveToDirect(c, a->pos, fl, a->speed);
            NO_TAIL_CALL();
            return;
        }
        m->pos[0] = a->pos[0];
        m->pos[1] = a->pos[1];
        m->pos[2] = a->pos[2];
        if (o->flags & OCC_OPTION_3) {
            c->direction = (s32)((double)a->yaw * 65536.0 / 360.0);
        }
        if (o->flags & OCC_OPTION_4) {
            c->onTarget = (s32)EvtAreaGet(a->area);
        }
        return;
    }
    case OCC_MOVE_FOLLOWERS: {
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
                    if (o->flags & OCC_OPTION_3) {
                        q->direction = lead->direction;
                    }
                }
            }
        }
        return;
    }
    case OCC_MOVE_GUEST_TO_PERCH: {
        FieldActor *c = PartyGetMemberById(9);
        if (EvtFlagGetByType(1, FLAG_GUEST_PERCHED) == 0) {
            if (a->speed > 0.0f) {
                c->attr |= 0x40;
                ChrObjSetFlagsOccOp(c->model, 0x1C00, 1);
                ChrObjSetFlagsOccOp(c->model, 0x300, 0);
                if (o->flags & OCC_OPTION_1) {
                    ChrObjSetMotionNumberOccOp(c->model, 4);
                    NO_TAIL_CALL();
                } else {
                    ChrObjSetMotionNumberOccOp(c->model, 2);
                    NO_TAIL_CALL();
                }
            } else {
                c->attr &= ~0x40;
                EvtFlagSetByType(1, FLAG_GUEST_PERCHED, 1);
                NO_TAIL_CALL();
            }
            return;
        }
        break;
    }
    case OCC_MOVE_GUEST_ON_PERCH:
        if (EvtFlagGetByType(1, FLAG_GUEST_PERCHED) != 0) {
            EvtFlagSetByType(1, FLAG_GUEST_PERCHED, 0);
            o->timer = 0x5A;
            return;
        }
        break;
    case OCC_MOVE_TENANT_TO_LEADER: {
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

/* waits for them to arrive and turns them */
void OccChrMoveForward(OccEntry *o) {
    OccChrMove *a = &o->params.chrMove;
    s32 i;
    s32 n;

    switch (o->params.chrMove.target) {
    case OCC_MOVE_TENANT: {
        TenantChr *c = ChrTenantGet(a->id);
        switch (a->mode) {
        case OCC_MOVE_BY_SPEED:
            if (c->moves != 0) {
                break;
            }
            if (o->flags & OCC_OPTION_3) {
                c->dir = (s32)((double)a->yaw * 65536.0 / 360.0);
            }
            return;
        case OCC_MOVE_IN_TIME:
            if (o->timer > 0) {
                FldObjMoveVelocity(c, a->vel, (o->flags & OCC_OPTION_2) ? 2 : 0, 1.0f);
                return;
            }
            c->model->pos[0] = a->pos[0];
            c->model->pos[1] = a->pos[1];
            c->model->pos[2] = a->pos[2];
            if (o->flags & OCC_OPTION_3) {
                c->dir = (s32)((double)a->yaw * 65536.0 / 360.0);
            }
            return;
        }
        break;
    }
    case OCC_MOVE_MEMBER:
    case OCC_MOVE_PLACE: {
        FieldActor *c;
        if (a->target == OCC_MOVE_MEMBER) {
            c = PartyGetMemberById(a->id);
        } else if (a->target == OCC_MOVE_PLACE) {
            c = PartyMemberGet(a->id);
        } else {
            return;
        }
        switch (a->mode) {
        case OCC_MOVE_BY_SPEED:
            if (c->moves != 0) {
                break;
            }
            if (o->flags & OCC_OPTION_3) {
                c->direction = (s32)((double)a->yaw * 65536.0 / 360.0);
            }
            return;
        case OCC_MOVE_IN_TIME:
            if (o->timer > 0) {
                FldObjMoveVelocityDirect(c, a->vel, (o->flags & OCC_OPTION_2) ? 2 : 0, 1.0f);
                return;
            }
            c->model->pos[0] = a->pos[0];
            c->model->pos[1] = a->pos[1];
            c->model->pos[2] = a->pos[2];
            if (o->flags & OCC_OPTION_3) {
                c->direction = (s32)((double)a->yaw * 65536.0 / 360.0);
            }
            return;
        }
        break;
    }
    case OCC_MOVE_FOLLOWERS: {
        FieldActor *lead = PartyMemberGet(0);
        n = 0;
        for (i = 0; i < 4; i++) {
            FieldActor *q = PartyMemberGet(i);
            if (q != 0) {
                if (q->moves == 0) {
                    if (o->flags & OCC_OPTION_3) {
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
    case OCC_MOVE_GUEST_TO_PERCH: {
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
            EvtFlagSetByType(1, FLAG_GUEST_PERCHED, 1);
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
    case OCC_MOVE_GUEST_ON_PERCH:
        GuestPerchStep(0x59 - o->timer);
        NO_TAIL_CALL();
        return;
    default:
        return;
    }
    o->timer = 1;
}
