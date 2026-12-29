#include "common.h"
#include "field_pad.h"

typedef struct Model {
    u8 pad0[8];
    f32 pos[3];
    u8 pad14[0x23];
    u8 pressed;
} Model;

typedef struct Member {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x1A];
    Model *model;
} Member;

typedef struct Foe {
    u8 pad0[8];
    u16 flags;
    u8 padA[2];
    Model *model;
    u8 pad10[0xA0];
    f32 radius;
} Foe;

typedef struct Prop {
    u8 pad0[8];
    f32 pos[3];
    u8 pad14[0x40];
    f32 offset[3];
} Prop;

typedef struct Area {
    u8 pad0[4];
    s8 state;
    s8 target;
    u8 pad6;
    u8 flags;
    s8 mode;
    u8 check;
    u8 padA;
    u8 result;
    u8 padC[4];
    s16 start;
    s16 count;
    u8 pad14[0x5C];
} Area;

typedef struct Areas {
    s32 count;
    Area *areas;
} Areas;

extern Areas *evtAreas;
extern s32 evtAreaUse;
extern s32 gEvtAreaPartyInsideMask;
extern s32 gEvtAreaTenantInsideMask;
extern s32 gEvtAreaStepSoundPriority;
extern s32 gEvtAreaStepSound;
extern s32 gFieldInputLock;

void PartyMoveFlagWrite(s32);
Member *PartyMemberGet(s32);
Foe *ChrTenantGet(s32);
Prop *FldObjGet(s32);
Member *PartyGetMemberById(s32);
f32 *PartyLeaderGetPosition(void);
s32 EvtAreaHitTest(f32 *, Area *, f32);

/* Finds who stands in each of the map's event areas and what that sets off. */
void EvtAreaUpdate(void) {
    f32 at[3];
    s32 n;
    s32 i;
    s32 j;
    s32 pushed;
    s32 hit;
    s32 diff;
    s32 old;
    s32 on;
    s32 off;
    Area *a;
    Member *m;
    Foe *e;
    Prop *q;

    if (evtAreaUse == 0) {
        return;
    }
    pushed = 0;
    n = evtAreas->count;
    gEvtAreaStepSoundPriority = 0;
    gEvtAreaPartyInsideMask = 0;
    gEvtAreaTenantInsideMask = 0;
    PartyMoveFlagWrite(3);
    if (!(gFieldInputLock & 1)) {
        pushed = gFieldPad->pressed & 4;
    }
    for (i = 0; i < n; i++) {
        a = &evtAreas->areas[i];
        if (!(a->flags & 1)) {
            a->result = 0;
            continue;
        }
        if ((a->result & 1) && (a->flags & 2)) {
            a->result = 0;
            a->flags &= 0xFE;
            continue;
        }
        a->result = 0;
        switch (a->target) {
        case 0:
        case 3:
            if (a->mode == 0 && pushed == 0) {
                a->result = 0;
                continue;
            }
            hit = 0;
            if (a->check & 1) {
                for (j = 0; j < 4; j++) {
                    m = PartyMemberGet(j);
                    if (m == 0) {
                        break;
                    }
                    if ((m->flags & 1) && EvtAreaHitTest(m->model->pos, a, 40.0f)) {
                        hit |= 1 << j;
                    }
                }
            }
            if (a->check & 2) {
                for (j = 0; (e = ChrTenantGet(j)) != 0; j++) {
                    if ((e->flags & 0x10) && EvtAreaHitTest(e->model->pos, a, e->radius)) {
                        hit |= 1;
                        break;
                    }
                }
            }
            if (a->check & 4) {
                for (j = 0; (e = ChrTenantGet(j)) != 0; j++) {
                    if (!(e->flags & 0x10) && EvtAreaHitTest(e->model->pos, a, e->radius)) {
                        hit |= 1;
                        break;
                    }
                }
            }
            if (a->check & 8) {
                for (j = a->start; j < a->start + a->count; j++) {
                    q = FldObjGet(j);
                    if (q == 0) {
                        break;
                    }
                    at[0] = q->pos[0] + q->offset[0];
                    at[1] = q->pos[1] + q->offset[1];
                    at[2] = q->pos[2] + q->offset[2];
                    if (EvtAreaHitTest(at, a, 0.0f)) {
                        hit |= 1;
                        break;
                    }
                }
            }
            old = a->state;
            a->state = hit;
            diff = hit ^ old;
            off = old & diff;
            on = hit & diff;
            switch (a->mode) {
            case 0:
                if (hit & 1) {
                    a->result |= 1;
                }
                a->result |= (hit & 0xF) << 4;
                break;
            case 1:
                if (on & 1) {
                    a->result |= 3;
                } else {
                    a->result |= 2;
                }
                a->result |= (on & 0xF) << 4;
                break;
            case 2:
                if (off & 1) {
                    a->result |= 5;
                } else {
                    a->result |= 4;
                }
                a->result |= (off & 0xF) << 4;
                break;
            case 3:
                if (hit) {
                    a->result |= 7;
                } else {
                    a->result |= 6;
                }
                a->result |= (hit & 0xF) << 4;
                break;
            case 4:
                if (hit & 1) {
                    a->result |= 9;
                } else {
                    a->result |= 8;
                }
                a->result |= (hit & 0xF) << 4;
                break;
            }
            if (a->target == 3 && (a->result & 0x11) == 0x11 && a->start >= gEvtAreaStepSoundPriority) {
                gEvtAreaStepSoundPriority = a->start;
                gEvtAreaStepSound = a->count;
            }
            break;
        case 1:
            if (EvtAreaHitTest(PartyLeaderGetPosition(), a, 40.0f)) {
                PartyMoveFlagWrite(2);
            }
            break;
        case 4:
            for (j = 1; j < 10; j++) {
                m = PartyGetMemberById(j);
                if (m != 0 && EvtAreaHitTest(m->model->pos, a, 40.0f)) {
                    gEvtAreaPartyInsideMask |= 1 << j;
                    if (m->model->pressed < 4) {
                        m->model->pressed++;
                    }
                }
            }
            for (j = 0; (e = ChrTenantGet(j)) != 0; j++) {
                if (EvtAreaHitTest(e->model->pos, a, e->radius)) {
                    gEvtAreaTenantInsideMask |= 1 << j;
                    if (e->model->pressed < 4) {
                        e->model->pressed++;
                    }
                }
            }
            break;
        }
    }
    for (j = 1; j < 10; j++) {
        m = PartyGetMemberById(j);
        if (m != 0 && !((gEvtAreaPartyInsideMask >> j) & 1) && m->model->pressed != 0) {
            m->model->pressed--;
        }
    }
    for (j = 0; (e = ChrTenantGet(j)) != 0; j++) {
        if (!((gEvtAreaTenantInsideMask >> j) & 1) && e->model->pressed != 0) {
            e->model->pressed--;
        }
    }
}
