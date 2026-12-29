/* Parked: score 60. Only registers: j ($s0 on the disc) is allocated after the two pointers of the
 * loop over the links; it needs six more counted uses (17 for 11) and no longer life. Tests on j with
 * equal arms at the end of the body, which leave no code, give that: two chains of them get to 10 (then
 * the exit test is in $v1), but nothing one would write, so the plain loop is kept here. */
#include "common.h"

typedef union Point {
    struct {
        f32 x, y, z;
    } p;
    f32 v[3];
} Point;

typedef struct Model {
    s16 kind;
    s16 id;
    u8 pad4[4];
    Point pos;
    u8 pad14[4];
    s32 heading;
    u8 pad1C[0x44];
    f32 height;
} Model;

typedef struct Part {
    Model *model;
    u8 pad4[0xC];
} Part;

typedef struct Set {
    u8 pad0[0x1C];
    Model *model;
    u8 pad20[0xC];
    Part parts[2];
    u8 pad4C[8];
    s32 shadow;
} Set;

typedef struct Place {
    u8 pad0[0x14];
    f32 pos[3];
} Place;

typedef struct Slot {
    s16 place;
    s16 link[4];
} Slot;

typedef struct Desc {
    u16 id;
    u8 pad2[2];
    s16 model;
    u16 unk6;
    u8 pad8[4];
    f32 turn;
    u8 pad10[0x40];
    Slot slots[4];
} Desc;

typedef struct Obj {
    s16 kind;
    s16 id;
    s16 time;
    s16 unk6;
    u16 flags;
    u16 unkA;
    Model *model;
    u8 pad10[4];
    f32 move[4];
    s32 heading;
    u8 pad28[0x1C];
    s8 place;
    s8 unk45;
    s8 unk46;
    u8 pad47;
    s16 unk48;
    u16 unk4A;
    Set *set;
    void *links[4][5];
    Place *places[4];
    f32 reach;
    s32 unkB4;
    s32 unkB8;
} Obj;

void ChrTenantSetFlagsFromDef(Obj *, Desc *);
void ChrTenantSetupModels(s32, Obj *, Desc *);
void ChrTrailFill(s32, f32 *, u16);
Place *ChrTenantAreaGet(s32);
void *ChrTenantTrackGet(s32);
Set *ChrTenantModelSetAlloc(void);
Model *ChrTenantModelCreate(s16);
void ChrObjSetMotionMapLoad(Model *, f32, s32);

/* Sets up an enemy from its description in the map. */
void ChrTenantSetupRecord(Obj *o, Desc *d) {
    Slot *slots = d->slots;
    Model *m;
    s32 i;
    s32 j;

    o->kind = 0x15;
    o->id = d->id;
    o->time = 0;
    o->heading = (double)d->turn * 65536.0 / 360.0;
    o->move[0] = 0.0f;
    o->model = 0;
    o->move[1] = 0.0f;
    o->move[2] = 0.0f;
    o->move[3] = 0.0f;
    o->unkB4 = 0;
    o->unkB8 = 0;
    o->unk4A = d->unk6;
    ChrTenantSetFlagsFromDef(o, d);
    o->set = 0;
    o->unk6 = 0;
    for (i = 0; i < 4; i++) {
        o->places[i] = ChrTenantAreaGet(slots[i].place);
    }
    for (i = 0; i < 4; i++) {
        for (j = 0;; j++) {
            if (j >= 5) {
                break;
            }
            o->links[i][j] = ChrTenantTrackGet(slots[i].link[j]);
        }
    }
    if (o->flags & 0x10) {
        Set *made = ChrTenantModelSetAlloc();

        o->set = made;
        ChrTenantSetupModels(0, o, d);
        m = made->model;
    } else {
        m = ChrTenantModelCreate(d->model);
    }
    if (m != 0) {
        f32 *q;
        Set *set;

        m->heading = o->heading + 0x8000;
        o->model = m;
        do {
            m->kind = 0;
            m->id = d->id + 1000;
            m->heading = o->heading + 0x8000;
            if (o->unkA & 2) {
                ChrObjSetMotionMapLoad(m, 0.0f, 4);
            } else {
                ChrObjSetMotionMapLoad(m, 0.0f, 1);
            }
            set = o->set;
            q = o->places[0]->pos;
            m->pos.v[0] = q[0];
            m->pos.v[1] = q[1];
            m->pos.v[2] = q[2];
        } while (0);
        if (set != 0) {
            for (i = 0; i < 3; i++) {
                Model *part = set->parts[i].model;

                if (part != 0) {
                    part->pos.v[0] = m->pos.v[0];
                    part->pos.v[1] = m->pos.v[1];
                    part->pos.v[2] = m->pos.v[2];
                }
            }
            if (set->shadow != 0) {
                ChrTrailFill(set->shadow, m->pos.v, o->time);
            }
        }
    }
    o->place = 0;
    o->unk45 = 0;
    o->unk46 = 0;
    o->unk48 = 0;
    if (o->flags & 0x10) {
        f32 reach = m->height * 0.5f;

        o->reach = reach;
        if (100.0f < reach) {
            o->reach = 100.0f;
        }
        if (reach < 40.0f) {
            o->reach = 40.0f;
        }
    } else {
        o->reach = 40.0f;
    }
    o->move[1] = 0.0f;
    o->move[2] = 0.0f;
    o->move[3] = 0.0f;
}
