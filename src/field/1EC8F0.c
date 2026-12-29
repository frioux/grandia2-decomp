#include "common.h"

typedef struct MotModel {
    u8 pad0[0x32];
    u16 flags;
    u8 pad34[4];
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
    MotModel *model2;
} MotChr;

typedef struct OccEntry {
    s16 timer;
    s16 state;
    u8 pad4[0x12];
    u16 flags;
    u8 pad18[8];
} OccEntry;

typedef struct OccMot {
    s16 target;
    s16 id;
    s16 unk4;
    s16 mot;
    s16 loops;
    s16 blend;
    f32 length;
    MotModel *model;
    f32 frame;
    s16 loop;
} OccMot;

MotChr *ChrTenantGet(s16);
MotChr *PartyGetMemberById(s16);
MotChr *PartyMemberGet(s16);
void ChrObjSetMotionFrameOccOp(MotModel *, f32);
void ChrObjSetFlagsOccOp(MotModel *, s32, s32);

void OccMotionForward(OccEntry *o) {
    OccMot *s = (OccMot *)((u8 *)(o) + 0x20);
    MotModel *m;
    MotChr *e;
    s32 n;

    m = s->model;
    if (o->flags & 0x800) {
        return;
    }
    if (s->unk4 > 0) {
        n = (s16)(s->mot | 0x80);
    } else {
        n = s->mot;
    }
    if (m->motion != n) {
        o->timer = 0;
        return;
    }
    if (m->frame != s->frame) {
        o->timer = 0;
        return;
    }
    o->timer = 1;
    if (s->frame < s->length) {
        if (!(m->flags & 0x100)) {
            s->frame += m->speed;
            if (s->frame > s->length) {
                s->frame = s->length;
            }
        }
    } else if (s->loops == 0) {
        s->frame -= s->length;
    } else if (s->loop < s->loops) {
        s->loop++;
        s->frame = 0;
    } else if (!(o->flags & 0x100)) {
        o->timer = 0;
    } else if (!(m->flags & 0x200)) {
        o->timer = 0;
    }
    ChrObjSetMotionFrameOccOp(m, s->frame);
    if (o->timer != 0) {
        return;
    }
    switch (s->target) {
    case 0:
        ChrObjSetFlagsOccOp(m, 0x400, 0);
        break;
    case 1: {
        MotChr *c = ChrTenantGet(s->id);
        c->flags &= ~0x40;
        break;
    }
    case 2:
    case 3:
        if (s->target == 2) {
            e = PartyGetMemberById(s->id);
        } else {
            e = PartyMemberGet(s->id);
        }
        e->flags &= ~0x40;
        break;
    }
    ChrObjSetFlagsOccOp(m, 0x1000, 1);
    ChrObjSetFlagsOccOp(m, 0x800, 1);
    ChrObjSetFlagsOccOp(m, 0x100, 0);
    ChrObjSetFlagsOccOp(m, 0x200, 0);
    NO_TAIL_CALL();
}
