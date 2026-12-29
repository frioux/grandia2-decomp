#include "common.h"
#include "btl_actor.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 z;
    s32 unk8;
    s32 unkC;
} Point;

extern Actor btlUnits[];
extern s32 gSpecialBattle;
extern s32 BtlEnemyMoveBegin(Actor *);
extern s32 BtlUnitApproachTarget(Actor *);
extern void FxFailLabelShow(Actor *, f32);
extern void BtlUnitTurnToTarget(Actor *);
extern s32 BtlMotionEventFind(Actor *, s32, s32);
extern s32 BtlUnitAttackReaches(Actor *);
extern void UnitHitReaction(Actor *, s32, f32, s32);
extern void BtlHitResolve(Actor *, Actor *, s32);
extern void BtlFindOpenSpots(Point *, s32);
extern void BtlUnitSetState(Actor *, s32);

/* An enemy's skill used at close range: run up, strike, step back. */
void ActionEnemyMeleeMove(Actor *actor) {
    EnemyData *data = actor->data;
    Actor *target = &btlUnits[actor->target];
    Point point;

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            if (!BtlEnemyMoveBegin(actor)) {
                return;
            }
            SET_MOTION_SHAPE(actor, data->motions[1], data->shapes[1], data->events[1], 0.0f);
            actor->step++;
        case 1:
            if (BtlUnitApproachTarget(actor)) {
                actor->step++;
            }
            if (--actor->timer <= 0) {
                FxFailLabelShow(actor, data->skills[actor->skill].wait * 0.0001f);
            }
            break;
        case 2:
            actor->flags |= 1;
            SET_MOTION_SHAPE(actor, data->motions[3], data->shapes[3], data->events[3], 0.0f);
            actor->last = actor->end;
            actor->nextEvents = NULL;
            actor->step++;
        case 3:
            BtlUnitTurnToTarget(actor);
            if (BtlMotionEventFind(actor, 3, 0) && BtlUnitAttackReaches(actor)) {
                EnemySkill *skill = &data->skills[actor->skill];
                s32 angle = ANGLE(actor->position.x - target->position.x, actor->position.z - target->position.z);

                if (skill->attackPower > 0) {
                    UnitHitReaction(target, angle, 0.0f, ((skill->attackType + 1) << 8) | 3);
                } else {
                    UnitHitReaction(target, angle, 0.0f, 3);
                }
            }
            if (BtlMotionEventFind(actor, 1, 0)) {
                if (BtlUnitAttackReaches(actor)) {
                    BtlHitResolve(actor, target,
                        ANGLE(actor->position.x - target->position.x, actor->position.z - target->position.z));
                }
                actor->flags &= 0xFFFFFFFE;
                actor->state++;
                actor->step = 0;
                actor->turnPhase = 1;
                actor->charge = data->skills[actor->skill].wait * 0.0001f;
                actor->step = 1;
            }
            break;
        }
        break;
    case 1:
        if (actor->step == 0 || actor->frame == actor->last) {
            if (gSpecialBattle <= 100) {
                BtlFindOpenSpots(&point, 1);
                actor->goal.x = point.x;
                actor->goal.z = point.z;
            }
            BtlUnitSetState(actor, 0x80);
        }
        break;
    }
}
