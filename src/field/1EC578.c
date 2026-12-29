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

MotModel *FldObjGet(s16);
MotChr *ChrTenantGet(s16);
MotChr *PartyGetMemberById(s16);
MotChr *PartyMemberGet(s16);
void OccEnd(OccEntry *);
void ChrObjSetMotionNumberOccOp(MotModel *, s32);
void ChrObjSetFlagsOccOp(MotModel *, s32, s32);
f32 ChrMotGetLastFrame(MotModel *);
void ChrObjSetMotionFrameOccOp(MotModel *, f32);

void OccMotionForwardStart(OccEntry *o) {
    OccMot *s = (OccMot *)((u8 *)(o) + 0x20);
    MotModel *m;
    MotChr *e;

    switch (((OccMot *)((u8 *)(o) + 0x20))->target) {
    case 0:
        m = FldObjGet(s->id);
        if (m == 0) {
            OccEnd(o);
            return;
        }
        break;
    case 1:
        e = ChrTenantGet(s->id);
        {
            MotModel *t;
            if (e == 0 || (t = e->model) == 0) {
                OccEnd(o);
                return;
            }
            m = t;
        }
        e->flags |= 0x40;
        break;
    case 2:
    case 3:
        if (s->target == 2) {
            e = PartyGetMemberById(s->id);
        } else {
            e = PartyMemberGet(s->id);
        }
        if (e == 0) {
            OccEnd(o);
            return;
        }
        m = e->model2;
        e->flags |= 0x40;
        break;
    default:
        OccEnd(o);
        return;
    }
    if (o->flags & 0x800) {
        {
            s32 n;
            if (s->unk4 > 0) {
                n = (s16)(s->mot | 0x80);
            } else {
                n = s->mot;
            }
            ChrObjSetMotionNumberOccOp(m, n);
        }
        ChrObjSetFlagsOccOp(m, 0x400, 1);
        ChrObjSetFlagsOccOp(m, 0x1000, 1);
        if (o->flags & 0x100) {
            ChrObjSetFlagsOccOp(m, 0x200, 1);
            ChrObjSetFlagsOccOp(m, 0x800, 0);
        } else {
            ChrObjSetFlagsOccOp(m, 0x200, 0);
            ChrObjSetFlagsOccOp(m, 0x800, 1);
        }
        s->length = ChrMotGetLastFrame(m);
        if (o->flags & 0x200) {
            s->frame = s->length;
            ChrObjSetFlagsOccOp(m, 0x200, 1);
            ChrObjSetFlagsOccOp(m, 0x800, 0);
        } else {
            s->frame = 0;
        }
        ChrObjSetMotionFrameOccOp(m, s->frame);
        if (s->loops != 0) {
            o->timer = (s->length + 1.0f) * s->loops - 1.0f;
        } else {
            o->timer = s->length + 1.0f;
        }
        o->timer = o->timer / m->speed;
    } else {
        {
            s32 n;
            if (s->unk4 > 0) {
                n = (s16)(s->mot | 0x80);
            } else {
                n = s->mot;
            }
            ChrObjSetMotionNumberOccOp(m, n);
        }
        ChrObjSetFlagsOccOp(m, 0xC00, 1);
        ChrObjSetFlagsOccOp(m, 0x1000, 0);
        if (o->flags & 0x100) {
            ChrObjSetFlagsOccOp(m, 0x200, 1);
        } else {
            ChrObjSetFlagsOccOp(m, 0x200, 0);
        }
        s->length = ChrMotGetLastFrame(m);
        if (o->flags & 0x200) {
            s->frame = s->length;
            ChrObjSetFlagsOccOp(m, 0x200, 1);
        } else {
            s->frame = 0;
        }
        ChrObjSetMotionFrameOccOp(m, s->frame);
        s->model = m;
        s->loop = 1;
        o->timer = 1;
    }
}
