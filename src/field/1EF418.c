#include "common.h"
#include "slots.h"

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
    u8 pad28[0x90];
    s32 moves;
} OccChr;

typedef struct OccFoe {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x16];
    s32 angle;
    OccModel *model;
    void *area;
    s32 moves;
} OccFoe;

OccChr *ChrTenantGet(s32);
OccFoe *PartyGetMemberById(s32);
OccFoe *PartyMemberGet(s32);
s32 EvtFlagSetByType(s16, s16, s32);
void FldObjMoveVelocity(void *, f32 *, s32, f32);
void FldObjMoveVelocityDirect(void *, f32 *, s32, f32);
void VecRotateY(f32 *, s32);
void func_00227DD8(s32);

void OccChrMoveForward(OccEntry *o) {
    OccChrMove *a = (OccChrMove *)((u8 *)(o) + 0x20);
    s32 i;
    s32 n;

    switch (((OccChrMove *)((u8 *)(o) + 0x20))->target) {
    case 0: {
        OccChr *c = ChrTenantGet(a->id);
        switch (a->mode) {
        case 0:
            if (c->moves != 0) {
                break;
            }
            if (o->flags & 0x400) {
                c->angle = (s32)((double)a->yaw * 65536.0 / 360.0);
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
                c->angle = (s32)((double)a->yaw * 65536.0 / 360.0);
            }
            return;
        }
        break;
    }
    case 1:
    case 5: {
        OccFoe *c;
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
                c->angle = (s32)((double)a->yaw * 65536.0 / 360.0);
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
                c->angle = (s32)((double)a->yaw * 65536.0 / 360.0);
            }
            return;
        }
        break;
    }
    case 2: {
        OccFoe *lead = PartyMemberGet(0);
        n = 0;
        for (i = 0; i < 4; i++) {
            OccFoe *q = PartyMemberGet(i);
            if (q != 0) {
                if (q->moves == 0) {
                    if (o->flags & 0x400) {
                        q->angle = lead->angle;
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
        OccFoe *lead = PartyMemberGet(0);
        OccFoe *c = PartyGetMemberById(9);
        f32 v[3];
        f32 d;
        v[0] = 36.601;
        v[1] = 133.99;
        v[2] = -9.122;
        VecRotateY(v, lead->angle);
        v[0] += lead->model->pos[0] - c->model->pos[0];
        v[1] += lead->model->pos[1] - c->model->pos[1];
        v[2] += lead->model->pos[2] - c->model->pos[2];
        d = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
        if (d < a->speed) {
            c->flags &= ~0x40;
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
        func_00227DD8(0x59 - o->timer);
        NO_TAIL_CALL();
        return;
    default:
        return;
    }
    o->timer = 1;
}
