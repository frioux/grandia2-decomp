/* Move commands: allocating, queueing and running them. */
#pragma oldas
#include "common.h"
#include "field_movecmd.h"
#include "field_party.h"
#include "slots.h"

/* lights the model in a colour of its own */
#define MODEL_SET_COLOR(m, rgb, intensity)  \
    color = (rgb);                          \
    (m)->attr |= CHR_MODEL_COLOR;           \
    (m)->color[0] = (intensity);            \
    v = color & 0xFF;                       \
    (m)->color[3] = v;                      \
    color >>= 8;                            \
    v = color & 0xFF;                       \
    (m)->color[2] = v;                      \
    color >>= 8;                            \
    v = color & 0xFF;                       \
    (m)->color[1] = v

/* what func_00212DB8 returns: the light these commands move and pulse */
typedef struct {
    u8 pad0[0x44];
    f32 pos[3];
    u8 pad50[0x10];
    f32 color[3];
} MoveCmdLight;

extern FldMoveCmdPool *fldMoveCmdPool;
extern u16 fldMoveCmdNextId;
extern FldMoveCmd *fldMoveCmdGlobalList;
void FadeSet(u32, f32);
void FadeGet(f32 *, f32 *);
extern f32 gFldMoveCmdGatherX;
extern f32 gFldMoveCmdGatherY;
extern f32 gFldMoveCmdGatherZ;
void EvtSystemFlagSet(s32, s32, s32);
void GuestFlyOffStep(f32 *, ChrModel *, s32);
s32 FieldCamGetZoomMode(void);
Party *PartyGetState(void);
void func_00212DC8(s32, s32);
void FldInputLockSet(s32, s32);
f32 InvSqrt(f32);
MoveCmdLight *func_00212DB8(void);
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
    ((s32 *)cmd)[-1] = 0;
}

/* Cancels the global commands with an id. */
s32 FldMoveCmdGlobalCancel(s16 id) {
    FldMoveCmd *cmd = fldMoveCmdGlobalList;

    if (cmd == NULL) {
        return 0;
    }
    if (cmd->id == id) {
        cmd->state = MOVE_CMD_CANCELLED;
    }
    for (; cmd->next != NULL; cmd = cmd->next) {
        if (cmd->next->id == id) {
            cmd->next->state = MOVE_CMD_CANCELLED;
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
            cmd->state = MOVE_CMD_CANCELLED;
        }
    }
    return 1;
}

/* Takes the command with `id` out of the owner's list and frees it. */
s32 FldObjMoveCmdRemoveById(FldMoveCmdOwner *owner, s16 id) {
    FldMoveCmd **head = owner->type == FLD_CHR_PARTY ? &owner->moveCmds : &owner->otherMoveCmds;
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

/* One frame of changing the screen fade's colour (type 1) or level (type 2)
 * over some frames. */
void FldMoveCmdUpdateGlobal1(FldMoveCmd *o) {
    FldMoveCmdScreenFade *d = &o->u.screen;
    FldMoveCmdColor cur;
    f32 level;

    switch (o->type) {
    case 0:
        o->state = MOVE_CMD_DONE;
        break;
    case 1: {
        s32 n = d->frames;

        if (n == 0) {
            FadeGet(&cur, &level);
            FadeSet(o->u.screen.color.w, level);
            o->state = MOVE_CMD_DONE;
        } else {
            FadeGet(&cur, &level);
            cur.w = ((u8)(cur.c.b + delta(o->u.screen.color.c.b, cur.c.b) / n) << 16)
                    | ((u8)(cur.c.g + delta(o->u.screen.color.c.g, cur.c.g) / n) << 8)
                    | (u8)(cur.c.r + delta(o->u.screen.color.c.r, cur.c.r) / n);
            FadeSet(cur.w, level);
            d->frames--;
        }
        break;
    }
    case 2:
        if (d->frames == 0) {
            FadeGet(&cur, &level);
            FadeSet(cur.w, d->level);
            o->state = MOVE_CMD_DONE;
        } else {
            FadeGet(&cur, &level);
            level += (d->level - level) / d->frames;
            FadeSet(cur.w, level);
            d->frames--;
        }
        break;
    }
}

/* One frame of a script's effect on the party: the guest flying off the
 * leader's shoulder, a member held back, gathering everyone at the leader, or
 * holding the input while the screen is dark. */
void FldMoveCmdUpdateGlobal2(FldMoveCmd *o) {
    f32 v[2];
    s32 i, n;
    FieldActor *c, *h;
    Party *p;

    switch (o->type) {
    case 1:
        if (o->u.party.time < 0) {
            o->state = MOVE_CMD_DONE;
            EvtSystemFlagSet(0x19, 1, 1);
        } else {
            c = PartyMemberGet(0);
            h = PartyGetMemberById(9);
            GuestFlyOffStep(c->model->pos, h->model, o->u.party.time);
        }
        o->u.party.time--;
        break;
    case 2:
        if (o->u.party.time == -1) {
            c = PartyMemberGet(o->u.party.member);
            if (c != 0) {
                c->attr |= 0x1000;
            }
            o->state = MOVE_CMD_DONE;
        } else {
            c = PartyMemberGet(o->u.party.member);
            if (o->u.party.time == 0) {
                o->state = MOVE_CMD_DONE;
                if (c != 0) {
                    c->attr &= 0xEFFF;
                }
            } else if (c != 0) {
                c->attr |= 0x1000;
            }
            o->u.party.time--;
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
            p->flags |= 1;
            for (i = 1; i < 4; i++) {
                c = PartyMemberGet(i);
                if (c != 0) {
                    c->attr |= 0x800;
                }
            }
        } else {
            c = PartyMemberGet(0);
            if (!(o->flags & 0x10)) {
                if (c->status2 & 2) {
                    f32 x = c->model->pos[0];
                    f32 y = c->model->pos[1];
                    f32 z = c->model->pos[2];

                    c->attr &= ~1;
                    gFldMoveCmdGatherX = x;
                    gFldMoveCmdGatherY = y;
                    gFldMoveCmdGatherZ = z;
                    func_00212DC8(0, 1);
                    c = PartyGetMemberById(9);
                    c->attr &= ~1;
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
                            || (c->status2 & 2)) {
                            c->attr &= ~1;
                        }
                    }
                }
            }
        }
        goto count;
    late:
        if (o->frame == 0) {
            p = PartyGetState();
            p->flags |= 1;
        }
    count:
        o->frame++;
        break;
    case 4:
        FadeGet(&v[0], &v[1]);
        if (o->state == MOVE_CMD_CANCELLED) {
            FldInputLockSet(0, 0);
            o->state = MOVE_CMD_DONE;
        } else if (0.5f < v[1]) {
            FldInputLockSet(0, 1);
        } else {
            FldInputLockSet(0, 0);
            o->state = MOVE_CMD_DONE;
        }
        break;
    }
}

/* One frame of moving the light towards a place (type 1), or of pulsing its
 * colour (type 2). */
void FldMoveCmdUpdateGlobal3(FldMoveCmd *cmd) {
    MoveCmdLight *l;
    f32 x, y, z;

    switch (cmd->type) {
    case 1: {
        FldMoveCmdMove *m;
        f32 len2, inv, speed;

        l = func_00212DB8();
        m = &cmd->u.move;
        if (cmd->state == MOVE_CMD_NEW) {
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
            cmd->state = MOVE_CMD_DONE;
        }
        break;
    }
    case 2: {
        FldMoveCmdMove *m = &cmd->u.move;
        f32 a;

        l = func_00212DB8();
        if (cmd->state == MOVE_CMD_NEW) {
            cmd->state++;
        }
        a = (f32)(6.283 / m->speed) * cmd->frame;
        x = cmd->u.move.pos[0];
        y = cmd->u.move.pos[1];
        z = cmd->u.move.pos[2];
        l->color[0] = sinf(a) * x;
        l->color[1] = sinf(a) * y;
        l->color[2] = sinf(a) * z;
        if (cmd->state == MOVE_CMD_CANCELLED) {
            l->color[0] = 0.0f;
            l->color[1] = 0.0f;
            l->color[2] = 0.0f;
            cmd->state = MOVE_CMD_DONE;
        } else {
            cmd->frame++;
            if (m->speed2 != 0.0f && m->speed2 < cmd->frame) {
                cmd->state = MOVE_CMD_CANCELLED;
            }
        }
        break;
    }
    }
}

/* One frame of fading a model's own colour (type 1), or of making it glow
 * (type 2). */
void FldMoveCmdUpdateGlobal4(FldMoveCmd *cmd) {
    FldMoveCmdFade *f;
    ChrModel *p;
    s32 color;
    f32 v;
    f32 alpha;

    switch (cmd->type) {
    case 1:
        f = &cmd->u.fade;
        p = f->model;
        if (cmd->state == MOVE_CMD_NEW) {
            if (!(p->attr & CHR_MODEL_COLOR)) {
                cmd->state++;
                MODEL_SET_COLOR(p, f->color, f->from);
            }
        } else if (f->time == 0 || cmd->state == MOVE_CMD_CANCELLED) {
            p->attr &= ~CHR_MODEL_COLOR;
            cmd->state = MOVE_CMD_DONE;
        } else {
            alpha = p->color[0];
            alpha += (f->to - alpha) / f->time;
            p->color[0] = alpha;
            f->time--;
        }
        break;
    case 2:
        f = &cmd->u.fade;
        p = f->model;
        if (cmd->state == MOVE_CMD_NEW) {
            cmd->state++;
            if (!(p->attr & CHR_MODEL_COLOR)) {
                MODEL_SET_COLOR(p, f->color, f->from);
            }
        } else if (f->time == 0 || cmd->state == MOVE_CMD_CANCELLED) {
            p->attr &= ~CHR_MODEL_COLOR;
            cmd->state = MOVE_CMD_DONE;
        } else {
            f32 sign = 1.0f;

            if (cmd->flags & 0x10) {
                sign = -1.0f;
            }
            alpha = p->color[0];
            alpha += sign * ((f->to - f->from) * 0.25f);
            if (f->to <= alpha) {
                cmd->flags |= 0x10;
            }
            if (alpha <= f->from) {
                cmd->flags &= ~0x10;
            }
            p->color[0] = alpha;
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
        case MOVE_CMD_FADE:
            FldMoveCmdUpdateGlobal1(cmd);
            break;
        case MOVE_CMD_PARTY:
            if (gFieldMenuOpen == 0) {
                FldMoveCmdUpdateGlobal2(cmd);
            }
            break;
        case MOVE_CMD_LIGHT:
            if (gFieldMenuOpen == 0) {
                FldMoveCmdUpdateGlobal3(cmd);
            }
            break;
        case MOVE_CMD_MODEL:
            if (gFieldMenuOpen == 0) {
                FldMoveCmdUpdateGlobal4(cmd);
            }
            break;
        }
        if (cmd->state == MOVE_CMD_DONE) {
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

/* frees every global command */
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

/* adds to the end of a character's list */
void FldObjMoveCmdAppend(FldMoveCmdOwner *owner, FldMoveCmd *cmd) {
    FldMoveCmd **head = owner->type == FLD_CHR_PARTY ? &owner->moveCmds : &owner->otherMoveCmds;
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

/* The same for a party member. */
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
    cmd->state = MOVE_CMD_NEW;
    cmd->type = 2;
    cmd->flags = 0;
    cmd->kind = MOVE_CMD_OBJECT;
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
    cmd->state = MOVE_CMD_NEW;
    cmd->type = 3;
    cmd->flags = 0;
    cmd->kind = MOVE_CMD_OBJECT;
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

/* Moves an object to a place, a party member. */
s16 FldObjMoveToDirect(FldMoveCmdOwner *owner, f32 *v, s32 flags, f32 speed) {
    FldMoveCmd *cmd;

    cmd = FldMoveCmdAlloc();
    cmd->flags = 0;
    cmd->type = 2;
    cmd->state = MOVE_CMD_NEW;
    cmd->kind = MOVE_CMD_OBJECT;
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

/* Moves an object at a velocity, a party member. */
s16 FldObjMoveVelocityDirect(FldMoveCmdOwner *owner, f32 *v, s32 flags, f32 speed) {
    FldMoveCmd *cmd;

    cmd = FldMoveCmdAlloc();
    cmd->flags = 0;
    cmd->type = 3;
    cmd->state = MOVE_CMD_NEW;
    cmd->kind = MOVE_CMD_OBJECT;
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

/* fades the screen to a colour over some frames */
s16 FldMoveCmdGlobalAdd11(s32 a, s32 c) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();

    cmd->u.screen.color.w = a;
    cmd->u.screen.frames = c;
    cmd->state = MOVE_CMD_NEW;
    cmd->flags = 0;
    cmd->u.screen.unkA = 0;
    cmd->kind = MOVE_CMD_FADE;
    cmd->type = 1;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}

/* fades the screen to a level over some frames */
s16 FldMoveCmdGlobalAdd12(s32 c, f32 b) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();

    cmd->u.screen.level = b;
    cmd->u.screen.frames = c;
    cmd->state = MOVE_CMD_NEW;
    cmd->flags = 0;
    cmd->u.screen.unkA = 0;
    cmd->kind = MOVE_CMD_FADE;
    cmd->type = 2;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}

/* the guest flies off, a steps of it */
s16 FldMoveCmdGlobalAdd21(s32 a) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();

    cmd->u.party.time = a;
    cmd->state = MOVE_CMD_NEW;
    cmd->flags = 0;
    cmd->kind = MOVE_CMD_PARTY;
    cmd->type = 1;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}

/* holds a party member back for a frames */
s16 FldMoveCmdGlobalAdd22(s32 b, s32 a) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();

    cmd->u.party.time = a;
    cmd->u.party.member = b;
    cmd->state = MOVE_CMD_NEW;
    cmd->flags = 0;
    cmd->kind = MOVE_CMD_PARTY;
    cmd->type = 2;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}

/* gathers the party at the leader */
s16 FldMoveCmdGlobalAdd23(void) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();

    cmd->state = MOVE_CMD_NEW;
    cmd->flags = 0;
    cmd->frame = 0;
    cmd->kind = MOVE_CMD_PARTY;
    cmd->type = 3;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}

/* moves the light to a place */
s16 FldMoveCmdGlobalAdd31(f32 *v, f32 speed) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();

    cmd->kind = MOVE_CMD_LIGHT;
    cmd->state = MOVE_CMD_NEW;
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
        FldMoveCmdGlobalCancelKind(MOVE_CMD_LIGHT, 2);
        return 0;
    }
    cmd = FldMoveCmdAlloc();
    cmd->kind = MOVE_CMD_LIGHT;
    cmd->type = 2;
    cmd->state = MOVE_CMD_NEW;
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

/* fades a model's colour from one intensity to another over e frames */
s16 FldMoveCmdGlobalAdd41(ChrModel *a, s32 b, s32 e, f32 c, f32 d) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();
    FldMoveCmdFade *p;

    cmd->kind = MOVE_CMD_MODEL;
    p = &cmd->u.fade;
    cmd->type = 1;
    cmd->state = MOVE_CMD_NEW;
    cmd->flags = 0;
    p->model = a;
    p->from = c;
    p->to = d;
    p->color = b;
    p->time = e;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}

/* makes a model glow between two intensities for e frames */
s16 FldMoveCmdGlobalAdd42(ChrModel *a, s32 b, s32 e, f32 c, f32 d) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();
    FldMoveCmdFade *p;

    cmd->kind = MOVE_CMD_MODEL;
    p = &cmd->u.fade;
    cmd->type = 2;
    cmd->state = MOVE_CMD_NEW;
    cmd->flags = 0;
    p->model = a;
    p->from = c;
    p->to = d;
    p->color = b;
    p->time = e;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}

/* holds the input while the screen is dark */
s16 FldMoveCmdGlobalAdd24(void) {
    FldMoveCmd *cmd = FldMoveCmdAlloc();

    cmd->state = MOVE_CMD_NEW;
    cmd->flags = 0;
    cmd->kind = MOVE_CMD_PARTY;
    cmd->type = 4;
    FldMoveCmdGlobalAppend(cmd);
    return cmd->id;
}
