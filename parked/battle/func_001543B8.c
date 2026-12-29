/* Parked: score 595, 4 bytes short. An enemy attack state machine (approach, strike, return); motion store order. */
#include "common.h"

typedef struct {
    u32 unk0;
    u32 frames;
} Motion;

typedef struct {
    s32 kind;
    u8 unk4[0x38];
    Motion *charge;
    Motion *idle;
    Motion *ready;
    u8 unk48[0x24];
    Motion *strike;
    u8 unk70[4];
    s32 chargeFlags;
    s32 idleFlags;
    s32 readyFlags;
    u8 unk80[0x24];
    s32 strikeFlags;
} Data;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    s32 index;
    u8 unk4[8];
    f32 fade;
    u8 unk10[0x18];
    Motion *motion;
    u8 unk2C[4];
    s32 unk30;
    s32 unk34;
    f32 frame;
    u8 unk3C[4];
    f32 last;
    f32 end;
    u8 unk48[4];
    s32 time;
    s32 state;
    s32 step;
    s32 target;
    u8 unk5C[4];
    u32 flags;
    s32 options;
    u8 unk68[4];
    s32 timer;
    f32 radius;
    u8 unk74[0xC];
    Vec3 position;
    Vec3 previous;
    u8 unk98[0x10];
    s32 angle;
    u8 unkAC[0x14];
    s32 unkC0;
    u8 unkC4[4];
    f32 wait;
    f32 rate;
    u8 unkD0[0x38];
    f32 speed;
    f32 brake;
    u8 unk110[0x10];
    Data *data;
    u8 unk124[0x1C];
    s32 maxPoints;
    s32 points;
    u8 unk148[0x14];
    s32 agility;
    u8 unk160[0x60];
    s32 status;
    u8 unk1C4[0x88];
    f32 scale;
    u8 unk250[4];
} Actor;

typedef struct {
    u8 unk0[0x1A];
    s16 speed;
    u8 unk1C[0xF];
    u8 gain;
    u8 unk2C[0x18];
    s16 reach;
    u8 unk46[0xA];
} Creature;

typedef struct {
    f32 x;
    f32 z;
} Vec2;

extern Actor D_00161B18[];
extern Creature *D_00161B00;
extern s32 D_00164ACC;
extern s32 D_00165648;
extern s32 D_00165F08[];
extern s32 gSpecialBattle;
extern void func_0010C1B0(Actor *);
extern s32 func_0010C748(Actor *);
extern void func_0010C988(Vec2 *, s32);
extern void func_0011A2C8(Actor *, s32);
extern void func_0011CE28(Actor *, Actor *, s32);
extern void func_001206A8(Actor *, s32, f32, f32, f32);
extern void func_00129058(Actor *, f32, f32);
extern s32 func_0012A490(Actor *);
extern void func_0012A5B0(Actor *, s32, s32, f32);
extern void func_0012E220(Actor *, f32);
extern s32 KeyListFind(Actor *, s32, s32);
extern void SePlay(s32, Vec3 *);

#define ATAN2 (*(f32 (**)(f32, f32))0x10190C)
#define ANGLE(x, z) ((s32)((double)ATAN2(x, z) * 65536.0 / 6.283185307179586))
#define SQRT (*(f32 (**)(f32))0x100A4C)
#define SIN (*(f32 (**)(s32))0x100A44)
#define COS (*(f32 (**)(s32))0x100598)

static inline void SetMotion(Actor *actor, Motion *motion, s32 flags, f32 start) {
    u32 frames = motion->frames;

    if (start < 0.0f) {
        start = 0.0f;
    }
    actor->unk34 = flags;
    actor->last = start;
    actor->unk30 = flags;
    actor->frame = start;
    actor->motion = motion;
    actor->end = (f32)frames - 1.0f;
}

static inline f32 Distance(Actor *a, Actor *b) {
    f32 dx = a->position.x - b->position.x;
    f32 dz = a->position.z - b->position.z;

    return SQRT(dx * dx + dz * dz);
}

void func_001543B8(Actor *actor) {
    Data *data = actor->data;
    Actor *target = &D_00161B18[actor->target];
    Vec2 home;
    f32 step;
    s32 i;

    switch (actor->state) {
        case 0:
            switch (actor->step) {
                case 0:
                    actor->rate = 1.0f / 60.0f;
                    if (actor->motion != data->idle && actor->motion != data->ready) {
                        {
                            Motion *m = data->idle;
                            s32 flags = data->idleFlags;

                            SetMotion(actor, m, flags, 0.0f);
                        }
                        actor->unk34 = 0;
                        actor->last = actor->end;
                    }
                    actor->step++;
                case 1:
                    if (D_00164ACC <= 0) {
                        actor->previous = actor->position;
                        func_0011A2C8(actor, 0x83);
                        break;
                    }
                    func_0010C1B0(actor);
                    if (actor->frame == actor->last && actor->motion == data->idle) {
                        {
                            Motion *m = data->ready;
                            s32 flags = data->readyFlags;

                            SetMotion(actor, m, flags, 0.0f);
                        }
                    }
                    if (actor->wait <= 0.0f) {
                        if (actor->target < 4 && !(actor->status & 8)) {
                            actor->unkC0 = 1;
                            actor->wait = D_00161B00[data->kind - 1].speed * 0.0001f;
                            func_0011A2C8(actor, 0x80);
                            actor->previous = actor->position;
                        } else {
                            actor->step = 0;
                            actor->wait = 0.0f;
                            actor->state++;
                            actor->rate = 0.0f;
                        }
                    }
                    break;
            }
            break;
        case 1:
            switch (actor->step) {
                case 0:
                    actor->time = 0x100;
                    if (actor->options & 0x200) {
                        if (Distance(target, actor) > actor->radius + target->radius + D_00161B00[data->kind - 1].reach) {
                            func_001206A8(actor, 0, 1.0f, 1.0f, 1.0f);
                            SePlay(0x1B, &actor->position);
                            actor->fade = 0.0f;
                            actor->time = 0;
                        }
                    }
                    {
                        Motion *m = data->charge;
                        s32 flags = data->chargeFlags;

                        SetMotion(actor, m, flags, 0.0f);
                    }
                    actor->step++;
                case 1:
                    if (actor->time < 0x10) {
                        if (actor->time >= 0xE) {
                            actor->angle = ANGLE(target->position.x - actor->position.x, target->position.z - actor->position.z);
                            step = Distance(target, actor) - (actor->radius + target->radius + D_00161B00[data->kind - 1].reach);
                            (*(s32 (**)(void))0x10087C)();
                            step *= 0.1f;
                            for (i = 9; i >= 0; i--) {
                                func_00129058(actor, SIN(actor->angle) * step, COS(actor->angle) * step);
                            }
                            (*(void (**)(void))0x10080C)();
                            func_001206A8(actor, 0, 1.0f, 1.0f, 1.0f);
                            actor->step++;
                        }
                    } else {
                        if (func_0012A490(actor)) {
                            actor->step++;
                        }
                        if (--actor->timer <= 0) {
                            func_0012E220(actor, D_00161B00[data->kind - 1].speed * 0.0001f);
                        }
                    }
                    break;
                case 2:
                    {
                        Motion *arg1 = data->strike;
                        s32 arg2 = data->strikeFlags;

                        actor->flags |= 1;
                        SetMotion(actor, arg1, arg2, 0.0f);
                    }
                    actor->unk34 = 0;
                    actor->last = actor->end;
                    actor->speed = actor->agility * 9.6f * (D_00165648 == 0xC ? actor->scale : 0.01f);
                    if (actor->speed > 12.0f) {
                        actor->speed = 12.0f;
                    }
                    actor->step++;
                    actor->brake = actor->speed * 0.03125f;
                case 3:
                    if (actor->fade < 1.0f) {
                        actor->fade += 0.0625f;
                        if (actor->fade > 1.0f) {
                            actor->fade = 1.0f;
                        }
                    }
                    func_0010C1B0(actor);
                    func_0012A5B0(actor, actor->angle, 3, actor->speed);
                    actor->speed -= actor->brake;
                    if (actor->speed < 0.0f) {
                        actor->speed = 0.0f;
                    }
                    if (KeyListFind(actor, 1, 0)) {
                        if (func_0010C748(actor)) {
                            func_0011CE28(actor, target, ANGLE(actor->position.x - target->position.x, actor->position.z - target->position.z));
                            actor->points += D_00161B00[data->kind - 1].gain + D_00165F08[actor->index];
                            if (actor->points < 0) {
                                actor->points = 0;
                            } else if (actor->points > actor->maxPoints) {
                                actor->points = actor->maxPoints;
                            }
                        }
                        actor->flags &= ~1;
                        actor->step = 0;
                        actor->state++;
                        actor->unkC0 = 1;
                        actor->wait = D_00161B00[data->kind - 1].speed * 0.0001f;
                        actor->step = 1;
                    }
                    break;
            }
            break;
        case 2:
            if (actor->step == 0 || actor->frame == actor->last) {
                if (gSpecialBattle <= 100) {
                    func_0010C988(&home, 1);
                    actor->previous.x = home.x;
                    actor->previous.z = home.z;
                }
                func_0011A2C8(actor, 0x80);
            }
            break;
    }
}
