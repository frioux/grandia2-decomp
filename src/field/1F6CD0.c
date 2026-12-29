#include "common.h"
#include "field_movecmd.h"
#include "slots.h"

typedef struct Model {
    u8 pad0[8];
    f32 pos[3];
} Model;

typedef struct Chr {
    u8 pad0[5];
    u8 bits;
    u8 pad6[2];
    s16 flags;
    u8 padA[0x1A];
    Model *model;
} Chr;

extern f32 gFldMoveCmdGatherX;
extern f32 gFldMoveCmdGatherY;
extern f32 gFldMoveCmdGatherZ;

Chr *PartyMemberGet(s32);
Chr *PartyGetMemberById(s32);
void EvtSystemFlagSet(s32, s32, s32);
void GuestFlyOffStep(f32 *, Model *, s32);
s32 FieldCamGetZoomMode(void);
u8 *PartyGetState(void);
void func_00212DC8(s32, s32);
void FadeGet(f32 *, f32 *);
void FldInputLockSet(s32, s32);

/* One frame of a script's effect on the party. */
void FldMoveCmdUpdateGlobal2(FldMoveCmd *o) {
    f32 v[2];
    s32 i, n;
    Chr *c, *h;
    u8 *p;

    switch (o->type) {
    case 1:
        if (o->u.i.a < 0) {
            o->state = 3;
            EvtSystemFlagSet(0x19, 1, 1);
        } else {
            c = PartyMemberGet(0);
            h = PartyGetMemberById(9);
            GuestFlyOffStep(c->model->pos, h->model, o->u.i.a);
        }
        o->u.i.a--;
        break;
    case 2:
        if (o->u.i.a == -1) {
            c = PartyMemberGet(o->u.i.b);
            if (c != 0) {
                c->flags |= 0x1000;
            }
            o->state = 3;
        } else {
            c = PartyMemberGet(o->u.i.b);
            if (o->u.i.a == 0) {
                o->state = 3;
                if (c != 0) {
                    c->flags &= 0xEFFF;
                }
            } else if (c != 0) {
                c->flags |= 0x1000;
            }
            o->u.i.a--;
        }
        break;
    case 3:
        n = FieldCamGetZoomMode();
        if (n >= 2) {
            goto late;
        }
        if (n < 0) {
            goto late;
        }
        if (o->frame == 0) {
            p = PartyGetState();
            p[1] |= 1;
            for (i = 1; i < 4; i++) {
                c = PartyMemberGet(i);
                if (c != 0) {
                    c->flags |= 0x800;
                }
            }
        } else {
            c = PartyMemberGet(0);
            if (!(o->flags & 0x10)) {
                if (c->bits & 2) {
                    f32 x = c->model->pos[0];
                    f32 y = c->model->pos[1];
                    f32 z = c->model->pos[2];

                    c->flags &= ~1;
                    gFldMoveCmdGatherX = x;
                    gFldMoveCmdGatherY = y;
                    gFldMoveCmdGatherZ = z;
                    func_00212DC8(0, 1);
                    c = PartyGetMemberById(9);
                    c->flags &= ~1;
                    o->flags |= 0x10;
                }
            } else {
                for (i = 1; i < 4; i++) {
                    c = PartyMemberGet(i);
                    if (c != 0) {
                        f32 dx = c->model->pos[0] - gFldMoveCmdGatherX;
                        f32 dy = c->model->pos[1] - gFldMoveCmdGatherY;
                        f32 dz = c->model->pos[2] - gFldMoveCmdGatherZ;

                        if (sqrtf(dx * dx + dy * dy + dz * dz) < 0.9f
                            || (c->bits & 2)) {
                            c->flags &= ~1;
                        }
                    }
                }
            }
        }
        goto count;
    late:
        if (o->frame == 0) {
            p = PartyGetState();
            p[1] |= 1;
        }
    count:
        o->frame++;
        break;
    case 4:
        FadeGet(&v[0], &v[1]);
        if (o->state == 2) {
            FldInputLockSet(0, 0);
            o->state = 3;
        } else if (0.5f < v[1]) {
            FldInputLockSet(0, 1);
        } else {
            FldInputLockSet(0, 0);
            o->state = 3;
        }
        break;
    }
}
