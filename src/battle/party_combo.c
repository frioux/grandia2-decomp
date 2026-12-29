/* A party member's combo. Alone: it takes BtlUnitMoveDir as returning
 * nothing, where the critical below needs the value returned to match. */
#include "common.h"
#include "btl_actor.h"
#include "btl_motion.h"
#include "slots.h"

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
    void *restEvents;
    void *chargeEvents;
    void *idleEvents;
    void *readyEvents;
    u8 unk80[0x18];
    void *strikeEvents;
    void *thirdEvents;
    void *finishEvents;
} Data;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    f32 x;
    f32 z;
} Vec2;

extern Actor btlUnits[];
extern ChrParam *btlChrParams;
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
extern s32 BtlMotionEventFind(Actor *, s32, s32);
extern void SePlay(s32, Vec3 *);

#define ANGLE(x, z) ((s32)((double)atan2f(x, z) * 65536.0 / 6.283184))

#define SQRT(x) ((f32 (*)(f32)) * (s32 *)njSqrtSlot)(x)

static inline f32 Distance(Actor *a, Actor *b) {
    return SQRT((a->position.x - b->position.x) * (a->position.x - b->position.x) +
                (a->position.z - b->position.z) * (a->position.z - b->position.z));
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
            actor->sheet.comboLeft = actor->sheet.comboLength;
            actor->resume = 0.0f;
            if (actor->motion != data->idle && actor->motion != data->ready) {
                SET_MOTION(actor, data->idle, data->idleEvents, actor->resume);
                actor->nextEvents = 0;
                actor->last = actor->end;
            }
            actor->step++;
        case 1:
        case 2:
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
                if (actor->target < 4 && !(actor->sheet.status & 8)) {
                    actor->turnPhase = 1;
                    actor->charge = btlChrParams[data->kind - 1].comboWait * 0.0001f;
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
            FxTraceStopAll(actor->index);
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
                    FxFailLabelShow(actor, btlChrParams[data->kind - 1].comboWait * 0.0001f);
                }
            }
            break;
        case 2:
            actor->flags |= 1;
            if (actor->sheet.comboLength < 3) {
                SET_MOTION(actor, data->strike, data->strikeEvents, 0.0f);
            } else if (actor->sheet.comboLength == 3) {
                SET_MOTION(actor, data->third, data->thirdEvents, 0.0f);
            } else {
                SET_MOTION(actor, data->finish, data->finishEvents, 0.0f);
            }
            actor->nextEvents = 0;
            actor->last = actor->end;
            BtlMotionSetTime(actor, actor->resume);
            actor->vars[0] = actor->sheet.moveSpeed * 9.6f * (btlActingUnit == 0xC ? actor->sheet.paceScale : 0.01f);
            if (actor->vars[0] > 12.0f) {
                actor->vars[0] = 12.0f;
            }
            actor->step++;
            actor->vars[1] = actor->vars[0] * 0.03125f;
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
                BtlUnitMoveDir(actor, actor->angle, 3, actor->vars[0]);
                target->options |= 4;
            } else {
                BtlUnitMoveDir(actor, actor->angle, 3, actor->vars[0]);
            }
            actor->vars[0] -= actor->vars[1];
            if (actor->vars[0] < 0.0f) {
                actor->vars[0] = 0.0f;
            }
            if (BtlMotionEventFind(actor, 1, 0)) {
                actor->flags &= ~1;
                actor->fade = 1.0f;
                actor->sheet.comboLeft--;
                if (BtlUnitAttackReaches(actor)) {
                    BtlHitResolve(actor, target,
                        ANGLE(actor->position.x - target->position.x, actor->position.z - target->position.z));
                    actor->sheet.sp += btlChrParams[data->kind - 1].comboSp + btlUnitSpAttackBonus[actor->index];
                    if (actor->sheet.sp < 0) {
                        actor->sheet.sp = 0;
                    } else if (actor->sheet.sp > actor->sheet.maxSp) {
                        actor->sheet.sp = actor->sheet.maxSp;
                    }
                }
                if (actor->sheet.comboLeft <= 0) {
                    actor->turnPhase = 1;
                    actor->charge = btlChrParams[data->kind - 1].comboWait * 0.0001f;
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
        if (actor->sheet.comboLeft <= 0) {
            if (actor->step == 0 || actor->frame == actor->last) {
                if (gSpecialBattle <= 100) {
                    BtlFindOpenSpots(&home, 1);
                    actor->goal.x = home.x;
                    actor->goal.z = home.z;
                }
                BtlUnitSetState(actor, 0x80);
            }
        } else if (actor->step == 0 || actor->frame >= actor->resume) {
            if (btlEnemiesLeft <= 0) {
                SET_MOTION(actor, data->rest, data->restEvents, 0.0f);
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
