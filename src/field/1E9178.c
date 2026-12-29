#include "common.h"

typedef struct OccEntry {
    s16 timer;
    s16 state;
    u8 pad4[0x12];
    u16 flags;
    u8 pad18[8];
} OccEntry;

typedef struct RotVec {
    f32 x, y, z;
} RotVec;

typedef struct Vec3i {
    s32 v[3];
} __attribute__((packed, aligned(4))) Vec3i;

typedef struct OccRot {
    s16 target;
    s16 ease;
    s16 id;
    s16 part;
    s16 last;
    s16 time;
    RotVec to;
    s16 frames;
    u8 pad1A[2];
    f32 accel;
    s16 sound;
    u8 pad22[2];
    f32 from[3];
    RotVec delta;
    s16 count;
} OccRot;

typedef struct RotModel {
    u8 pad0[0x14];
    s32 rot[3];
} RotModel;

typedef struct RotArea {
    u8 pad0[0x38];
    s32 rot[3];
} RotArea;

typedef struct RotChr {
    u8 pad0[0xC];
    RotModel *model;
    u8 pad10[0x14];
    s32 angle;
} RotChr;

typedef struct RotEnemy {
    u8 pad0[0x20];
    s32 angle;
    RotModel *model;
} RotEnemy;

typedef struct RotFlare {
    u8 pad0[0x10];
    f32 angle;
} RotFlare;

void *FldObjGet(s32);
void *ChrModelFindPart(void *, s32);
void ChrObjGetRotationOccOp(void *, f32 *);
void ObjGetRotationOccOp(void *, f32 *);
RotArea *EvtAreaGet(s32);
RotChr *ChrTenantGet(s16);
RotEnemy *PartyGetMemberById(s16);
RotEnemy *PartyMemberGet(s16);
RotFlare *FldBgFindById(s16);
void FldLensFlareSetOn(s32);
void FldLensFlareGet(s16 *, s16 *, f32 *, f32 *);
void OccWrapDegrees3(f32 *);
void OccEnd(OccEntry *);

void OccRotateForwardStart(OccEntry *o) {
    OccRot *s = (OccRot *)((u8 *)(o) + 0x20);
    f32 *from;

    o->timer = s->time;
    switch (s->ease) {
    case 0:
        {
            s32 a = *(s32 *)&s->to.x;
            s32 b = *(s32 *)&s->to.y;
            s32 c = *(s32 *)&s->to.z;
            *(s32 *)&s->delta.x = a;
            *(s32 *)&s->delta.y = b;
            *(s32 *)&s->delta.z = c;
        }
        s->count = s->frames;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        switch (((OccRot *)((u8 *)(o) + 0x20))->target) {
        case 0: {
            void *m = FldObjGet(s->id);
            if (m == 0) {
                goto fail;
            }
            if (o->flags & 0x100) {
                void *p = ChrModelFindPart(m, s->part);
                if (p == 0) {
                    goto fail;
                }
                from = s->from;
                ChrObjGetRotationOccOp(p, from);
            } else {
                from = s->from;
                ObjGetRotationOccOp(m, from);
            }
            break;
        }
        case 1: {
            RotArea *a = EvtAreaGet(s->id);
            if (a == 0) {
                goto fail;
            }
            from = s->from;
            s->from[0] = a->rot[0];
            s->from[1] = a->rot[1];
            s->from[2] = a->rot[2];
            break;
        }
        case 2: {
            RotChr *c = ChrTenantGet(s->id);
            if (c == 0) {
                goto fail;
            }
            from = s->from;
            s->from[0] = (double)c->model->rot[0] * 360.0 * (1.0 / 65536.0);
            s->from[1] = (double)c->angle * 360.0 * (1.0 / 65536.0);
            s->from[2] = (double)c->model->rot[2] * 360.0 * (1.0 / 65536.0);
            break;
        }
        case 3:
        case 4: {
            RotEnemy *e;
            if (s->target == 3) {
                e = PartyGetMemberById(s->id);
            } else {
                e = PartyMemberGet(s->id);
            }
            if (e == 0) {
                goto fail;
            }
            from = s->from;
            s->from[0] = (double)e->model->rot[0] * 360.0 * (1.0 / 65536.0);
            s->from[1] = (double)e->angle * 360.0 * (1.0 / 65536.0);
            s->from[2] = (double)e->model->rot[2] * 360.0 * (1.0 / 65536.0);
            break;
        }
        case 5: {
            RotFlare *f = FldBgFindById(s->id);
            if (f == 0) {
        fail:
                OccEnd(o);
                return;
            }
            from = s->from;
            s->from[0] = 0;
            s->from[1] = 0;
            s->from[2] = f->angle;
            break;
        }
        case 6: {
            f32 v[4];
            f32 w[4];
            s16 cam[2];
            from = s->from;
            FldLensFlareSetOn(0);
            FldLensFlareGet(&cam[0], &cam[1], v, w);
            s->from[0] = 0;
            s->from[2] = v[3];
            s->from[1] = 0;
            break;
        }
        default:
            from = s->from;
            break;
        }
        OccWrapDegrees3(from);
        s->delta.x = s->to.x - s->from[0];
        s->delta.y = s->to.y - s->from[1];
        s->delta.z = s->to.z - s->from[2];
        s->count = 0;
        break;
    }
}
