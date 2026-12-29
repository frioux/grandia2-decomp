/* Parked: score 765, same size. The repeating version of the enemy attack state machine; motion store order. */
#include "common.h"
#include "slots.h"

typedef struct {
    u32 unk0;
    u32 frames;
} Motion;

typedef struct {
    s32 kind;
    u8 unk4[0x34];
    Motion *rest;
    Motion *charge;
    Motion *idle;
    Motion *ready;
    u8 unk48[0x18];
    Motion *strike;
    Motion *third;
    Motion *finish;
    u8 unk6C[4];
    s32 restFlags;
    s32 chargeFlags;
    s32 idleFlags;
    s32 readyFlags;
    u8 unk80[0x18];
    s32 strikeFlags;
    s32 thirdFlags;
    s32 finishFlags;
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
    u32 options;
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
    u8 unkD0[0x14];
    f32 resume;
    u8 unkE8[0x20];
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
    u8 unk1C4[0x80];
    s32 combo;
    s32 repeat;
    f32 scale;
    u8 unk250[4];
} Actor;

typedef struct {
    u8 unk0[0x14];
    s16 speed;
    u8 unk16[0x14];
    u8 gain;
    u8 unk2B[0x15];
    s16 reach;
    u8 unk42[0xE];
} Creature;

typedef struct {
    f32 x;
    f32 z;
} Vec2;

extern Actor btlUnits[];
extern Creature *btlChrParams;
extern s32 btlEnemiesLeft;
extern s32 btlActingUnit;
extern s32 btlUnitSpAttackBonus[];
extern s32 gSpecialBattle;
extern f32 BtlMotionKeyTime(Actor *, s32, s32);
extern void BtlMotionSetTime(Actor *, f32);
extern void FxTraceStopAll(s32);
extern void BtlUnitTurnToTarget(Actor *);
extern s32 BtlUnitAttackReaches(Actor *);
extern void BtlFindOpenSpots(Vec2 *, s32);
extern void BtlUnitSetState(Actor *, s32);
extern void BtlHitResolve(Actor *, Actor *, s32);
extern void FxAfterimageSnapshot(Actor *, s32, f32, f32, f32);
extern void BtlUnitMoveClamped(Actor *, f32, f32);
extern s32 BtlUnitApproachTarget(Actor *);
extern void BtlUnitMoveDir(Actor *, s32, s32, f32);
extern void FxFailLabelShow(Actor *, f32);
extern s32 KeyListFind(Actor *, s32, s32);
extern void SePlay(s32, Vec3 *);

#define ANGLE(x, z) ((s32)((double)atan2f(x, z) * 65536.0 / 6.283185307179586))

static inline void SetMotion(Actor *actor, Motion *motion, s32 flags, f32 start) {
    u32 frames;

    if (start < 0.0f) {
        start = 0.0f;
    }
    frames = motion->frames;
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

    return njSqrt(dx * dx + dz * dz);
}

void ActionPartyCombo(Actor *actor) {
    Data *data = actor->data;
    Actor *target = &btlUnits[actor->target];
    Vec2 home;
    f32 step;
    s32 i;

    switch (actor->state) {
        case 0:
            switch (actor->step) {
                case 0:
                    actor->rate = 1.0f / 30.0f;
                    actor->repeat = actor->combo;
                    actor->resume = 0.0f;
                    if (actor->motion != data->idle && actor->motion != data->ready) {
                        {
                            Motion *m = data->idle;
                            s32 flags = data->idleFlags;

                            SetMotion(actor, m, flags, actor->resume);
                        }
                        actor->unk34 = 0;
                        actor->last = actor->end;
                    }
                    actor->step++;
                case 1:
                case 2:
                    if (btlEnemiesLeft <= 0) {
                        actor->previous = actor->position;
                        BtlUnitSetState(actor, 0x83);
                        break;
                    }
                    BtlUnitTurnToTarget(actor);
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
                            actor->wait = btlChrParams[data->kind - 1].speed * 0.0001f;
                            BtlUnitSetState(actor, 0x80);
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
                        if (Distance(target, actor) > actor->radius + target->radius + btlChrParams[data->kind - 1].reach) {
                            FxAfterimageSnapshot(actor, 0, 1.0f, 1.0f, 1.0f);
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
                    FxTraceStopAll(actor->index);
                    actor->step++;
                case 1:
                    if (actor->time < 0x10) {
                        if (actor->time >= 0xE) {
                            actor->angle = ANGLE(target->position.x - actor->position.x, target->position.z - actor->position.z);
                            step = Distance(target, actor) - (actor->radius + target->radius + btlChrParams[data->kind - 1].reach);
                            njPushMatrixEx();
                            step *= 0.1f;
                            for (i = 9; i >= 0; i--) {
                                BtlUnitMoveClamped(actor, njSin(actor->angle) * step, njCos(actor->angle) * step);
                            }
                            njPopMatrixEx();
                            FxAfterimageSnapshot(actor, 0, 1.0f, 1.0f, 1.0f);
                            actor->step++;
                        }
                    } else {
                        if (BtlUnitApproachTarget(actor)) {
                            actor->step++;
                        }
                        if (--actor->timer <= 0) {
                            FxFailLabelShow(actor, btlChrParams[data->kind - 1].speed * 0.0001f);
                        }
                    }
                    break;
                case 2:
                    actor->flags |= 1;
                    if (actor->combo < 3) {
                        {
                            Motion *m = data->strike;
                            s32 flags = data->strikeFlags;

                            SetMotion(actor, m, flags, 0.0f);
                        }
                    } else if (actor->combo == 3) {
                        {
                            Motion *m = data->third;
                            s32 flags = data->thirdFlags;

                            SetMotion(actor, m, flags, 0.0f);
                        }
                    } else {
                        {
                            Motion *m = data->finish;
                            s32 flags = data->finishFlags;

                            SetMotion(actor, m, flags, 0.0f);
                        }
                    }
                    actor->unk34 = 0;
                    actor->last = actor->end;
                    BtlMotionSetTime(actor, actor->resume);
                    actor->speed = actor->agility * 9.6f * (btlActingUnit == 0xC ? actor->scale : 0.01f);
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
                    BtlUnitTurnToTarget(actor);
                    if (target->options & 4) {
                        target->options &= ~4;
                        BtlUnitMoveDir(actor, actor->angle, 3, actor->speed);
                        target->options |= 4;
                    } else {
                        BtlUnitMoveDir(actor, actor->angle, 3, actor->speed);
                    }
                    actor->speed -= actor->brake;
                    if (actor->speed < 0.0f) {
                        actor->speed = 0.0f;
                    }
                    if (KeyListFind(actor, 1, 0)) {
                        actor->flags &= ~1;
                        actor->fade = 1.0f;
                        actor->repeat--;
                        if (BtlUnitAttackReaches(actor)) {
                            BtlHitResolve(actor, target, ANGLE(actor->position.x - target->position.x, actor->position.z - target->position.z));
                            actor->points += btlChrParams[data->kind - 1].gain + btlUnitSpAttackBonus[actor->index];
                            if (actor->points < 0) {
                                actor->points = 0;
                            } else if (actor->points > actor->maxPoints) {
                                actor->points = actor->maxPoints;
                            }
                        }
                        if (actor->repeat <= 0) {
                            actor->unkC0 = 1;
                            actor->wait = btlChrParams[data->kind - 1].speed * 0.0001f;
                        } else {
                            actor->resume = BtlMotionKeyTime(actor, 4, 0);
                        }
                        actor->step = 1;
                        actor->state++;
                    }
                    break;
            }
            break;
        case 2:
            if (actor->repeat <= 0) {
                if (actor->step == 0 || actor->frame == actor->last) {
                    if (gSpecialBattle <= 100) {
                        BtlFindOpenSpots(&home, 1);
                        actor->previous.x = home.x;
                        actor->previous.z = home.z;
                    }
                    BtlUnitSetState(actor, 0x80);
                }
            } else if (actor->step == 0 || actor->resume <= actor->frame) {
                if (btlEnemiesLeft <= 0) {
                    SetMotion(actor, data->rest, data->restFlags, 0.0f);
                    BtlUnitSetState(actor, 0x80);
                } else {
                    actor->state = 1;
                    if (Distance(target, actor) < actor->radius + target->radius + 200.0f) {
                        actor->step = 2;
                    } else {
                        actor->step = 0;
                    }
                }
            }
            break;
    }
}
