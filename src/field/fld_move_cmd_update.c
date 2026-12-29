/* Move commands: allocating, queueing and running them. */
#pragma oldas
#include "common.h"
#include "field_matrix.h"
#include "field_movecmd.h"
#include "slots.h"

#define PART_SET_COLOR(p, rgb, a) \
    color = (rgb);                \
    (p)->flags |= 0x40;           \
    (p)->alpha = (a);             \
    v = color & 0xFF;             \
    (p)->b = v;                   \
    color >>= 8;                  \
    v = color & 0xFF;             \
    (p)->g = v;                   \
    color >>= 8;                  \
    v = color & 0xFF;             \
    (p)->r = v

typedef union Color {
    u32 w;
    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    } c;
} Color;

typedef struct {
    Color color;
    f32 level;
    s16 frames;
} Fade;

typedef struct {
    u8 unk0[0x3];
    s8 kind;
    s8 state;
    u8 unk5[0x7];
    Fade fade;
} Task;

typedef struct {
    u8 unk0[0x8];
    f32 pos[3];
} Model;

typedef struct {
    u8 unk0[0x5];
    u8 bits;
    u8 unk6[0x2];
    s16 flags;
    u8 unkA[0x1A];
    Model *model;
} Chr;

typedef struct {
    u8 unk0[0x44];
    f32 pos[3];
    u8 unk50[0x10];
    f32 color[3];
} Light;

typedef struct {
    u8 unk0[0x32];
    u16 flags;
    u8 unk34[0x38];
    f32 alpha;
    f32 r;
    f32 g;
    f32 b;
} Part;

extern FldMoveCmdPool *fldMoveCmdPool;
extern u16 fldMoveCmdNextId;
extern FldMoveCmd *fldMoveCmdGlobalList;
void FadeSet(u32, f32);
void FadeGet(f32 *, f32 *);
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
void FldInputLockSet(s32, s32);
Light *func_00212DB8(void);
extern u8 gFieldMenuOpen;

/* Takes a free slot of the pool and gives the command the next id. */
FldMoveCmd *FldMoveCmdAlloc(void) {
    s32 i;

    for (i = 0; i < fldMoveCmdPool->count; i++) {
        FldMoveCmdSlot *slot = &fldMoveCmdPool->slots[i];

        if (slot->used == 0) {
            FldMoveCmd *cmd;

            slot->cmd.next = NULL;
            slot->used = 1;
            cmd = &slot->cmd;
            cmd->id = fldMoveCmdNextId++;
            return &slot->cmd;
        }
    }
    return NULL;
}

/* The command's slot is the word before it. */
void FldMoveCmdFree(FldMoveCmd *cmd) {
    *(s32 *)((u8 *)cmd - 4) = 0;
}

/* Cancels the global commands with an id. */
s32 FldMoveCmdGlobalCancel(s16 id) {
    FldMoveCmd *cmd = fldMoveCmdGlobalList;

    if (cmd == NULL) {
        return 0;
    }
    if (cmd->id == id) {
        cmd->state = 2;
    }
    for (; cmd->next != NULL; cmd = cmd->next) {
        if (cmd->next->id == id) {
            cmd->next->state = 2;
            return 1;
        }
    }
    return 0;
}

/* Cancels every global command of a kind and type. */
s32 FldMoveCmdGlobalCancelKind(s32 kind, s32 type) {
    FldMoveCmd *cmd;

    for (cmd = fldMoveCmdGlobalList; cmd != NULL; cmd = cmd->next) {
        if (cmd->kind == kind && cmd->type == type) {
            cmd->state = 2;
        }
    }
    return 1;
}

/* Takes the command with `id` out of the owner's list and frees it. */
s32 FldObjMoveCmdRemoveById(FldMoveCmdOwner *owner, s16 id) {
    FldMoveCmd **head = owner->type == 0x14 ? &owner->moveCmds : &owner->otherMoveCmds;
    FldMoveCmd *last = *head;
    FldMoveCmd *cmd;

    if (last == NULL) {
        return 0;
    }
    if (last->id == id) {
        *head = last->next;
        last = last->next;
    }
    /* `last` never advances: an id further down the list is never reached */
    while (last->next != NULL) {
        if (last->next->id == id) {
            cmd = last->next;
            last->next = cmd->next;
            FldMoveCmdFree(cmd);
            return 1;
        }
    }
    return 0;
}

/* Adds to the end of the global list. */
void FldMoveCmdGlobalAppend(FldMoveCmd *cmd) {
    FldMoveCmd *last = fldMoveCmdGlobalList;

    if (last == NULL) {
        fldMoveCmdGlobalList = cmd;
        return;
    }
    while (last->next != NULL) {
        last = last->next;
    }
    last->next = cmd;
    cmd->next = NULL;
}

static inline s32 delta(u8 to, u8 from) {
    return to - from;
}

/* One frame of changing the light's colour or strength over some frames. */
void FldMoveCmdUpdateGlobal1(Task *o) {
    Fade *d = &o->fade;
    Color cur;
    f32 level;

    switch (o->kind) {
    case 0:
        o->state = 3;
        break;
    case 1: {
        s32 n = d->frames;

        if (n == 0) {
            FadeGet(&cur, &level);
            FadeSet(o->fade.color.w, level);
            o->state = 3;
        } else {
            FadeGet(&cur, &level);
            cur.w = ((u8)(cur.c.b + delta(o->fade.color.c.b, cur.c.b) / n) << 16)
                    | ((u8)(cur.c.g + delta(o->fade.color.c.g, cur.c.g) / n) << 8)
                    | (u8)(cur.c.r + delta(o->fade.color.c.r, cur.c.r) / n);
            FadeSet(cur.w, level);
            d->frames--;
        }
        break;
    }
    case 2:
        if (d->frames == 0) {
            FadeGet(&cur, &level);
            FadeSet(cur.w, d->level);
            o->state = 3;
        } else {
            FadeGet(&cur, &level);
            level += (d->level - level) / d->frames;
            FadeSet(cur.w, level);
            d->frames--;
        }
        break;
    }
}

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

/* One frame of moving the light towards a place, or of pulsing its colour. */
void FldMoveCmdUpdateGlobal3(FldMoveCmd *cmd) {
    Light *l;
    f32 x, y, z;

    switch (cmd->type) {
    case 1: {
        FldMoveCmdMove *m;
        f32 len2, inv, speed;

        l = func_00212DB8();
        m = &cmd->u.move;
        if (cmd->state == 0) {
            cmd->state++;
        }
        x = cmd->u.move.pos[0] - l->pos[0];
        y = cmd->u.move.pos[1] - l->pos[1];
        z = cmd->u.move.pos[2] - l->pos[2];
        len2 = x * x + y * y + z * z;
        speed = m->speed;
        inv = InvSqrt(len2);
        if (speed < sqrtf(len2)) {
            f32 k = inv * speed;

            l->pos[0] += x * k;
            l->pos[1] += y * k;
            l->pos[2] += z * k;
        } else {
            l->pos[0] = cmd->u.move.pos[0];
            l->pos[1] = cmd->u.move.pos[1];
            l->pos[2] = cmd->u.move.pos[2];
            cmd->state = 3;
        }
        break;
    }
    case 2: {
        FldMoveCmdMove *m = &cmd->u.move;
        f32 a;

        l = func_00212DB8();
        if (cmd->state == 0) {
            cmd->state++;
        }
        a = (f32)(6.283 / m->speed) * cmd->frame;
        x = cmd->u.move.pos[0];
        y = cmd->u.move.pos[1];
        z = cmd->u.move.pos[2];
        l->color[0] = sinf(a) * x;
        l->color[1] = sinf(a) * y;
        l->color[2] = sinf(a) * z;
        if (cmd->state == 2) {
            l->color[0] = 0.0f;
            l->color[1] = 0.0f;
            l->color[2] = 0.0f;
            cmd->state = 3;
        } else {
            cmd->frame++;
            if (m->speed2 != 0.0f && m->speed2 < cmd->frame) {
                cmd->state = 2;
            }
        }
        break;
    }
    }
}

/* One frame of fading a part's colour in, or of making it glow. */
void FldMoveCmdUpdateGlobal4(FldMoveCmd *cmd) {
    FldMoveCmdFade *f;
    Part *p;
    s32 color;
    f32 v;
    f32 alpha;

    switch (cmd->type) {
    case 1:
        f = &cmd->u.fade;
        p = f->part;
        if (cmd->state == 0) {
            if (!(p->flags & 0x40)) {
                cmd->state++;
                PART_SET_COLOR(p, f->color, f->from);
            }
        } else if (f->time == 0 || cmd->state == 2) {
            p->flags &= ~0x40;
            cmd->state = 3;
        } else {
            alpha = p->alpha;
            alpha += (f->to - alpha) / f->time;
            p->alpha = alpha;
            f->time--;
        }
        break;
    case 2:
        f = &cmd->u.fade;
        p = f->part;
        if (cmd->state == 0) {
            cmd->state++;
            if (!(p->flags & 0x40)) {
                PART_SET_COLOR(p, f->color, f->from);
            }
        } else if (f->time == 0 || cmd->state == 2) {
            p->flags &= ~0x40;
            cmd->state = 3;
        } else {
            f32 sign = 1.0f;

            if (cmd->flags & 0x10) {
                sign = -1.0f;
            }
            alpha = p->alpha;
            alpha += sign * ((f->to - f->from) * 0.25f);
            if (f->to <= alpha) {
                cmd->flags |= 0x10;
            }
            if (alpha <= f->from) {
                cmd->flags &= ~0x10;
            }
            p->alpha = alpha;
            f->time--;
        }
        break;
    }
}

/* Runs the global commands and frees the finished ones. */
void FldMoveCmdGlobalUpdate(void) {
    FldMoveCmd *cmd;
    FldMoveCmd *prev = NULL;

    for (cmd = fldMoveCmdGlobalList; cmd != NULL; cmd = cmd->next) {
        switch (cmd->kind) {
        case 1:
            FldMoveCmdUpdateGlobal1(cmd);
            break;
        case 2:
            if (gFieldMenuOpen == 0) {
                FldMoveCmdUpdateGlobal2(cmd);
            }
            break;
        case 3:
            if (gFieldMenuOpen == 0) {
                FldMoveCmdUpdateGlobal3(cmd);
            }
            break;
        case 4:
            if (gFieldMenuOpen == 0) {
                FldMoveCmdUpdateGlobal4(cmd);
            }
            break;
        }
        if (cmd->state == 3) {
            if (prev == NULL) {
                fldMoveCmdGlobalList = cmd->next;
            } else {
                prev->next = cmd->next;
            }
            FldMoveCmdFree(cmd);
        } else {
            prev = cmd;
        }
    }
}

void FldMoveCmdGlobalFreeAll(void) {
    FldMoveCmd *first = fldMoveCmdGlobalList;
    FldMoveCmd *cmd;

    if (first != NULL) {
        cmd = first->next;
        FldMoveCmdFree(first);
        fldMoveCmdGlobalList = NULL;
        for (; cmd != NULL; cmd = cmd->next) {
            FldMoveCmdFree(cmd);
        }
    }
}

void FldObjMoveCmdAppend(FldMoveCmdOwner *owner, FldMoveCmd *cmd) {
    FldMoveCmd **head = owner->type == 0x14 ? &owner->moveCmds : &owner->otherMoveCmds;
    FldMoveCmd *last;

    if (*head == NULL) {
        *head = cmd;
        cmd->next = NULL;
        return;
    }
    last = *head;
    while (last->next != NULL) {
        last = last->next;
    }
    last->next = cmd;
    cmd->next = NULL;
}

/* The same for an object whose list is always the one at 0x2C. */
void FldObjMoveCmdAppendDirect(FldMoveCmdOwner *owner, FldMoveCmd *cmd) {
    FldMoveCmd *last;

    if (owner->moveCmds == NULL) {
        owner->moveCmds = cmd;
        return;
    }
    last = owner->moveCmds;
    while (last->next != NULL) {
        last = last->next;
    }
    last->next = cmd;
    cmd->next = NULL;
}

/* Moves an object to a place. */
s16 FldObjMoveTo(FldMoveCmdOwner *owner, f32 *v, s32 flags, f32 speed) {
    FldMoveCmd *cmd;

    cmd = FldMoveCmdAlloc();
    cmd->state = 0;
    cmd->type = 2;
    cmd->flags = 0;
    cmd->kind = 0;
    cmd->u.move.pos[0] = v[0];
    cmd->u.move.pos[1] = v[1];
    cmd->u.move.pos[2] = v[2];
    cmd->u.move.speed = speed;
    if (flags & 1) {
        cmd->flags = 0x10;
    }
    if (flags & 2) {
        cmd->flags |= 0x20;
    }
    FldObjMoveCmdAppend(owner, cmd);
    return cmd->id;
}

/* Moves an object at a velocity. */
s16 FldObjMoveVelocity(FldMoveCmdOwner *owner, f32 *v, s32 flags, f32 speed) {
    FldMoveCmd *cmd;

    cmd = FldMoveCmdAlloc();
    cmd->state = 0;
    cmd->type = 3;
    cmd->flags = 0;
    cmd->kind = 0;
    cmd->u.move.pos[0] = v[0];
    cmd->u.move.pos[1] = v[1];
    cmd->u.move.pos[2] = v[2];
    if (flags & 1) {
        cmd->flags = 0x10;
    }
    if (flags & 2) {
        cmd->flags |= 0x20;
    }
    cmd->u.move.speed = speed;
    FldObjMoveCmdAppend(owner, cmd);
    return cmd->id;
}

/* Moves an object to a place, on the list at 0x2C. */
s16 FldObjMoveToDirect(FldMoveCmdOwner *owner, f32 *v, s32 flags, f32 speed) {
    FldMoveCmd *cmd;

    cmd = FldMoveCmdAlloc();
    cmd->flags = 0;
    cmd->type = 2;
    cmd->state = 0;
    cmd->kind = 0;
    cmd->u.move.pos[0] = v[0];
    cmd->u.move.pos[1] = v[1];
    cmd->u.move.pos[2] = v[2];
    cmd->u.move.speed = speed;
    if (flags & 1) {
        cmd->flags = 0x10;
    }
    if (flags & 2) {
        cmd->flags |= 0x20;
    }
    FldObjMoveCmdAppendDirect(owner, cmd);
    return cmd->id;
}

/* Moves an object at a velocity, on the list at 0x2C. */
s16 FldObjMoveVelocityDirect(FldMoveCmdOwner *owner, f32 *v, s32 flags, f32 speed) {
    FldMoveCmd *cmd;

    cmd = FldMoveCmdAlloc();
    cmd->flags = 0;
    cmd->type = 3;
    cmd->state = 0;
    cmd->kind = 0;
    cmd->u.move.pos[0] = v[0];
    cmd->u.move.pos[1] = v[1];
    cmd->u.move.pos[2] = v[2];
    if (flags & 1) {
        cmd->flags = 0x10;
    }
    if (flags & 2) {
        cmd->flags |= 0x20;
    }
    cmd->u.move.speed = speed;
    FldObjMoveCmdAppendDirect(owner, cmd);
    return cmd->id;
}

s16 FldMoveCmdGlobalAdd11(s32 a, s32 c) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();

    cmd->u.i.a = a;
    cmd->u.i.c = c;
    cmd->state = 0;
    cmd->flags = 0;
    cmd->u.i.d = 0;
    cmd->kind = 1;
    cmd->type = 1;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}

s16 FldMoveCmdGlobalAdd12(s32 c, f32 b) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();

    cmd->u.f.b = b;
    cmd->u.f.c = c;
    cmd->state = 0;
    cmd->flags = 0;
    cmd->u.f.d = 0;
    cmd->kind = 1;
    cmd->type = 2;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}

s16 FldMoveCmdGlobalAdd21(s32 a) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();

    cmd->u.i.a = a;
    cmd->state = 0;
    cmd->flags = 0;
    cmd->kind = 2;
    cmd->type = 1;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}

s16 FldMoveCmdGlobalAdd22(s32 b, s32 a) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();

    cmd->u.i.a = a;
    cmd->u.i.b = b;
    cmd->state = 0;
    cmd->flags = 0;
    cmd->kind = 2;
    cmd->type = 2;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}

s16 FldMoveCmdGlobalAdd23(void) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();

    cmd->state = 0;
    cmd->flags = 0;
    cmd->frame = 0;
    cmd->kind = 2;
    cmd->type = 3;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}

s16 FldMoveCmdGlobalAdd31(f32 *v, f32 speed) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();

    cmd->kind = 3;
    cmd->state = 0;
    cmd->type = 1;
    cmd->flags = 0;
    cmd->u.move.pos[0] = *(v++);
    cmd->u.move.pos[1] = *v;
    cmd->u.move.pos[2] = v[1];
    cmd->u.move.speed = speed;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}

/* A zero vector cancels the commands of this kind instead. */
s16 FldMoveCmdGlobalAdd32(f32 *v, f32 speed, f32 speed2) {
    FldMoveCmd *cmd;
    FldMoveCmdMove *p;

    if (v[0] == 0.0f && v[1] == 0.0f && v[2] == 0.0f) {
        FldMoveCmdGlobalCancelKind(3, 2);
        return 0;
    }
    cmd = FldMoveCmdAlloc();
    cmd->kind = 3;
    cmd->type = 2;
    cmd->state = 0;
    cmd->flags = 0;
    cmd->frame = 0;
    p = &cmd->u.move;
    cmd->u.move.pos[0] = *v++;
    cmd->u.move.pos[1] = v[0];
    cmd->u.move.pos[2] = v[1];
    p->speed = speed;
    p->speed2 = speed2;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}

s16 FldMoveCmdGlobalAdd41(s32 a, s32 b, s32 e, f32 c, f32 d) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();
    FldMoveCmdK4 *p;

    cmd->kind = 4;
    p = &cmd->u.k4;
    cmd->type = 1;
    cmd->state = 0;
    cmd->flags = 0;
    p->a = a;
    p->c = c;
    p->d = d;
    p->b = b;
    p->e = e;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}

s16 FldMoveCmdGlobalAdd42(s32 a, s32 b, s32 e, f32 c, f32 d) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();
    FldMoveCmdK4 *p;

    cmd->kind = 4;
    p = &cmd->u.k4;
    cmd->type = 2;
    cmd->state = 0;
    cmd->flags = 0;
    p->a = a;
    p->c = c;
    p->d = d;
    p->b = b;
    p->e = e;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}

s16 FldMoveCmdGlobalAdd24(void) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();

    cmd->state = 0;
    cmd->flags = 0;
    cmd->kind = 2;
    cmd->type = 4;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}
