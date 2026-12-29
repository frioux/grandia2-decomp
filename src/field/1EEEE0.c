#include "common.h"

typedef struct OccEntry {
    s16 timer;
    s16 state;
    u8 pad4[0x12];
    u16 flags;
    u8 pad18[8];
} OccEntry;

typedef struct OccChrMove {
    s16 target;
    s16 id;
    f32 pos[3];
    f32 speed;
    s16 yaw;
    s16 mode;
    s16 time;
    s16 area;
    f32 vel[3];
} OccChrMove;

typedef struct OccModel {
    u8 pad0[8];
    f32 pos[3];
} OccModel;

typedef struct OccChr {
    u8 pad0[0xC];
    OccModel *model;
    u8 pad10[0x14];
    s32 angle;
} OccChr;

typedef struct OccFoe {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x16];
    s32 angle;
    OccModel *model;
    void *area;
} OccFoe;

OccChr *ChrTenantGet(s32);
OccFoe *PartyGetMemberById(s32);
OccFoe *PartyMemberGet(s32);
void *EvtAreaGet(s32);
s32 EvtFlagGetByType(s32, s32);
s32 EvtFlagSetByType(s16, s16, s32);
void ChrObjSetFlagsOccOp(void *, s32, s32);
void ChrObjSetMotionNumberOccOp(void *, s32);
void FldObjMoveTo(void *, f32 *, s32, f32);
void FldObjMoveToDirect(void *, f32 *, s32, f32);

void OccChrMoveForwardStart(OccEntry *o) {
    OccChrMove *a = (OccChrMove *)((u8 *)(o) + 0x20);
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
        OccChr *c = ChrTenantGet(a->id);
        OccModel *m;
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
            c->angle = (s32)((double)a->yaw * 65536.0 / 360.0);
        }
        return;
    }
    case 1:
    case 5: {
        OccFoe *c;
        OccModel *m;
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
            c->angle = (s32)((double)a->yaw * 65536.0 / 360.0);
        }
        if (o->flags & 0x800) {
            c->area = EvtAreaGet(a->area);
        }
        return;
    }
    case 2: {
        OccFoe *lead = PartyMemberGet(0);
        for (i = 1; i < 4; i++) {
            OccFoe *q = PartyMemberGet(i);
            if (q != 0) {
                if (a->speed > 0.0f) {
                    FldObjMoveToDirect(q, lead->model->pos, fl, a->speed);
                } else {
                    OccModel *from = lead->model;
                    OccModel *to = q->model;
                    to->pos[0] = from->pos[0];
                    to->pos[1] = from->pos[1];
                    to->pos[2] = from->pos[2];
                    if (o->flags & 0x400) {
                        q->angle = lead->angle;
                    }
                }
            }
        }
        return;
    }
    case 3: {
        OccFoe *c = PartyGetMemberById(9);
        if (EvtFlagGetByType(1, 0xCE) == 0) {
            if (a->speed > 0.0f) {
                c->flags |= 0x40;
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
                c->flags &= ~0x40;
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
        OccFoe *lead = PartyMemberGet(0);
        OccChr *c = ChrTenantGet(a->id);
        if (c != 0) {
            if (lead != 0) {
                c->model->pos[0] = lead->model->pos[0];
                c->angle = lead->angle;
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
