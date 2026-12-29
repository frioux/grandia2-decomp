#include "common.h"
#include "btl_actor.h"
#include "btl_motion.h"
#include "slots.h"

typedef struct {
    s32 kind;
    u8 unk4[0x38];
    Motion *charge;
    Motion *idle;
    Motion *ready;
    u8 unk48[0x24];
    Motion *strike;
    u8 unk70[4];
    void *chargeEvents;
    void *idleEvents;
    void *readyEvents;
    u8 unk80[0x24];
    void *strikeEvents;
} Data;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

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

extern Actor btlUnits[];
extern Creature *btlChrParams;
extern s32 btlEnemiesLeft;
extern s32 btlActingUnit;
extern s32 btlUnitSpAttackBonus[];
extern s32 gSpecialBattle;
extern s32 BtlUnitTurnToTarget(Actor *);
extern s32 BtlUnitAttackReaches(Actor *);
extern void BtlFindOpenSpots(Vec2 *, s32);
extern void BtlUnitSetState(Actor *, s32);
extern void BtlHitResolve(Actor *, Actor *, s32);
extern void FxAfterimageSnapshot(Actor *, s32, f32, f32, f32);
extern void BtlUnitMoveClamped(Actor *, f32, f32);
extern s32 BtlUnitApproachTarget(Actor *);
extern s32 BtlUnitMoveDir(Actor *, s32, s32, f32);
extern void FxFailLabelShow(Actor *, f32);
extern s32 BtlMotionEventFind(Actor *, s32, s32 *);
extern s32 SePlay(s32, ActorVec *);

#define ANGLE(x, z) ((s32)((double)atan2f(x, z) * 65536.0 / 6.283184))

static inline f32 Distance(Actor *a, Actor *b) {
    return ((f32 (*)(f32)) * (s32 *)njSqrtSlot)((a->position.x - b->position.x) * (a->position.x - b->position.x) +
                                                (a->position.z - b->position.z) * (a->position.z - b->position.z));
}

void ActionPartyCritical(Actor *actor) {
    Data *data = ((Data *)actor->data);
    Actor *target = &btlUnits[actor->target];
    Vec2 home;
    f32 step;
    s32 i;

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            actor->rate = 1.0f / 60.0f;
            if (actor->motion != data->idle && actor->motion != data->ready) {
                SET_MOTION(actor, data->idle, data->idleEvents, 0.0f);
                actor->nextEvents = 0;
                actor->last = actor->end;
            }
            actor->step++;
        case 1:
            if (btlEnemiesLeft <= 0) {
                actor->goal = actor->position;
                BtlUnitSetState(actor, 0x83);
                break;
            }
            BtlUnitTurnToTarget(actor);
            if (actor->frame == actor->last && actor->motion == data->idle) {
                SET_MOTION(actor, data->ready, data->readyEvents, 0.0f);
            }
            if (actor->charge <= 0.0f) {
                if (actor->target < 4 && !(actor->status & 8)) {
                    actor->unkC0 = 1;
                    actor->charge = btlChrParams[data->kind - 1].speed * 0.0001f;
                    BtlUnitSetState(actor, 0x80);
                    actor->goal = actor->position;
                } else {
                    actor->charge = actor->rate = 0.0f;
                    actor->state++;
                    actor->step = 0;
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
            SET_MOTION(actor, data->charge, data->chargeEvents, 0.0f);
            actor->step++;
        case 1:
            if (actor->time < 0x10) {
                if (actor->time >= 0xE) {
                    actor->angle =
                        ANGLE(target->position.x - actor->position.x, target->position.z - actor->position.z);
                    step =
                        Distance(target, actor) - (actor->radius + target->radius + btlChrParams[data->kind - 1].reach);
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
            SET_MOTION(actor, data->strike, data->strikeEvents, 0.0f);
            actor->nextEvents = 0;
            actor->last = actor->end;
            actor->keep.v.wait = actor->moveSpeed * 9.6f * (btlActingUnit == 0xC ? actor->paceScale : 0.01f);
            if (actor->keep.v.wait > 12.0f) {
                actor->keep.v.wait = 12.0f;
            }
            actor->step++;
            actor->keep.v.brake = actor->keep.v.wait * 0.03125f;
        case 3:
            if (actor->fade < 1.0f) {
                actor->fade += 0.0625f;
                if (actor->fade > 1.0f) {
                    actor->fade = 1.0f;
                }
            }
            BtlUnitTurnToTarget(actor);
            BtlUnitMoveDir(actor, actor->angle, 3, actor->keep.v.wait);
            actor->keep.v.wait -= actor->keep.v.brake;
            if (actor->keep.v.wait < 0.0f) {
                actor->keep.v.wait = 0.0f;
            }
            if (BtlMotionEventFind(actor, 1, 0)) {
                if (BtlUnitAttackReaches(actor)) {
                    BtlHitResolve(actor, target,
                        ANGLE(actor->position.x - target->position.x, actor->position.z - target->position.z));
                    actor->points2 += btlChrParams[data->kind - 1].gain + btlUnitSpAttackBonus[actor->index];
                    if (actor->points2 < 0) {
                        actor->points2 = 0;
                    } else if (actor->points2 > actor->maxPoints2) {
                        actor->points2 = actor->maxPoints2;
                    }
                }
                actor->flags &= ~1;
                actor->step = 0;
                actor->state++;
                actor->unkC0 = 1;
                actor->charge = btlChrParams[data->kind - 1].speed * 0.0001f;
                actor->step = 1;
            }
            break;
        }
        break;
    case 2:
        if (actor->step == 0 || actor->frame == actor->last) {
            if (gSpecialBattle <= 100) {
                BtlFindOpenSpots(&home, 1);
                actor->goal.x = home.x;
                actor->goal.z = home.z;
            }
            BtlUnitSetState(actor, 0x80);
        }
        break;
    }
}
