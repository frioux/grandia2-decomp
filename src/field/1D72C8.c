#include "common.h"
#include "slots.h"

/* Runs an actor's script: sounds, the changes of mode, then its commands until one takes more than a frame. */

typedef struct {
    s16 op;
    s16 arg2;
    s16 arg3;
} Command1D72C8;

typedef struct {
    u8 pad0[6];
    Command1D72C8 commands[32];
} Script1D72C8;

typedef struct {
    u8 pad0[8];
    f32 pos[3];
} Model1D72C8;

typedef struct {
    u8 pad0[0xA];
    s16 base;
    s16 range;
    s16 sound;
    u8 pad10[2];
    s16 timer;
} Sub1D72C8;

typedef struct {
    u8 pad0[4];
    u16 mode;
    u16 flags;
    u8 pad8[4];
    Model1D72C8 *model;
    u8 pad10[0x34];
    s8 area;
    s8 state;
    s8 pc;
    u8 pad47;
    u16 frame;
    u8 pad4A[2];
    Sub1D72C8 *sub;
    Script1D72C8 *table[5][5];
} Act1D72C8;
typedef s32 (*Command1D72C8Fn)(Script1D72C8 *script, Act1D72C8 *o, s32 arg2, s32 arg3);
extern s16 gChrTenantOpRunsAtOnce[];
extern Command1D72C8Fn gChrTenantOpFuncs[];
extern void ChrTenantSoundPlayAt(s32 sound, f32 *pos);
extern void ChrTenantAiSetMode(Act1D72C8 *o, s32 state);
extern s32 ChrTenantCanSeeLeader(Act1D72C8 *o);
extern s32 ChrTenantCheckLeaveArea(Act1D72C8 *o, Script1D72C8 *script);
extern void ChrTenantSlotsMoveCancel(Act1D72C8 *o);
extern void ChrTenantSlotsMoveAdd42(Act1D72C8 *o, s32 arg1, s32 arg2, f32 arg3, f32 arg4);

static inline s32 NextTime(Act1D72C8 *o) {
    s32 base = o->sub->base;

    if (o->sub->range == 0) {
        return base;
    }
    return base + syRand() % o->sub->range;
}

/* Restarts the time until the character makes its sound again. */
static inline void Rearm(Act1D72C8 *o) {
    Sub1D72C8 *sub = o->sub;

    sub->timer = NextTime(o);
}

void ChrTenantAiUpdate(Act1D72C8 *o, Script1D72C8 *script) {
    f32 unused[4];

    if (o->sub != 0) {
        if (o->mode == 1 || o->mode == 3) {
            if (--o->sub->timer <= 0) {
                ChrTenantSoundPlayAt(o->sub->sound, o->model->pos);
                Rearm(o);
            }
        }
    }
    if (o->mode != 0) {
        if (o->flags & 2) {
            ChrTenantAiSetMode(o, 3);
            script = o->table[o->area][3];
        }
    }
    if (o->mode == 1) {
        if (o->sub != 0) {
            if (ChrTenantCanSeeLeader(o) != 0) {
                ChrTenantAiSetMode(o, 2);
                script = o->table[o->area][2];
            }
        }
    }
    while (1) {
        s16 *ops = &script->commands[0].op;
        s16 *args2 = &script->commands[0].arg2;
        s16 *args3 = &script->commands[0].arg3;
        s32 op;
        s16 arg2;
        s16 arg3;
        s32 running;

        goto body;
advance:
        o->state = 0;
        o->pc++;
        if (o->pc < 32) {
            goto check;
        }
        if (o->mode == 0 || o->mode == 3) {
            o->mode = 1;
            o->pc = 0;
            if (o->sub != 0) {
                Rearm(o);
            }
            return;
        }
        if (o->mode == 1 || o->mode == 2) {
            if (o->mode == 2) {
                if (o->sub != 0) {
                    ChrTenantSlotsMoveCancel(o);
                    ChrTenantSlotsMoveAdd42(o, 0, 0, 0.0f, 0.0f);
                }
            }
            o->pc = 0;
            o->mode = 3;
            return;
        }
        o->pc = 0;
        if (o->sub != 0) {
            Rearm(o);
        }
        o->mode = 1;
        return;
check:
        op = ops[o->pc * 3];
        if (gChrTenantOpRunsAtOnce[op] != 1) {
            return;
        }
body:
        {
            s16 *p = ops;
            s16 *q = args2;
            s16 *r = args3;

            p += o->pc * 3;
            q += o->pc * 3;
            r += o->pc * 3;
            op = *p;
            arg2 = *q;
            arg3 = *r;
        }
        if (op >= 30) {
            return;
        }
        if (op < 0) {
            return;
        }
        if (gChrTenantOpFuncs[op] == 0) {
            return;
        }
        if (o->sub != 0) {
            if (op == 3) {
                arg3 += 2;
            }
            if (op == 6) {
                arg3 += 2;
            }
            if (op == 7) {
                arg2 += 2;
            }
            if (op == 9) {
                arg2 += 2;
            }
            if (op == 11) {
                arg2 += 2;
            }
            if (op == 12) {
                arg2 += 2;
            }
        }
        running = gChrTenantOpFuncs[op](script, o, arg2, arg3);
        if (ChrTenantCheckLeaveArea(o, script) != 0) {
            return;
        }
        if (o->state == 0) {
            o->frame = 0;
        }
        if (running == 0) {
            goto advance;
        }
        return;
    }
}
