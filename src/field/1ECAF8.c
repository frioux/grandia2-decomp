#include "common.h"

typedef struct MotModel {
    s32 unk0;
    s32 flags;
    f32 pos[3];
    s32 rot[3];
    u8 pad20[0x18];
    s16 motion;
    s16 unk3A;
    u8 pad3C[4];
    f32 frame;
    f32 speed;
} MotModel;

typedef struct MotChr {
    u8 pad0[8];
    u16 flags;
    u16 actFlags;
    MotModel *model;
    u8 pad10[0x14];
    s32 angle;
} MotChr;

typedef struct MotEnemy {
    u8 pad0[8];
    u16 flags;
    u16 actFlags;
    u8 padC[0x14];
    s32 angle;
    MotModel *model;
} MotEnemy;

typedef struct OccEntry {
    s16 timer;
    s16 state;
    u8 pad4[0x12];
    u16 flags;
    u8 pad18[8];
} OccEntry;

typedef struct OccMotCtrl {
    s16 skip;
    s16 target;
    s16 id;
    s16 op;
    f32 value;
    s16 unkC;
} OccMotCtrl;

typedef struct RootStep {
    f32 pos[3];
    s32 rot[3];
} RootStep;

MotModel *FldObjGet(s16);
MotChr *ChrTenantGet(s16);
MotEnemy *PartyGetMemberById(s16);
MotEnemy *PartyMemberGet(s16);
void OccEnd(OccEntry *);
void ChrObjSetFlagsOccOp(MotModel *, s32, s32);
void func_00232148(MotModel *, s16, f32, RootStep *);
void func_002002A0(s16);

static inline s32 WrapAngle(s32 a, s32 b) {
    a = (a + b) & 0xFFFF;
    if (a > 0x8000) {
        a -= 0x10000;
    }
    return a;
}

void OccMotionCtrlForward(OccEntry *o) {
    OccMotCtrl *s = (OccMotCtrl *)((u8 *)(o) + 0x20);
    MotChr *e = 0;
    MotEnemy *f = 0;
    MotModel *m;
    RootStep step;
    s32 *r;

    switch (((OccMotCtrl *)((u8 *)(o) + 0x20))->skip) {
    case 0:
        switch (s->target) {
        case 0:
            m = FldObjGet(s->id);
            if (m != 0) {
                break;
            }
            goto fail;
        case 1:
            e = ChrTenantGet(s->id);
            if (e != 0) {
                MotModel *t = e->model;
                if (t != 0) {
                    m = t;
                    break;
                }
            }
            goto fail;
        case 2:
        case 3:
            if (s->target == 2) {
                f = PartyGetMemberById(s->id);
            } else {
                f = PartyMemberGet(s->id);
            }
            if (f != 0) {
                m = f->model;
                break;
            }
        default:
        fail:
            OccEnd(o);
            return;
        }
        switch (s->op) {
        case 1:
            ChrObjSetFlagsOccOp(m, 0x100, 1);
            break;
        case 2:
            ChrObjSetFlagsOccOp(m, 0x100, 0);
            break;
        case 5:
            func_00232148(m, m->motion, m->frame, &step);
            r = step.rot;
            m->pos[0] += step.pos[0];
            m->pos[1] += step.pos[1];
            m->pos[2] += step.pos[2];
            if (e != 0) {
                e->angle = WrapAngle(e->angle, r[1]);
            } else if (f != 0) {
                f->angle = WrapAngle(f->angle, r[1]);
            } else {
                m->rot[0] += r[0];
                m->rot[1] += r[1];
                m->rot[2] += r[2];
            }
        case 0:
            ChrObjSetFlagsOccOp(m, 0x200, 0);
        case 3:
            if (e != 0) {
                e->flags &= ~0x40;
            }
            if (f != 0) {
                f->flags &= ~0x40;
            }
            m->motion = 0;
            ChrObjSetFlagsOccOp(m, 0x1000, 1);
            ChrObjSetFlagsOccOp(m, 0x800, 1);
            ChrObjSetFlagsOccOp(m, 0x100, 0);
            ChrObjSetFlagsOccOp(m, 0x200, 0);
            break;
        case 4:
            m->speed = s->value;
            break;
        }
        break;
    case 1:
        func_002002A0(s->unkC);
        NO_TAIL_CALL();
        break;
    }
}
