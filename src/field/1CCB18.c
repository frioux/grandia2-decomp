#include "common.h"

typedef struct {
    u8 pad0[8];
    f32 pos[3];
} Model1CCB18;

typedef struct {
    u8 pad0[0x24];
    Model1CCB18 *model;
} Obj1CCB18;

typedef struct {
    f32 x, y, z;
    u8 padC[8];
} Entry1CCB18;

typedef struct {
    s32 head;
    u32 count;
    Entry1CCB18 entries[1];
} Trail1CCB18;

extern struct {
    u8 pad0[0x44];
    Trail1CCB18 *trail;
} gParty;

extern Obj1CCB18 *PartyMemberGet(s32 index);

/* put the party and the leader's trail at one place */
void PartySetPositionAll(f32 *pos) {
    f32 x = pos[0];
    f32 y = pos[1];
    f32 z = pos[2];
    s32 i;
    Trail1CCB18 *trail;

    for (i = 0; i < 4; i++) {
        Obj1CCB18 *o = PartyMemberGet(i);
        Model1CCB18 *m;

        if (o == 0) {
            break;
        }
        m = o->model;
        if (m == 0) {
            break;
        }
        m->pos[0] = x;
        m->pos[1] = y;
        m->pos[2] = z;
    }
    trail = gParty.trail;
    for (i = 0; i <= trail->count; i++) {
        Entry1CCB18 *p = &trail->entries[i];

        p->x = x;
        p->y = y;
        p->z = z;
    }
    trail->head = 0;
}

typedef struct  {
    u8 pad0[0x32];
    u16 flags;
} Model1CCBE0;
typedef struct  {
    u8 pad0[4];
    s8 state;
    u8 pad5[3];
    u16 flags;
    u8 padA[0x1A];
    Model1CCBE0 *model;
    s32 unk28;
} Obj1CCBE0;
extern void ObjSetMotionNumberPartyModel(Model1CCBE0 *model, s32 motion);

void PartyMemberSelectMotion(Obj1CCBE0 *o, f32 speed) {
    Model1CCBE0 *m;
    if (o->flags & 0x40) {
        return;
    }
    if (o->state == 4) {
        if (o->unk28 != 0) {
            o->state = 1;
        }
        return;
    }
    goto start;
walk:
    if (speed < 11.99f) {
        o->state = 2;
        ObjSetMotionNumberPartyModel(m, 2);
        NO_TAIL_CALL();
    } else {
        o->state = 3;
        ObjSetMotionNumberPartyModel(m, 3);
        NO_TAIL_CALL();
    }
    return;
start:
    m = o->model;
    m->flags |= 0xC00;
    if (!(speed < 0.1f)) {
        goto walk;
    }
    o->state = 1;
    ObjSetMotionNumberPartyModel(m, 1);
    NO_TAIL_CALL();
}
